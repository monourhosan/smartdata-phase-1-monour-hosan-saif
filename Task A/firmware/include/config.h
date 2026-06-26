#pragma once

// Wokwi WiFi credentials. For physical hardware, replace these with your own WiFi.
#define WIFI_SSID "Wokwi-GUEST"
#define WIFI_PASSWORD ""

#define MQTT_HOST "broker.emqx.io"
#define MQTT_PORT 1883

#define NODE_ID "esp32-env-monour-001"
#define MQTT_PUBLISH_TOPIC "smartdata/phase1/monour-hosan-saif/env"
#define MQTT_STATUS_TOPIC "smartdata/phase1/monour-hosan-saif/status"

#define SENSOR_PUBLISH_INTERVAL_MS 5000UL
#define WIFI_RETRY_INTERVAL_MS 10000UL
#define MQTT_RETRY_INTERVAL_MS 5000UL
#define STATUS_LOG_INTERVAL_MS 3000UL

// Set to 0 to disable. This is useful for the demo video because it proves
// MQTT reconnection works without restarting or blocking the main loop.
#define SIMULATE_MQTT_DROP_AFTER_MS 30000UL

#define LED_PIN 2

