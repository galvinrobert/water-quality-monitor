/*
 * Water Quality Monitor
 * ESP32 + pH, turbidity and TDS sensors -> live ThingSpeak dashboard,
 * with an on-device alert when readings leave safe drinking-water limits.
 *
 * Author: Galvin Robert S
 * Board:  ESP32 Dev Module (Arduino-ESP32 core 2.x or 3.x)
 */

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <algorithm>

#include "config.h"
#include "secrets.h"   // copy secrets.example.h -> secrets.h and fill it in

struct Reading {
  float phVolts;
  float turbidityVolts;
  float tdsVolts;
  float ph;
  float turbidityNtu;
  float tdsPpm;
  bool  alert;
};

Reading latest;
unsigned long lastMeasure = 0;
unsigned long lastUpload  = 0;

// ------------------------------------------------------------
// Sensor helpers
// ------------------------------------------------------------

// Takes SAMPLES_PER_READ readings and returns the median, converted
// back to the sensor's real output voltage (undoing the divider).
// A median ignores the random spikes that cheap analog sensors produce.
float readSensorVolts(int pin, float divider) {
  uint32_t samples[SAMPLES_PER_READ];
  for (int i = 0; i < SAMPLES_PER_READ; i++) {
    samples[i] = analogReadMilliVolts(pin);
    delay(10);
  }
  std::sort(samples, samples + SAMPLES_PER_READ);
  uint32_t medianMv = samples[SAMPLES_PER_READ / 2];
  return (medianMv / 1000.0f) * divider;
}

// pH from a two-point calibration (pH 7 and pH 4 buffers).
float phFromVolts(float v) {
  float slope = (7.0f - 4.0f) / (PH_CAL_V7 - PH_CAL_V4);
  float ph = 7.0f + (v - PH_CAL_V7) * slope;
  return constrain(ph, 0.0f, 14.0f);
}

// Turbidity (NTU) using DFRobot SEN0189's published curve,
// shifted so that YOUR clear-water voltage reads ~0 NTU.
float turbidityFromVolts(float v) {
  float shifted = v + (4.20f - TURBIDITY_CLEAR_V);
  if (shifted >= 4.20f) return 0.0f;
  if (shifted <= 2.50f) return 3000.0f;   // curve's upper limit
  float ntu = -1120.4f * shifted * shifted + 5742.3f * shifted - 4352.9f;
  return constrain(ntu, 0.0f, 3000.0f);
}

// TDS (ppm) using DFRobot SEN0244's published curve,
// with temperature compensation (~2% per deg C from 25 deg C).
float tdsFromVolts(float v) {
  float compensation = 1.0f + 0.02f * (WATER_TEMP_C - 25.0f);
  float cv = v / compensation;
  float tds = (133.42f * cv * cv * cv - 255.86f * cv * cv + 857.39f * cv) * 0.5f;
  return max(0.0f, tds * TDS_K);
}

Reading takeReading() {
  Reading r;
  r.phVolts        = readSensorVolts(PH_PIN, PH_DIVIDER);
  r.turbidityVolts = readSensorVolts(TURBIDITY_PIN, TURBIDITY_DIVIDER);
  r.tdsVolts       = readSensorVolts(TDS_PIN, TDS_DIVIDER);

  r.ph           = phFromVolts(r.phVolts);
  r.turbidityNtu = turbidityFromVolts(r.turbidityVolts);
  r.tdsPpm       = tdsFromVolts(r.tdsVolts);

  r.alert = (r.ph < PH_MIN || r.ph > PH_MAX ||
             r.tdsPpm > TDS_MAX_PPM ||
             r.turbidityNtu > TURBIDITY_MAX_NTU);
  return r;
}

// ------------------------------------------------------------
// Alert output
// ------------------------------------------------------------

void setAlert(bool on) {
  digitalWrite(ALERT_LED_PIN, on ? HIGH : LOW);
  if (BUZZER_PIN >= 0) digitalWrite(BUZZER_PIN, on ? HIGH : LOW);
}

void printAlertReasons(const Reading &r) {
  if (r.ph < PH_MIN)                    Serial.print("  [pH too low]");
  if (r.ph > PH_MAX)                    Serial.print("  [pH too high]");
  if (r.tdsPpm > TDS_MAX_PPM)           Serial.print("  [TDS too high]");
  if (r.turbidityNtu > TURBIDITY_MAX_NTU) Serial.print("  [turbidity too high]");
}

// ------------------------------------------------------------
// Wi-Fi + ThingSpeak
// ------------------------------------------------------------

void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;
  Serial.printf("Connecting to Wi-Fi \"%s\"", WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 15000) {
    delay(500);
    Serial.print(".");
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("\nConnected, IP: %s\n", WiFi.localIP().toString().c_str());
  } else {
    Serial.println("\nWi-Fi failed - will keep measuring and retry later.");
  }
}

bool uploadToThingSpeak(const Reading &r) {
  if (WiFi.status() != WL_CONNECTED) return false;

  WiFiClientSecure client;
  client.setInsecure();  // encrypted, but skips certificate check (fine for a student project)
  HTTPClient http;

  String url = String("https://api.thingspeak.com/update?api_key=") + THINGSPEAK_WRITE_KEY +
               "&field1=" + String(r.ph, 2) +
               "&field2=" + String(r.turbidityNtu, 1) +
               "&field3=" + String(r.tdsPpm, 0) +
               "&field4=" + String(r.alert ? 1 : 0);

  if (!http.begin(client, url)) return false;
  int code = http.GET();
  String body = http.getString();
  http.end();

  // ThingSpeak returns the new entry number, or "0" if the update was rejected.
  bool ok = (code == 200 && body.toInt() > 0);
  Serial.printf("ThingSpeak upload: HTTP %d, entry %s -> %s\n",
                code, body.c_str(), ok ? "OK" : "FAILED");
  return ok;
}

// ------------------------------------------------------------
// Main
// ------------------------------------------------------------

void setup() {
  Serial.begin(115200);
  delay(500);

  pinMode(ALERT_LED_PIN, OUTPUT);
  if (BUZZER_PIN >= 0) pinMode(BUZZER_PIN, OUTPUT);
  setAlert(false);

  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);  // lets the ADC read up to ~3.1 V

  Serial.println("\n=== Water Quality Monitor ===");
#if CALIBRATION_MODE
  Serial.println("CALIBRATION MODE: printing sensor voltages only (no upload).");
  Serial.println("ph_V\tturbidity_V\ttds_V");
#else
  connectWiFi();
  Serial.println("pH\tNTU\tTDS(ppm)\tstatus");
#endif
}

void loop() {
  unsigned long now = millis();

#if CALIBRATION_MODE
  if (now - lastMeasure >= 1000) {
    lastMeasure = now;
    Reading r = takeReading();
    Serial.printf("%.3f\t%.3f\t\t%.3f\n", r.phVolts, r.turbidityVolts, r.tdsVolts);
  }
#else
  if (now - lastMeasure >= MEASURE_INTERVAL_MS) {
    lastMeasure = now;
    latest = takeReading();
    setAlert(latest.alert);

    Serial.printf("%.2f\t%.1f\t%.0f\t\t%s",
                  latest.ph, latest.turbidityNtu, latest.tdsPpm,
                  latest.alert ? "ALERT" : "safe");
    if (latest.alert) printAlertReasons(latest);
    Serial.println();
  }

  if (now - lastUpload >= UPLOAD_INTERVAL_MS) {
    lastUpload = now;
    connectWiFi();
    uploadToThingSpeak(latest);
  }
#endif
}
