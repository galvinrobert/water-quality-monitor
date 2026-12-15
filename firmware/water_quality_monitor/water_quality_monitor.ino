// Water Quality Monitor
// ESP32 reads pH, turbidity and TDS and sends them to ThingSpeak.
// LED and buzzer turn on if the water goes outside the safe range.
// Galvin Robert S

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <algorithm>

#include "config.h"
#include "secrets.h"   // make this from secrets.example.h

float phVolt, turbVolt, tdsVolt;
float ph, ntu, tds;
bool unsafe = false;

unsigned long lastRead = 0;
unsigned long lastUpload = 0;

// takes 30 readings and returns the middle one (median)
// the sensors give random spikes sometimes and this ignores them
float readVoltage(int pin, float divider) {
  int vals[NUM_SAMPLES];
  for (int i = 0; i < NUM_SAMPLES; i++) {
    vals[i] = analogReadMilliVolts(pin);
    delay(10);
  }
  std::sort(vals, vals + NUM_SAMPLES);
  return vals[NUM_SAMPLES / 2] / 1000.0 * divider;
}

float getPH(float v) {
  // straight line through the pH 7 and pH 4 calibration points
  float slope = (7.0 - 4.0) / (PH7_VOLTAGE - PH4_VOLTAGE);
  float value = 7.0 + (v - PH7_VOLTAGE) * slope;
  return constrain(value, 0, 14);
}

float getNTU(float v) {
  // formula from the DFRobot turbidity sensor wiki
  // shifted so that my clear water reading gives 0 NTU
  v = v + (4.2 - CLEAR_WATER_VOLTAGE);
  if (v >= 4.2) return 0;
  if (v <= 2.5) return 3000;
  return -1120.4 * v * v + 5742.3 * v - 4352.9;
}

float getTDS(float v) {
  // DFRobot TDS formula with temperature compensation
  float compV = v / (1.0 + 0.02 * (WATER_TEMP - 25.0));
  float value = (133.42 * compV * compV * compV - 255.86 * compV * compV + 857.39 * compV) * 0.5;
  value = value * TDS_FACTOR;
  if (value < 0) value = 0;
  return value;
}

void readSensors() {
  phVolt   = readVoltage(PH_PIN, PH_DIVIDER);
  turbVolt = readVoltage(TURBIDITY_PIN, TURBIDITY_DIVIDER);
  tdsVolt  = readVoltage(TDS_PIN, TDS_DIVIDER);

  ph  = getPH(phVolt);
  ntu = getNTU(turbVolt);
  tds = getTDS(tdsVolt);

  unsafe = (ph < PH_MIN || ph > PH_MAX || tds > TDS_MAX || ntu > NTU_MAX);
}

void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;

  Serial.print("Connecting to wifi");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  int tries = 0;
  while (WiFi.status() != WL_CONNECTED && tries < 30) {
    delay(500);
    Serial.print(".");
    tries++;
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) Serial.println("Wifi connected");
  else Serial.println("Wifi not connected, will try again later");
}

void sendToThingSpeak() {
  if (WiFi.status() != WL_CONNECTED) return;

  WiFiClientSecure client;
  client.setInsecure();   // skip certificate check
  HTTPClient http;

  String url = "https://api.thingspeak.com/update?api_key=" + String(THINGSPEAK_API_KEY);
  url += "&field1=" + String(ph, 2);
  url += "&field2=" + String(ntu, 1);
  url += "&field3=" + String(tds, 0);
  url += "&field4=" + String(unsafe ? 1 : 0);

  http.begin(client, url);
  int code = http.GET();
  String reply = http.getString();
  http.end();

  // thingspeak sends back the entry number, or 0 if it didn't save
  if (code == 200 && reply.toInt() > 0) Serial.println("Uploaded to ThingSpeak");
  else Serial.printf("Upload failed (code %d)\n", code);
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  if (BUZZER_PIN != -1) pinMode(BUZZER_PIN, OUTPUT);

  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);   // so the ADC can read up to about 3.1V

#if CALIBRATION_MODE
  Serial.println("Calibration mode - pH V, turbidity V, TDS V");
#else
  connectWiFi();
#endif
}

void loop() {
#if CALIBRATION_MODE
  readSensors();
  Serial.printf("%.3f  %.3f  %.3f\n", phVolt, turbVolt, tdsVolt);
  delay(1000);
#else
  if (millis() - lastRead >= READ_INTERVAL) {
    lastRead = millis();
    readSensors();

    digitalWrite(LED_PIN, unsafe ? HIGH : LOW);
    if (BUZZER_PIN != -1) digitalWrite(BUZZER_PIN, unsafe ? HIGH : LOW);

    Serial.printf("pH: %.2f  Turbidity: %.1f NTU  TDS: %.0f ppm  %s\n",
                  ph, ntu, tds, unsafe ? "UNSAFE" : "OK");
  }

  if (millis() - lastUpload >= UPLOAD_INTERVAL) {
    lastUpload = millis();
    connectWiFi();
    sendToThingSpeak();
  }
#endif
}
