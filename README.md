# SmartData Phase 1 Practical Take-Home Task

Candidate:

```text
Monour Hosan Saif
```

Position:

```text
Junior Embedded IoT Engineer Intern
```

## Contents

```text
Task A/
  firmware/
  README.md
  wokwi_link.txt
  demo_video_link.txt

Task B/
  README.md
  BOM.csv
  PinMap.csv
  Netlist.csv
  Schematic.pdf
  PCB_2D_Layout.png
  PCB_3D_Render.png
  EasyEDA_Project_Link.txt
  source/
  assets/
```

## Task A Summary

Task A contains PlatformIO firmware for an ESP32 environmental MQTT node.

Main features:

- Simulated temperature and humidity readings.
- JSON payload publishing every 5 seconds.
- MQTT publishing to `broker.emqx.io`.
- Non-blocking WiFi and MQTT reconnection state machine.
- No `delay()`-based reconnect loop.
- Demo MQTT disconnect test for video proof.

## Task B Summary

Task B contains a compact single-layer ESP32 industrial edge gateway PCB design package.

Main features:

- ESP32 DEVKIT V1 38-pin module.
- MP1584EN 12V-to-5V buck converter.
- AMS1117-3.3 external 3.3V rail.
- TTL-to-RS485 module.
- DS3231 RTC module.
- DHT22 sensor.
- 0.96 inch I2C OLED.
- RESET and BOOT/CONFIG buttons.
- GPIO2 indicator LED.
- 12V input and RS485 output terminal blocks.

Critical power rule:

```text
External 3.3V modules are powered from AMS1117-3.3 through 3V3_EXT.
They are not powered from the ESP32 DEVKIT 3V3 pin.
```

## Notes Before Final Submission

Fill these files before sending:

- `Task A/wokwi_link.txt`
- `Task A/demo_video_link.txt`
- `Task B/EasyEDA_Project_Link.txt`

For the strongest submission, recreate the Task B design in EasyEDA using the provided pin map, netlist, BOM, and rebuild spec, then replace the generated concept images with official EasyEDA exports.

