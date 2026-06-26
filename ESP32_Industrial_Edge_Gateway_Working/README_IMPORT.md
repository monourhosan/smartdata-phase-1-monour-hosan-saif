# ESP32 Industrial Edge Gateway - Working CAD Package

This package was rebuilt from the supplied 2D/3D concept images plus the provided BOM, netlist, and pin map.

## Main working file

Open this file in KiCad:

```text
ESP32_Industrial_Edge_Gateway.kicad_pcb
```

The PCB is an editable single-layer board:

- Board size: 140 mm x 80 mm
- Routing layer used: `B.Cu`
- GND copper pour zone included on `B.Cu`
- ESP32 antenna keepout marked on silkscreen
- Terminal blocks placed at board edges
- MP1584EN placed near 12V input
- RS485 module placed near RS485 output
- External module power rail is `3V3_EXT` from the AMS1117 output

## EasyEDA import note

The original `ESP32_Industrial_Edge_Gateway.json` is included as:

```text
EasyEDA_schematic_import.json
```

In the EasyEDA dialog shown in your screenshot, choose `Import File`, not `Import File and Extract Libs`. The warning `No Libs!` appears because that JSON has primitive schematic drawing data and no extractable library blocks.

For an editable PCB in EasyEDA, import the KiCad board file from this package using EasyEDA's KiCad import option, then verify every footprint before ordering boards.

## Manufacturing caution

This is a working editable CAD rebuild from concept images. Before sending to fabrication:

- Confirm exact real module dimensions and pin order for your MP1584EN, RS485, OLED, DS3231, DHT22, and ESP32 DevKit boards.
- Refill zones in KiCad/EasyEDA.
- Run DRC/ERC.
- Verify the RS485 module is 3.3V logic compatible for ESP32 GPIO.
- Keep external modules powered from `3V3_EXT`, not from the ESP32 DevKit `3V3` pin.

## Nets

| Net | Connection 1 | Connection 2 | Connection 3 | Connection 4 | Connection 5 | Notes |
| --- | --- | --- | --- | --- | --- | --- |
| 12V_IN | J1 pin 2 | U2 MP1584EN IN+ | J2 pin 4 |  |  | Main 12V input and 12V output to RS485 terminal |
| GND | J1 pin 1 | U2 IN- | U2 OUT- | U1 ESP32 GND | J2 pin 3 | Common board ground |
| GND | U3 AMS1117 GND | U4 RS485 GND | U5 DS3231 GND | U6 OLED GND | S1 DHT22 GND | Common module ground |
| 5V_BUCK | U2 MP1584EN OUT+ | U1 ESP32 VIN | U3 AMS1117 VIN | C1 positive |  | Buck output rail |
| 3V3_EXT | U3 AMS1117 VOUT | U4 RS485 VCC | U5 DS3231 VCC | U6 OLED VCC | S1 DHT22 VCC | External 3.3V rail |
| 3V3_EXT | R2 10k side 1 | C2 positive |  |  |  | DHT22 pull-up and output decoupling |
| SDA | U1 GPIO21 | U5 DS3231 SDA | U6 OLED SDA |  |  | I2C data |
| SCL | U1 GPIO22 | U5 DS3231 SCL | U6 OLED SCL |  |  | I2C clock |
| DHT_DATA | U1 GPIO4 | S1 DHT22 DATA | R2 10k side 2 |  |  | DHT22 data with pull-up |
| RS485_RO | U1 GPIO16 | U4 RS485 RO |  |  |  | UART2 RX |
| RS485_DI | U1 GPIO17 | U4 RS485 DI |  |  |  | UART2 TX |
| RS485_DE_RE | U1 GPIO27 | U4 RS485 DE | U4 RS485 RE |  |  | Direction control |
| RS485_A | J2 pin 1 | U4 RS485 A+ |  |  |  | Differential bus A |
| RS485_B | J2 pin 2 | U4 RS485 B- |  |  |  | Differential bus B |
| BOOT_SW | U1 GPIO0 | SW2 side 1 |  |  |  | Boot/config button |
| RESET_SW | U1 EN | SW1 side 1 |  |  |  | Reset button |
| LED_GPIO2 | U1 GPIO2 | R1 330R side 1 |  |  |  | Indicator LED drive |
| LED_ANODE | R1 330R side 2 | D1 anode |  |  |  | LED current limit |
| GND | D1 cathode | SW1 side 2 | SW2 side 2 | C1 negative | C2 negative | Return paths |
|  |  |  |  |  |  |  |

## Pin Map

| Function | ESP32 Pin | Direction | Connected Device | Notes |
| --- | --- | --- | --- | --- |
| I2C SDA | GPIO21 | Bidirectional | OLED SDA and DS3231 SDA | Shared I2C bus |
| I2C SCL | GPIO22 | Output | OLED SCL and DS3231 SCL | Shared I2C bus |
| DHT22 DATA | GPIO4 | Input |  DHT22 DATA | Use 10k pull-up to 3V3_EXT |
| RS485 RO | GPIO16 | Input | RS485 module RO | ESP32 Serial2 RX |
| RS485 DI | GPIO17 | Output | RS485 module DI | ESP32 Serial2 TX |
| RS485 DE/RE | GPIO27 | Output | RS485 module DE and RE tied together | Direction control |
| BOOT/CONFIG | GPIO0 | Input | BOOT tactile switch | Button pulls GPIO0 to GND |
| Indicator LED | GPIO2 | Output | LED through 330R resistor | Required status LED |
| RESET | EN | Input | RESET tactile switch | Button pulls EN to GND |
| ESP32 Power | VIN | Power input | 5V_BUCK | Do not use ESP32 3V3 to power external modules |
| Ground | GND | Power ground | All modules | Common ground |
|  |  |  |  |  |
