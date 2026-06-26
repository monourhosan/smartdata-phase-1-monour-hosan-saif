# Task A - Resilient ESP32 Environmental Node

## Objective

This firmware implements a resilient ESP32 environmental node. It simulates temperature and humidity readings every 5 seconds, converts the data into JSON, and publishes the payload to a public MQTT broker.

The important part of this task is the reconnection logic. WiFi and MQTT reconnection attempts are timer-based and do not block the main loop with `delay()` or long retry loops.

## Toolchain

- PlatformIO
- Arduino framework for ESP32
- PubSubClient
- ArduinoJson
- Wokwi ESP32 simulator or physical ESP32 DevKit

## MQTT Details

```text
Broker: broker.emqx.io
Port: 1883
Publish topic: smartdata/phase1/monour-hosan-saif/env
Status topic: smartdata/phase1/monour-hosan-saif/status
```

Use MQTTX to subscribe to:

```text
smartdata/phase1/monour-hosan-saif/env
```

## JSON Payload

Example payload:

```json
{
  "deviceId": "esp32-env-monour-001",
  "temperature": 27.12,
  "humidity": 64.31,
  "uptimeMs": 45231,
  "rssi": -42,
  "state": "ONLINE"
}
```

## Code Structure

```text
firmware/
  platformio.ini
  include/
    config.h
  src/
    main.cpp
  diagram.json
  wokwi.toml
```

- `config.h`: WiFi, MQTT, topic, and timing settings.
- `main.cpp`: ESP32 application, sensor simulation, JSON publishing, and reconnection state machine.
- `diagram.json`: Wokwi simulation layout.
- `wokwi.toml`: Wokwi PlatformIO project configuration.

## Reconnection State Machine

The firmware uses these states:

```text
WIFI_DOWN
WIFI_CONNECTING
MQTT_DOWN
MQTT_CONNECTING
ONLINE
```

State meaning:

- `WIFI_DOWN`: WiFi is disconnected.
- `WIFI_CONNECTING`: A WiFi connection attempt has started.
- `MQTT_DOWN`: WiFi is connected, but MQTT is disconnected.
- `MQTT_CONNECTING`: An MQTT connection attempt is in progress.
- `ONLINE`: WiFi and MQTT are both connected, so sensor data can be published.

The main loop always continues running. It checks timers using `millis()`:

- WiFi retry interval: 10 seconds
- MQTT retry interval: 5 seconds
- Sensor publish interval: 5 seconds

This avoids blocking calls like `delay(5000)` and avoids retry loops that freeze the firmware.

## Build and Run

1. Open the `firmware` folder in VS Code with PlatformIO.
2. Build the project:

```bash
pio run
```

3. Upload to ESP32 hardware:

```bash
pio run --target upload
```

4. Open Serial Monitor:

```bash
pio device monitor
```

For Wokwi, import/open the PlatformIO project and run the simulation.

## MQTTX Test

1. Open MQTTX.
2. Create a connection:

```text
Host: broker.emqx.io
Port: 1883
Username: empty
Password: empty
```

3. Subscribe to:

```text
smartdata/phase1/monour-hosan-saif/env
```

4. Run the ESP32 project.
5. Confirm MQTTX receives one JSON payload every 5 seconds.

## Reconnection Demo

The firmware includes a demo disconnect test:

```cpp
#define SIMULATE_MQTT_DROP_AFTER_MS 30000UL
```

After 30 seconds, the ESP32 intentionally disconnects from MQTT once. The main loop continues, the state machine moves back to `MQTT_DOWN`, and the firmware reconnects without restarting.

To disable the demo disconnect, set this value to `0` in `include/config.h`.

## Demo Video Checklist

The demo video should show:

- Serial Monitor output.
- MQTTX subscribed to the publish topic.
- JSON messages arriving every 5 seconds.
- The simulated MQTT disconnect after 30 seconds.
- Automatic reconnection.
- Messages publishing again after reconnection.

