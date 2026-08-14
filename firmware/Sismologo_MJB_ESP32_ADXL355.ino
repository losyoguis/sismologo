/*
  Sismólogo MJB V2
  ESP32 DevKit / WROOM-32 + ADXL355 por SPI

  Conexiones ESP32 -> ADXL355:
    3V3      -> VDD / 3.3V
    GND      -> GND
    GPIO18   -> SCLK
    GPIO23   -> MOSI
    GPIO19   -> MISO
    GPIO5    -> CS

  Salida serie (115200 baudios):
    x,y,z
  donde x,y,z son aceleraciones DINÁMICAS aproximadas en m/s^2
  después de restar la línea base calculada durante la calibración inicial.

  IMPORTANTE:
  - Mantener el sensor inmóvil durante la calibración.
  - La placa/sensor debe quedar rígidamente acoplada a la superficie.
  - No es un instrumento sismológico certificado ni un sistema de alerta.
*/

#include <Arduino.h>
#include <SPI.h>

// ---------------- Pines ESP32 DevKit / WROOM-32 ----------------
static const int PIN_SCLK = 18;
static const int PIN_MISO = 19;
static const int PIN_MOSI = 23;
static const int PIN_CS   = 5;

// ---------------- ADXL355 ----------------
static const uint8_t REG_DEVID_AD  = 0x00;
static const uint8_t REG_DEVID_MST = 0x01;
static const uint8_t REG_PARTID    = 0x02;
static const uint8_t REG_STATUS    = 0x04;
static const uint8_t REG_XDATA3    = 0x08;
static const uint8_t REG_FILTER    = 0x28;
static const uint8_t REG_RANGE     = 0x2C;
static const uint8_t REG_POWER_CTL = 0x2D;

static const uint8_t SPI_READ  = 0x01;
static const uint8_t SPI_WRITE = 0x00;

// ±2 g => 256000 LSB/g típico.
static const float LSB_PER_G = 256000.0f;
static const float G0 = 9.80665f;

// SPI modo 0; 1 MHz es conservador y está dentro del rango permitido del sensor.
SPISettings adxlSPI(1000000, MSBFIRST, SPI_MODE0);

// Línea base en m/s² (incluye gravedad según orientación).
float baseX = 0.0f, baseY = 0.0f, baseZ = 0.0f;
bool calibrated = false;

uint8_t readReg(uint8_t reg) {
  SPI.beginTransaction(adxlSPI);
  digitalWrite(PIN_CS, LOW);
  SPI.transfer((reg << 1) | SPI_READ);
  uint8_t v = SPI.transfer(0x00);
  digitalWrite(PIN_CS, HIGH);
  SPI.endTransaction();
  return v;
}

void writeReg(uint8_t reg, uint8_t value) {
  SPI.beginTransaction(adxlSPI);
  digitalWrite(PIN_CS, LOW);
  SPI.transfer((reg << 1) | SPI_WRITE);
  SPI.transfer(value);
  digitalWrite(PIN_CS, HIGH);
  SPI.endTransaction();
}

void readRegs(uint8_t startReg, uint8_t *buf, size_t n) {
  SPI.beginTransaction(adxlSPI);
  digitalWrite(PIN_CS, LOW);
  SPI.transfer((startReg << 1) | SPI_READ);
  for (size_t i = 0; i < n; i++) {
    buf[i] = SPI.transfer(0x00);
  }
  digitalWrite(PIN_CS, HIGH);
  SPI.endTransaction();
}

int32_t unpack20(uint8_t b3, uint8_t b2, uint8_t b1) {
  int32_t raw = ((int32_t)b3 << 12) | ((int32_t)b2 << 4) | ((int32_t)b1 >> 4);
  // extensión de signo para complemento a dos de 20 bits
  if (raw & 0x80000) raw |= 0xFFF00000;
  return raw;
}

bool dataReady() {
  // STATUS bit 0 = DATA_RDY
  return (readReg(REG_STATUS) & 0x01) != 0;
}

bool readXYZms2(float &x, float &y, float &z) {
  if (!dataReady()) return false;

  uint8_t b[9];
  readRegs(REG_XDATA3, b, 9);

  int32_t rx = unpack20(b[0], b[1], b[2]);
  int32_t ry = unpack20(b[3], b[4], b[5]);
  int32_t rz = unpack20(b[6], b[7], b[8]);

  x = ((float)rx / LSB_PER_G) * G0;
  y = ((float)ry / LSB_PER_G) * G0;
  z = ((float)rz / LSB_PER_G) * G0;
  return true;
}

bool checkIdentity() {
  uint8_t ad  = readReg(REG_DEVID_AD);
  uint8_t mst = readReg(REG_DEVID_MST);
  uint8_t pid = readReg(REG_PARTID);

  Serial.printf("# ID AD=0x%02X MST=0x%02X PART=0x%02X\n", ad, mst, pid);
  return ad == 0xAD && mst == 0x1D && pid == 0xED;
}

void configureADXL355() {
  // Standby para cambiar configuración.
  writeReg(REG_POWER_CTL, 0x01);
  delay(10);

  // RANGE: conservar I2C_HS por defecto (bit 7) + ±2 g (bits 1:0 = 01).
  writeReg(REG_RANGE, 0x81);

  // FILTER: HPF desactivado + ODR 125 Hz / LPF 31.25 Hz => 0x05.
  writeReg(REG_FILTER, 0x05);

  // Medición activa; TEMP_OFF = 1, Standby = 0 => 0x02.
  writeReg(REG_POWER_CTL, 0x02);
  delay(100);
}

void calibrateBaseline(uint16_t samples = 500) {
  Serial.println("# CALIBRATING - mantener el sensor completamente inmovil...");
  double sx = 0, sy = 0, sz = 0;
  uint16_t n = 0;
  unsigned long timeoutStart = millis();

  while (n < samples && millis() - timeoutStart < 15000) {
    float x, y, z;
    if (readXYZms2(x, y, z)) {
      sx += x; sy += y; sz += z;
      n++;
    }
    delayMicroseconds(200);
  }

  if (n < 50) {
    calibrated = false;
    Serial.println("# ERROR: no hubo suficientes muestras para calibrar.");
    return;
  }

  baseX = sx / n;
  baseY = sy / n;
  baseZ = sz / n;
  calibrated = true;

  Serial.printf("# CAL_OK n=%u baseline=%.6f,%.6f,%.6f m/s2\n", n, baseX, baseY, baseZ);
  Serial.println("# DATA x,y,z (m/s2 dinamicos)");
}

void setup() {
  Serial.begin(115200);
  delay(700);

  pinMode(PIN_CS, OUTPUT);
  digitalWrite(PIN_CS, HIGH);

  SPI.begin(PIN_SCLK, PIN_MISO, PIN_MOSI, PIN_CS);
  delay(100);

  Serial.println("# Sismologo MJB V2");
  Serial.println("# ESP32 + ADXL355 / SPI / 125 Hz / +/-2g");

  if (!checkIdentity()) {
    Serial.println("# ERROR: ADXL355 no detectado.");
    Serial.println("# Revise 3.3V, GND, CS=GPIO5, SCLK=18, MOSI=23, MISO=19.");
    while (true) {
      delay(1000);
    }
  }

  configureADXL355();
  calibrateBaseline();
}

void loop() {
  // Comando C desde el monitor serie o la web: recalibrar.
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'C' || c == 'c') {
      calibrateBaseline();
    }
  }

  if (!calibrated) {
    delay(100);
    return;
  }

  float x, y, z;
  if (readXYZms2(x, y, z)) {
    // Restar línea base para retirar gravedad/offset de la instalación fija.
    x -= baseX;
    y -= baseY;
    z -= baseZ;

    // La web ignora las líneas que empiezan por # y procesa estas líneas CSV.
    Serial.printf("%.6f,%.6f,%.6f\n", x, y, z);
  }

  // Pequeña cesión de CPU; la disponibilidad real la gobierna DATA_RDY.
  delayMicroseconds(150);
}
