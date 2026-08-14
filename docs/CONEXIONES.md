# Conexiones exactas — Sismólogo MJB V2

## Plataforma fijada para esta versión

- ESP32 DevKit / ESP32-WROOM-32 clásico
- ADXL355 por SPI
- Referencia ideal: EVAL-ADXL355-PMDZ
- Alimentación lógica: 3,3 V

## Cableado

| ESP32 DevKit | ADXL355 / PMOD | Función |
|---|---|---|
| 3V3 | VDD / 3.3V | Alimentación |
| GND | DGND / GND | Tierra común |
| GPIO 18 | SCLK | Reloj SPI |
| GPIO 23 | MOSI | Datos ESP32 → ADXL355 |
| GPIO 19 | MISO | Datos ADXL355 → ESP32 |
| GPIO 5 | CS | Selección del sensor |

### Si usas EVAL-ADXL355-PMDZ (conector P1)

| P1 | Función | ESP32 |
|---|---|---|
| 1 | CS | GPIO 5 |
| 2 | MOSI | GPIO 23 |
| 3 | MISO | GPIO 19 |
| 4 | SCLK | GPIO 18 |
| 5 | DGND | GND |
| 6 | VDD | 3V3 |

Pines 7–12 no son necesarios para la V2 básica.

## Advertencias

1. No alimentar el ADXL355 directamente con 5 V si el módulo no especifica expresamente que incorpora regulación/level shifting.
2. Esta guía presupone una placa que expone señales SPI a 3,3 V.
3. El sensor debe quedar rígidamente fijado a una base estable; no dejarlo suelto sobre una mesa.
4. No cambiar la orientación después de calibrar. Si se mueve, usar el botón “Calibrar sensor”.
5. Esta estación es educativa y experimental; no es una estación oficial de alerta sísmica.

## Configuración del sensor utilizada

- SPI modo 0
- SPI: 1 MHz en el firmware
- Rango: ±2 g
- ODR: 125 Hz
- Filtro pasa-bajos interno: 31,25 Hz
- Sensibilidad típica usada: 256.000 LSB/g
- Salida al navegador: aceleración dinámica aproximada en m/s²
- Puerto serie: 115200 baudios
