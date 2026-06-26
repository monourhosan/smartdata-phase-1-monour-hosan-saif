#include <Arduino.h>
#include <ArduinoJson.h>
#include <PubSubClient.h>
#include <WiFi.h>
#include <math.h>

#include "config.h"

enum class NodeState {
  WIFI_DOWN,
  WIFI_CONNECTING,
  MQTT_DOWN,
  MQTT_CONNECTING,
  ONLINE
};

struct SensorReading {
  float temperatureC;
  float humidityPercent;
};

WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

NodeState nodeState = NodeState::WIFI_DOWN;

unsigned long lastWiFiAttemptMs = 0;
unsigned long lastMqttAttemptMs = 0;
unsigned long lastPublishMs = 0;
unsigned long lastStatusLogMs = 0;
bool simulatedDropDone = false;

const char *stateName(NodeState state) {
  switch (state) {
    case NodeState::WIFI_DOWN:
      return "WIFI_DOWN";
    case NodeState::WIFI_CONNECTING:
      return "WIFI_CONNECTING";
    case NodeState::MQTT_DOWN:
      return "MQTT_DOWN";
    case NodeState::MQTT_CONNECTING:
      return "MQTT_CONNECTING";
    case NodeState::ONLINE:
      return "ONLINE";
    default:
      return "UNKNOWN";
  }
}

String mqttClientId() {
  uint64_t chipId = ESP.getEfuseMac();
  char suffix[13];
  snprintf(suffix, sizeof(suffix), "%04X%08X", (uint16_t)(chipId >> 32), (uint32_t)chipId);
  return String(NODE_ID) + "-" + suffix;
}

SensorReading readSimulatedSensor() {
  const float seconds = millis() / 1000.0f;
  SensorReading reading;

  reading.temperatureC = 26.0f + sinf(seconds / 10.0f) * 2.0f + sinf(seconds / 3.0f) * 0.25f;
  reading.humidityPercent = 60.0f + cosf(seconds / 12.0f) * 5.0f + sinf(seconds / 4.0f) * 0.5f;

  return reading;
}

void setState(NodeState newState) {
  if (nodeState == newState) {
    return;
  }

  Serial.printf("[STATE] %s -> %s\n", stateName(nodeState), stateName(newState));
  nodeState = newState;
}

void startWiFiConnect(unsigned long now) {
  lastWiFiAttemptMs = now;
  setState(NodeState::WIFI_CONNECTING);

  Serial.printf("[WiFi] Connecting to SSID: %s\n", WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.disconnect(false);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
}

void maintainWiFi(unsigned long now) {
  if (WiFi.status() == WL_CONNECTED) {
    if (nodeState == NodeState::WIFI_DOWN || nodeState == NodeState::WIFI_CONNECTING) {
      Serial.printf("[WiFi] Connected. IP=%s RSSI=%d dBm\n",
                    WiFi.localIP().toString().c_str(),
                    WiFi.RSSI());
      setState(NodeState::MQTT_DOWN);
    }
    return;
  }

  if (mqtt.connected()) {
    mqtt.disconnect();
  }

  if (nodeState != NodeState::WIFI_CONNECTING) {
    setState(NodeState::WIFI_DOWN);
  }

  if (now - lastWiFiAttemptMs >= WIFI_RETRY_INTERVAL_MS || lastWiFiAttemptMs == 0) {
    startWiFiConnect(now);
  }
}

void onMqttMessage(char *topic, byte *payload, unsigned int length) {
  Serial.printf("[MQTT] Message on %s: ", topic);
  for (unsigned int i = 0; i < length; i++) {
    Serial.print((char)payload[i]);
  }
  Serial.println();
}

void maintainMqtt(unsigned long now) {
  if (WiFi.status() != WL_CONNECTED) {
    return;
  }

  if (mqtt.connected()) {
    if (nodeState != NodeState::ONLINE) {
      setState(NodeState::ONLINE);
      mqtt.publish(MQTT_STATUS_TOPIC, "{\"status\":\"online\"}", true);
    }
    return;
  }

  if (nodeState != NodeState::MQTT_CONNECTING) {
    setState(NodeState::MQTT_DOWN);
  }

  if (now - lastMqttAttemptMs < MQTT_RETRY_INTERVAL_MS && lastMqttAttemptMs != 0) {
    return;
  }

  lastMqttAttemptMs = now;
  setState(NodeState::MQTT_CONNECTING);

  String clientId = mqttClientId();
  Serial.printf("[MQTT] Connecting to %s:%d as %s\n", MQTT_HOST, MQTT_PORT, clientId.c_str());

  if (mqtt.connect(clientId.c_str(), MQTT_STATUS_TOPIC, 0, true, "{\"status\":\"offline\"}")) {
    Serial.println("[MQTT] Connected");
    setState(NodeState::ONLINE);
    mqtt.publish(MQTT_STATUS_TOPIC, "{\"status\":\"online\"}", true);
  } else {
    Serial.printf("[MQTT] Connect failed. State=%d\n", mqtt.state());
    setState(NodeState::MQTT_DOWN);
  }
}

void publishSensorData() {
  SensorReading reading = readSimulatedSensor();

  StaticJsonDocument<256> doc;
  doc["deviceId"] = NODE_ID;
  doc["temperature"] = roundf(reading.temperatureC * 100.0f) / 100.0f;
  doc["humidity"] = roundf(reading.humidityPercent * 100.0f) / 100.0f;
  doc["uptimeMs"] = millis();
  doc["rssi"] = WiFi.RSSI();
  doc["state"] = stateName(nodeState);

  char payload[256];
  serializeJson(doc, payload);

  bool ok = mqtt.publish(MQTT_PUBLISH_TOPIC, payload);
  Serial.printf("[PUBLISH] %s -> %s\n", ok ? "OK" : "FAILED", payload);
}

void logStatus(unsigned long now) {
  if (now - lastStatusLogMs < STATUS_LOG_INTERVAL_MS) {
    return;
  }

  lastStatusLogMs = now;
  Serial.printf("[STATUS] state=%s wifi=%s mqtt=%s uptime=%lu\n",
                stateName(nodeState),
                WiFi.status() == WL_CONNECTED ? "connected" : "down",
                mqtt.connected() ? "connected" : "down",
                now);
}

void runDemoDisconnectTest(unsigned long now) {
#if SIMULATE_MQTT_DROP_AFTER_MS > 0
  if (!simulatedDropDone && now >= SIMULATE_MQTT_DROP_AFTER_MS && mqtt.connected()) {
    simulatedDropDone = true;
    Serial.println("[DEMO] Simulating MQTT disconnect. Main loop will continue running.");
    mqtt.disconnect();
    setState(NodeState::MQTT_DOWN);
  }
#else
  (void)now;
#endif
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial.println();
  Serial.println("ESP32 Environmental MQTT Node - Phase 1");
  Serial.println("Non-blocking WiFi/MQTT reconnection demo");

  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setCallback(onMqttMessage);
  mqtt.setSocketTimeout(2);
}

void loop() {
  unsigned long now = millis();

  maintainWiFi(now);
  maintainMqtt(now);

  if (mqtt.connected()) {
    mqtt.loop();
  }

  runDemoDisconnectTest(now);

  if (mqtt.connected() && now - lastPublishMs >= SENSOR_PUBLISH_INTERVAL_MS) {
    lastPublishMs = now;
    publishSensorData();
  }

  digitalWrite(LED_PIN, nodeState == NodeState::ONLINE ? HIGH : LOW);
  logStatus(now);
}
