# Task B - IoT Edge Gateway PCB

## Objective

This design describes a compact single-layer IoT edge gateway PCB around an ESP32 DEVKIT V1 38-pin module. The board includes RS485, RTC, DHT22, I2C OLED, reset/config buttons, status LED, 12V input, and isolated external 3.3V power distribution.

## Toolchain Target

Primary target tool:

```text
EasyEDA
```

The files in this folder provide the full design information needed to recreate/export the EasyEDA project:

- `PinMap.csv`
- `Netlist.csv`
- `BOM.csv`
- `source/easyeda_rebuild_spec.json`
- `source/Hardware_Connection_Spec.md`
- `Schematic.pdf`
- `assets/PCB_2D_Layout.png`
- `assets/PCB_3D_Render.png`

Important: The actual EasyEDA cloud share link must be created after opening/recreating the design in your own EasyEDA account.

## Strict Power Rule

External 3.3V modules are not powered from the ESP32 DEVKIT `3V3` pin.

Correct power chain:

```text
12V_IN
  -> MP1584EN buck converter
  -> 5V_BUCK
  -> ESP32 VIN
  -> AMS1117-3.3
  -> 3V3_EXT
  -> OLED, DS3231, DHT22, RS485 logic module
```

The external 3.3V rail is named:

```text
3V3_EXT
```

## Main Pin Map

| Function | ESP32 Pin |
|---|---:|
| I2C SDA | GPIO21 |
| I2C SCL | GPIO22 |
| DHT22 DATA | GPIO4 |
| RS485 RO | GPIO16 |
| RS485 DI | GPIO17 |
| RS485 DE/RE | GPIO27 |
| BOOT/CONFIG button | GPIO0 |
| Indicator LED | GPIO2 |
| RESET button | EN |

## Single-Layer PCB Notes

- Route only on the bottom copper layer.
- Use a GND copper pour.
- Keep the ESP32 antenna area clear.
- Put terminal blocks at the board edge.
- Keep MP1584EN close to the 12V input.
- Keep RS485 module close to the RS485 terminal.
- Use wider traces for power nets than signal nets.

Recommended trace widths:

| Net Type | Width |
|---|---:|
| 12V and GND | 1.0mm to 1.5mm |
| 5V and 3.3V | 0.6mm to 1.0mm |
| Signal | 0.25mm to 0.4mm |

## Export Checklist

After recreating this in EasyEDA, export:

- EasyEDA project link or JSON.
- Schematic PDF.
- 2D PCB layout image.
- 3D PCB render image.
- BOM CSV.

