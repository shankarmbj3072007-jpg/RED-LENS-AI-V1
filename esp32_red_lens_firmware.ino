/*
 * RED LENS AI — ESP32 Optical Hemoglobin Sensor Firmware (Prototype)
 * Hardware: ESP32 + Optical Photodiode/LED Sensor + External ADC (e.g., ADS1115)
 * Protocol: Wi-Fi WebSocket Server on Port 81
 *
 * IMPORTANT:
 * - Reads actual ADC sensor channels. Never generates random Hb values.
 * - Calibrate `rawVoltageToHb()` against certified laboratory CBC reference samples
 *   before treating any reading as clinically accurate.
 */

#include <WiFi.h>
#include <WebSocketsServer.h>
#include <ArduinoJson.h>

const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

const int OPTICAL_ADC_PIN = 34; // Analog input pin (or replace with ADS1115 I2C read)
WebSocketsServer webSocket = WebSocketsServer(81);

// Replace these linear calibration constants with your lab-calibrated curve
const float CALIBRATION_SLOPE = 4.25;
const float CALIBRATION_OFFSET = 1.80;

float readCalibratedSensorHb() {
  long sum = 0;
  const int samples = 32;
  for (int i = 0; i < samples; i++) {
    sum += analogRead(OPTICAL_ADC_PIN);
    delay(10);
  }
  float avgRaw = sum / (float)samples;
  float voltage = (avgRaw / 4095.0) * 3.3;

  // Compute optical estimate from real voltage
  float hbEstimate = (voltage * CALIBRATION_SLOPE) + CALIBRATION_OFFSET;
  return hbEstimate;
}

void onWebSocketEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t length) {
  if (type == WStype_TEXT) {
    StaticJsonDocument<128> req;
    DeserializationError err = deserializeJson(req, payload, length);
    if (!err && strcmp(req["cmd"] | "", "MEASURE_HB") == 0) {
      float hbVal = readCalibratedSensorHb();
      StaticJsonDocument<192> res;
      res["hb"] = roundf(hbVal * 100.0) / 100.0;
      res["calibrated"] = false; // Set true only after clinical validation
      res["unit"] = "g/dL";
      String out;
      serializeJson(res, out);
      webSocket.sendTXT(num, out);
    }
  }
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("ESP32 IP Address: ");
  Serial.println(WiFi.localIP());

  webSocket.begin();
  webSocket.onEvent(onWebSocketEvent);
  Serial.println("WebSocket server started on port 81");
}

void loop() {
  webSocket.loop();
}
