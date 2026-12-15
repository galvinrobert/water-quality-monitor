# Calibration

Set `CALIBRATION_MODE` to 1 in `config.h` and upload. The Serial Monitor will show the voltage of each sensor every second. Wait a minute or two in each solution so the value settles, and rinse the probe with distilled water in between.

## pH

1. Put the probe in pH 7 buffer and note the pH voltage. Put it in `PH7_VOLTAGE`.
2. Put the probe in pH 4 buffer and note the voltage. Put it in `PH4_VOLTAGE`.

The code draws a straight line between these two points to calculate pH.

## Turbidity

Put the sensor in clear water (RO or distilled) in a dark container and note the voltage. Put it in `CLEAR_WATER_VOLTAGE`.

Note: this sensor is only good for telling clear water from cloudy water. It can't measure very low values like 1 NTU.

## TDS

Check the same water with a TDS pen and with this system. Then set:

`TDS_FACTOR = pen reading / system reading`

For example, if the pen shows 320 and the system shows 290, TDS_FACTOR = 1.10.

After calibrating, set `CALIBRATION_MODE` back to 0.
