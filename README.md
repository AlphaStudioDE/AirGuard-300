# AirGuard 300

Safety-first chamber heating, filtration and air monitoring for enclosed 3D printers. The Snapmaker U1 is the first target; printer profiles are planned for other enclosed Klipper machines.

## Why I built it

If the controller tells a heater to switch off and it stays on, what stops it? That question shaped AirGuard 300. The design pairs a solid-state relay for normal heating with a separate relay for cutoff. A current sensor lets the controller compare what it requested with what the heater is actually doing.

The custom ESP32-S3 board takes 12 V DC. The 230 V heater circuit stays off the controller PCB. The design includes temperature sensing, fan feedback and local audible alarms. Printer profiles are intended to adapt the integration without overriding the controller's safety limits.

## Project status

The first five Rev. 1 controller boards have arrived. The complete heater has not yet been assembled. My goal is to share the first measurements from the Snapmaker U1 by December 28, 2026.

## Project files

- [KiCad 10 project](hardware/AirGuard_300_Rev1.kicad_pro), [schematic](hardware/AirGuard_300_Rev1.kicad_sch) and [PCB layout](hardware/AirGuard_300_Rev1.kicad_pcb): Rev. 1, production file revision **v0.77**. Open the project with the standard KiCad libraries installed.
- [Assembly BOM](assembly/BOM_grouped.csv) and [component placements](assembly/CPL_full_top.csv): top-side assembly, excluding DNP parts. BOOT and RESET switches are intentionally not populated.
- [Fabrication package](manufacturing/): production Gerber/drill ZIP, drill report and original DRC report, including its warnings.
- [Mating plugs](docs/CONNECTOR_MATING_CHECKLIST_v0_77.md), [fixed pin map](firmware/docs/BOARD_PIN_MAP.md), [silkscreen aliases](docs/Silkscreen_alias_map.md) and [first assembly sequence](firmware/docs/FIRST_ASSEMBLY_SEQUENCE.md). Read the Rev. 1 adapter notes before connecting external modules.
- [Firmware sources](firmware/) and [implementation status](firmware/README.md): development firmware for the ESP32-S3, not a release for operating a heater. To compile, open an ESP-IDF 5.3.5 environment, change to `firmware/` and run `idf.py build`. No board connection is needed to build.

AirGuard 300 hardware design, assembly and fabrication files: [CERN-OHL-P-2.0](hardware/LICENSE) (permissive). Original hardware design by Damian Borkowski. Firmware: [Apache-2.0](firmware/LICENSE), with its [attribution notice](firmware/NOTICE).
