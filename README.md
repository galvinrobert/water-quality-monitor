# Water Quality Monitor (ESP32 + IoT)

A real-time water quality monitoring system that measures **pH**, **turbidity** and **Total Dissolved Solids (TDS)**. It streams the readings to a live **ThingSpeak** dashboard and raises an on-device alert when the water falls outside Indian drinking-water limits (BIS IS 10500:2012).

<!-- Add a photo of your finished setup here: -->
<!-- ![Setup](images/setup.jpg) -->

<!-- Link your demo video (YouTube / Google Drive) here: -->
<!-- **Demo video:** [Watch on YouTube](https://youtu.be/your-video) -->

<!-- Link your public ThingSpeak channel here: -->
<!-- **Live dashboard:** [ThingSpeak channel](https://thingspeak.com/channels/XXXXXXX) -->

## Features

- Reads 3 analog water-quality sensors on an ESP32
- **Median filtering** (30 samples per reading) to reject noise spikes from the analog sensors
- **Two-point pH calibration** and calibrated TDS/turbidity conversion
- **Temperature compensation** for TDS
- Uploads data over Wi-Fi to ThingSpeak every 20 s, where it's charted live
- **Alert LED/buzzer** when pH, TDS or turbidity crosses safe limits, plus a Serial log saying which limit was crossed
- Calibration mode that prints raw sensor voltages
- Credentials kept out of the code (`secrets.h` is git-ignored)

## How it works

```
 pH sensor ──┐
 Turbidity ──┼──► ESP32 ADC ──► median filter ──► calibration ──► pH / NTU / ppm
 TDS sensor ─┘                                                    │
                                              ┌───────────────────┴──────────────┐
                                              ▼                                  ▼
                                   Threshold check (IS 10500)          Wi-Fi → ThingSpeak
                                              │                          (live charts)
                                              ▼
                                      Alert LED / buzzer
```

### Safety limits used

| Parameter | Limit used | Source |
|---|---|---|
| pH | 6.5 – 8.5 | IS 10500:2012 |
| TDS | ≤ 500 mg/L (acceptable limit) | IS 10500:2012 |
| Turbidity | ≤ 5 NTU (permissible limit) | IS 10500:2012 |

## Hardware

| Component | Notes |
|---|---|
| ESP32 Dev Module | Wi-Fi + 12-bit ADC |
| Analog pH sensor + probe (e.g. PH-4502C) | Powered at 5 V, output through a divider |
| Turbidity sensor (e.g. DFRobot SEN0189) | Powered at 5 V, output through a divider |
| TDS sensor (e.g. DFRobot SEN0244) | Powered at 3.3 V |
| 4 × 10 kΩ resistors | Two voltage dividers |
| LED / active buzzer (optional) | Alert output |

Full wiring and the reasoning behind it: **[docs/wiring.md](docs/wiring.md)**

## Setup

1. Install the [Arduino IDE](https://www.arduino.cc/en/software) and add ESP32 support (Boards Manager → search **esp32** by Espressif → Install).
2. Create a free [ThingSpeak](https://thingspeak.com) channel with 4 fields: `pH`, `Turbidity (NTU)`, `TDS (ppm)`, `Alert`. Copy its **Write API Key**.
3. In `firmware/water_quality_monitor/`, copy `secrets.example.h` to `secrets.h` and fill in your Wi-Fi name, password and API key.
4. Open `water_quality_monitor.ino`, select **ESP32 Dev Module** as the board, and upload.
5. Calibrate the sensors: **[docs/calibration.md](docs/calibration.md)**.

## Results

<!-- Fill this in with YOUR measured values after calibration. -->

| Sample | pH | Turbidity (NTU) | TDS (ppm) | Reference reading | Alert? |
|---|---|---|---|---|---|
| Distilled / RO water | | | | | |
| Tap water | | | | | |
| Bottled water | | | | | |
| Salt water (0.5 g/L) | | | | | |
| Muddy water | | | | | |

**Calibration accuracy:** pH ± ___ (checked against pH 7.00 buffer), TDS within ___ % of a reference TDS pen.

## Limitations

- Low-cost turbidity sensors can tell clear water from cloudy water but cannot resolve the 1 NTU drinking-water limit.
- Water temperature is assumed to be 25 °C. A DS18B20 probe would make TDS compensation accurate.
- pH probes drift over time and need recalibration every few weeks.

## Future work

- [ ] Add a DS18B20 temperature sensor for real temperature compensation
- [ ] Build a custom web dashboard (React) with history and alert notifications
- [ ] Battery power with deep sleep for field deployment
- [ ] Design a custom PCB in KiCad

## Author

**Galvin Robert S**, B.E. Electronics and Communication Engineering, St. Joseph's College of Engineering, Chennai
<!-- [LinkedIn](https://linkedin.com/in/your-profile) -->

## License

MIT, see [LICENSE](LICENSE).
