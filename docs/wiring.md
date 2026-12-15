# Wiring

All sensor grounds and the ESP32 GND must be connected together (common ground).

## Connections

| Sensor module | Powered from | Signal goes to | Divider? |
|---|---|---|---|
| pH sensor (e.g. PH-4502C) | 5V (VIN pin) | GPIO 34 | Yes, 10k + 10k |
| Turbidity sensor (e.g. DFRobot SEN0189) | 5V (VIN pin) | GPIO 35 | Yes, 10k + 10k |
| TDS sensor (e.g. DFRobot SEN0244) | 3.3V | GPIO 32 | No |
| Alert LED | — | GPIO 2 (on-board LED) | — |
| Buzzer (optional, active type) | — | GPIO 25 | — |

## Why the voltage divider?

The ESP32's analog input can only safely read up to about 3.3 V. The pH and turbidity modules run on 5 V, and their output can go above 4 V, which can damage the pin or give wrong readings.

A divider made of two equal resistors halves the voltage:

```
Sensor OUT ──[ 10kΩ ]──┬──► ESP32 GPIO (34 or 35)
                       │
                    [ 10kΩ ]
                       │
                      GND
```

The code multiplies the reading by 2.0 (`PH_DIVIDER`, `TURBIDITY_DIVIDER` in `config.h`) to get the sensor's real voltage back. If you use different resistors, the factor is `(R_top + R_bottom) / R_bottom`.

## Why GPIO 32, 34 and 35?

These are ADC1 pins. The ESP32's ADC2 pins stop working while Wi-Fi is on, so analog sensors must use ADC1 (GPIO 32–39) in any Wi-Fi project.

## Photo

<!-- Add a clear photo of your wiring here, e.g.: -->
<!-- ![Wiring](../images/wiring.jpg) -->
