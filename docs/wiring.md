# Wiring

Connect all the grounds together (ESP32 GND and every sensor GND).

| Sensor | VCC | Signal |
|---|---|---|
| pH sensor | 5V (VIN) | GPIO 34 through divider |
| Turbidity sensor | 5V (VIN) | GPIO 35 through divider |
| TDS sensor | 3.3V | GPIO 32 (direct) |
| LED | - | GPIO 2 |
| Buzzer | - | GPIO 25 |

## Voltage divider

The pH and turbidity sensor outputs can go above 4V, which is too much for the ESP32. I used two 10k resistors to cut it in half:

```
sensor out ---[10k]---+--- ESP32 pin
                      |
                    [10k]
                      |
                     GND
```

In the code the reading is multiplied by 2 to get the real sensor voltage back.

<!-- add wiring photo here -->
