#pragma once

// ============================================================
//  Water Quality Monitor - configuration
//  Edit the values in this file to match YOUR hardware and
//  YOUR calibration readings (see docs/calibration.md).
// ============================================================

// ---------- Pins ----------
// Use ADC1 pins only (GPIO 32-39). ADC2 pins stop working
// while Wi-Fi is on, which is a classic ESP32 bug to avoid.
#define PH_PIN            34
#define TURBIDITY_PIN     35
#define TDS_PIN           32
#define ALERT_LED_PIN     2    // on-board LED on most ESP32 dev boards
#define BUZZER_PIN        25   // set to -1 if you have no buzzer

// ---------- Voltage dividers ----------
// The pH and turbidity modules run on 5 V and can output more
// than the ESP32's 3.3 V ADC can take. A 10k + 10k divider halves
// the signal, so the real sensor voltage = ADC voltage x 2.0.
#define PH_DIVIDER         2.0f
#define TURBIDITY_DIVIDER  2.0f
#define TDS_DIVIDER        1.0f   // TDS module powered at 3.3 V, no divider

// ---------- Calibration (replace with YOUR measured values) ----------
// pH: two-point calibration with pH 7.00 and pH 4.00 buffer solutions.
// Put the sensor voltage printed in CALIBRATION_MODE for each buffer.
#define PH_CAL_V7          2.50f
#define PH_CAL_V4          3.05f

// Turbidity: sensor voltage in clear (distilled/RO) water.
// The DFRobot curve expects ~4.20 V for clear water; we shift
// your reading so clear water maps to ~0 NTU.
#define TURBIDITY_CLEAR_V  4.20f

// TDS: multiply factor, tuned against a reference TDS pen
// or a known solution. 1.0 = no correction.
#define TDS_K              1.0f

// Water temperature used for TDS compensation (deg C).
// Add a DS18B20 later to measure this instead of assuming it.
#define WATER_TEMP_C       25.0f

// ---------- Alert thresholds ----------
// Based on BIS IS 10500:2012 (Indian drinking water standard):
//   pH 6.5-8.5, TDS acceptable limit 500 mg/L,
//   turbidity permissible limit 5 NTU (acceptable limit is 1 NTU,
//   but low-cost turbidity sensors can't resolve that reliably).
#define PH_MIN             6.5f
#define PH_MAX             8.5f
#define TDS_MAX_PPM        500.0f
#define TURBIDITY_MAX_NTU  5.0f

// ---------- Timing ----------
#define SAMPLES_PER_READ     30        // median filter window
#define MEASURE_INTERVAL_MS  2000UL    // read sensors every 2 s
#define UPLOAD_INTERVAL_MS   20000UL   // ThingSpeak free tier allows 1 update / 15 s

// ---------- Modes ----------
// 1 = only print raw sensor voltages (use this to calibrate), no upload.
// 0 = normal operation.
#define CALIBRATION_MODE   0
