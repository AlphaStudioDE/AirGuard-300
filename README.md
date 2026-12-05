# AirGuard 300

Safety-first chamber heating, filtration and air monitoring for enclosed 3D printers. The Snapmaker U1 is the first target; printer profiles are planned for other enclosed Klipper machines.

## Why I built it

If the controller tells a heater to switch off and it stays on, what stops it? That question shaped AirGuard 300. The design pairs a solid-state relay for normal heating with a separate relay for cutoff. A current sensor lets the controller compare what it requested with what the heater is actually doing.

The custom ESP32-S3 board takes 12 V DC. The 230 V heater circuit stays off the controller PCB. The design includes temperature sensing, fan feedback and local audible alarms. Printer profiles are intended to adapt the integration without overriding the controller's safety limits.

## Project status

The first five Rev. 1 controller boards have arrived. The complete heater has not yet been assembled. My goal is to share the first measurements from the Snapmaker U1 by December 28, 2026.

This repository currently hosts the project overview. Hardware design files, firmware, build instructions and licensing details are not part of this initial publication. This overview is not a mains wiring guide.
