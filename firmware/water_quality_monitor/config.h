// config.h
// pins, calibration values and safe limits

#pragma once

// using ADC1 pins only because ADC2 doesn't work when wifi is on
#define PH_PIN         34
#define TURBIDITY_PIN  35
#define TDS_PIN        32
#define LED_PIN        2
#define BUZZER_PIN     25    // put -1 if not using a buzzer

// pH and turbidity modules run on 5V and output more than 3.3V,
// so they go through a 10k/10k divider. multiply by 2 to get actual voltage
#define PH_DIVIDER         2.0
#define TURBIDITY_DIVIDER  2.0
#define TDS_DIVIDER        1.0

// calibration - update these after calibrating (see docs/calibration.md)
#define PH7_VOLTAGE          2.50   // probe voltage in pH 7 buffer
#define PH4_VOLTAGE          3.05   // probe voltage in pH 4 buffer
#define CLEAR_WATER_VOLTAGE  4.20   // turbidity sensor in clear water
#define TDS_FACTOR           1.0    // correction compared with a TDS pen
#define WATER_TEMP           25.0   // no temperature sensor yet, so assumed

// safe limits from IS 10500:2012
#define PH_MIN    6.5
#define PH_MAX    8.5
#define TDS_MAX   500
#define NTU_MAX   5      // acceptable limit is 1 NTU but this sensor can't read that low

#define NUM_SAMPLES       30
#define READ_INTERVAL     2000    // ms
#define UPLOAD_INTERVAL   20000   // ms (thingspeak free account needs at least 15 s)

#define CALIBRATION_MODE  0       // 1 = only print sensor voltages
