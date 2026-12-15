# Calibration

Low-cost sensors are not accurate out of the box. Calibrating them, and recording how you did it, is what turns this from a demo into an instrument.

## 1. Switch to calibration mode

In `config.h` set:

```cpp
#define CALIBRATION_MODE 1
```

Upload the code and open the Serial Monitor at **115200 baud**. It prints the sensor voltages once per second:

```
ph_V    turbidity_V    tds_V
2.512   4.183          0.402
```

Wait 1–2 minutes in each solution until the numbers stop drifting before you note a value. Rinse the probes with distilled water between solutions.

## 2. pH — two-point calibration

You need pH 7.00 and pH 4.00 buffer solutions (buffer powder sachets are cheap online or from a chemistry lab).

1. Dip the probe in the **pH 7.00** buffer → note `ph_V` → put it in `PH_CAL_V7`.
2. Rinse, then dip it in the **pH 4.00** buffer → note `ph_V` → put it in `PH_CAL_V4`.

The code draws a straight line through those two points to convert any voltage to pH.

Check: put the probe back in pH 7.00 in normal mode. It should read 7.0 ± 0.1. Record the actual error you see.

## 3. Turbidity — clear-water reference

1. Put the sensor in clear water (distilled, RO or bottled) in a dark container. Light leaking in affects the reading.
2. Note `turbidity_V` → put it in `TURBIDITY_CLEAR_V`.

The code shifts the manufacturer's curve so your clear-water voltage reads 0 NTU.

**Limitation to mention honestly:** this sensor is designed for rough "clear vs. cloudy" detection. It cannot measure the 1 NTU drinking-water limit accurately, so the alert uses the 5 NTU permissible limit.

## 4. TDS — compare against a reference

1. Measure a sample (e.g. tap water) with a commercial TDS pen, which costs about ₹200–400. Or make a known solution: dissolving 0.5 g of table salt in 1 L of distilled water gives roughly 500 ppm.
2. Run normal mode and note what this system reads for the same sample.
3. Set `TDS_K = reference_value / your_reading`.

Example: the pen reads 320 ppm and the system reads 290 ppm → `TDS_K = 320 / 290 = 1.10`.

## 5. Record your results

Switch `CALIBRATION_MODE` back to `0`. Then test 4–5 different samples and fill in the **Results** table in the main README. Real measured numbers are what make this project convincing on a resume and in an interview.
