# Hardware inventory

Record exact markings and verify every pinout against the matching schematic/datasheet before wiring.

| Item | Current record | Verification still required |
|---|---|---|
| STM32 development board | User identifies it as STM32F4DISCOVERY, MB997 family, STM32F407VGT6, integrated ST-LINK/V2, Mini-USB | Photograph PCB revision and fitted MEMS IC marking; verify against matching ST schematic |
| ESP32 board | ESP32-WROOM-32, CP2102 USB-UART, micro-USB | Record exact module/board revision and exposed pin labels |
| Arduino | Arduino UNO R3, USB Type-B | Record board revision if needed |
| Temperature/humidity | DHT22 module | Verify module pinout, supply range and data-line pull-up voltage |
| Motion | PIR module | Verify exact module, output level and retrigger behavior |
| Breadboard/wires | Available | Check wire quality and common-ground requirements |
| Additional modules | Planned: BMP280, ADS1115, LDR/potentiometer; optional INA219 | Verify exact breakout schematic, logic voltage and pull-up configuration before connection |

## Electrical safety

- Never assume a module output is safe for a 3.3 V MCU because the module itself is powered from 3.3 V or 5 V.
- Verify the sensor board's regulator, level shifters and pull-ups from its schematic or measurement before wiring.
- Power down before changing connections.
- Do not connect this educational prototype to mains voltage or an industrial motor.
- Current/voltage experiments must use an appropriately rated, isolated low-voltage bench setup.
