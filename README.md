# Water Quality Monitor

ESP32 based system to check drinking water quality. It measures pH, turbidity and TDS, uploads the readings to ThingSpeak and turns on an LED and buzzer if any value goes out of the safe range.

This was my academic project in ECE at St. Joseph's College of Engineering, Chennai.

<!-- add a photo of the setup here -->

## Components used

- ESP32 dev board
- pH sensor module with probe (PH-4502C)
- Turbidity sensor (DFRobot SEN0189)
- TDS sensor (DFRobot SEN0244)
- 4 x 10k resistors (for voltage dividers)
- LED and buzzer
- Breadboard and jumper wires

## Connections

- pH sensor output → 10k/10k divider → GPIO 34
- Turbidity sensor output → 10k/10k divider → GPIO 35
- TDS sensor output → GPIO 32
- LED → GPIO 2, buzzer → GPIO 25

The pH and turbidity modules work on 5V, so their output goes through a voltage divider before the ESP32 pin (the ESP32 ADC only takes up to 3.3V). All sensors use ADC1 pins because ADC2 pins don't work when wifi is on.

More details in [docs/wiring.md](docs/wiring.md).

## Safe limits

I used the limits from IS 10500:2012 (Indian drinking water standard):

- pH: 6.5 to 8.5
- TDS: below 500 ppm
- Turbidity: below 5 NTU

## How to run

1. Install Arduino IDE and add the ESP32 board package
2. Make a ThingSpeak channel with 4 fields (pH, turbidity, TDS, alert) and copy the write API key
3. Copy `secrets.example.h` to `secrets.h` and fill in your wifi name, password and API key
4. Open `firmware/water_quality_monitor/water_quality_monitor.ino` and upload it to the ESP32
5. Open Serial Monitor at 115200 baud to see the readings

## Calibration

The sensors need to be calibrated before the readings mean anything. I used pH 7 and pH 4 buffer solutions for the pH probe, clear water for the turbidity sensor and a TDS pen to check the TDS readings. Steps are in [docs/calibration.md](docs/calibration.md).

## Results

<!-- update this table after testing -->

| Sample | pH | Turbidity (NTU) | TDS (ppm) | Status |
|---|---|---|---|---|
| RO water | | | | |
| Tap water | | | | |
| Bottled water | | | | |
| Salt water | | | | |
| Muddy water | | | | |

## Things to improve

- Add a DS18B20 temperature sensor (right now temperature is assumed as 25°C)
- Make my own web dashboard instead of ThingSpeak
- Put it in a proper waterproof box
