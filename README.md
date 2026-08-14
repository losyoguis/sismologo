# 🌎 Sismólogo MJB — GitHub Pages Edition

Estación sismológica educativa desarrollada para la I.E. Manuel J. Betancur.

## Estructura

```text
/
├── index.html
├── favicon.svg
├── .nojekyll
├── firmware/
│   └── Sismologo_MJB_ESP32_ADXL355.ino
├── docs/
│   ├── CONEXIONES.md
│   └── diagrama_conexiones.svg
└── data/
    └── ejemplo_sismograma.csv
```

## Funciones

- Simulador X/Y/Z en tiempo real.
- Sismograma dinámico.
- Aceleración resultante.
- PGA de sesión.
- Detección de vibraciones por umbral.
- Histórico local.
- Exportación CSV.
- Exportación PNG.
- Importación de registros CSV.
- Web Serial para ESP32 + ADXL355.
- Calibración desde la aplicación.
- Aula sísmica.

## Publicar con GitHub Pages

1. Crea un repositorio, por ejemplo `sismologo-mjb`.
2. Sube **el contenido de esta carpeta a la raíz del repositorio**.
3. En GitHub abre `Settings`.
4. Entra a `Pages`.
5. En `Build and deployment`, selecciona **Deploy from a branch**.
6. Selecciona la rama `main` y la carpeta `/ (root)`.
7. Guarda.
8. GitHub mostrará la URL pública cuando termine la publicación.

La URL normalmente tendrá una estructura similar a:

`https://USUARIO.github.io/sismologo-mjb/`

## Conectar ESP32

Usa Chrome o Edge de escritorio.

1. Carga el firmware de `firmware/` en el ESP32.
2. Abre la URL de GitHub Pages.
3. Pulsa `Conectar ESP32`.
4. Selecciona el puerto serie.
5. Mantén el ADXL355 inmóvil durante la calibración.
6. El sismograma comenzará a recibir `x,y,z`.

## Formato serie

```text
0.000123,-0.000456,0.001234
```

115200 baudios.

## CSV

También puedes importar:

```csv
x,y,z
0.0012,-0.0003,0.0021
0.0015,-0.0004,0.0027
```

Hay un ejemplo en `data/ejemplo_sismograma.csv`.

## Advertencia

Este proyecto es educativo y experimental. No es un sistema oficial de alerta temprana, no sustituye una red sismológica certificada y no debe utilizarse para decisiones de emergencia.
