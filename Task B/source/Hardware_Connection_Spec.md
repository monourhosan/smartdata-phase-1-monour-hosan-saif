# Hardware Connection Specification

## Power

Input terminal `J1`:

```text
J1-1: GND
J1-2: 12V_IN
```

Power conversion:

```text
12V_IN -> U2 MP1584EN buck converter -> 5V_BUCK
5V_BUCK -> ESP32 VIN
5V_BUCK -> U3 AMS1117-3.3 -> 3V3_EXT
```

External 3.3V components use `3V3_EXT`, not the ESP32 DEVKIT `3V3` pin.

## RS485 Terminal

Output terminal `J2`:

```text
J2-1: A+
J2-2: B-
J2-3: GND
J2-4: 12V+
```

RS485 module wiring:

```text
RO -> ESP32 GPIO16
DI -> ESP32 GPIO17
DE and RE -> ESP32 GPIO27
A+ -> J2-1
B- -> J2-2
VCC -> 3V3_EXT
GND -> GND
```

Use a 3.3V-compatible TTL-to-RS485 module, or confirm the module's TTL output is safe for ESP32 GPIO.

## I2C Bus

OLED and DS3231 share the same I2C bus:

```text
ESP32 GPIO21 -> SDA
ESP32 GPIO22 -> SCL
```

Both modules:

```text
VCC -> 3V3_EXT
GND -> GND
```

## DHT22

```text
VCC -> 3V3_EXT
GND -> GND
DATA -> ESP32 GPIO4
10k pull-up -> DATA to 3V3_EXT
```

## Buttons

Reset:

```text
EN -> tactile switch -> GND
```

Boot/config:

```text
GPIO0 -> tactile switch -> GND
```

## Indicator LED

```text
GPIO2 -> 330R resistor -> LED anode
LED cathode -> GND
```

## Layout Constraints

- Single-layer routing only.
- Use wider power traces.
- Keep ESP32 antenna area clear of copper and components.
- Place terminal blocks on board edges.
- Place MP1584EN near the 12V input.
- Place RS485 module near the RS485 terminal.

