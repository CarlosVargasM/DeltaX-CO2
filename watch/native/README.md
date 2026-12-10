# DeltaX CO2 Watch — native development
Target: HK8 PRO MAX firmware 10.02, kernel TG0719-10, tentative model code 35613. Exact SoC and board unverified. Separate from the existing desktop CO2 application.

## Source implemented
dx_watch_core.c: real measurement packet decoding, sequence validation, session min/max, 60-reading history, stale data detection, configurable refresh and alert latch. No synthetic values in production core. Self-test: `cc -std=c11 -Wall -Wextra -Werror -DDX_SELF_TEST dx_watch_core.c -o dx_test && ./dx_test`. Not a flashable firmware.

## Firmware track
- Official SDK https://github.com/OpenSiFli/SiFli-SDK and SiFli Impeller/J-Link tools (UART/SWD). SDK support for a chip is not proof of compatibility with this board.
- OpenEZIP https://github.com/xeossys/OpenEZIP documents native watchface packages for a different firmware (2.09, equipment 6167). Do not flash those files on 10.02.
- Obtain original exact firmware package and hardware identification; confirm partition map, panel/touch, power management and BLE transport. Preserve factory calibration and unique device data.
- Confirm a full backup and a demonstrable recovery route before replacing firmware. No generic SDK image, erase or unverified OTA.
- Choose native module installation if supported, otherwise build board-specific firmware using SDK. Independent application is the goal, not merely notifications.

## Integration contract
Custom service/characteristic UUIDs and secure paired BLE adapter still to implement. Proposed packet DX version 1: magic 2 bytes, version 1 byte, sequence uint32 LE, concentration uint16 LE. This is a new protocol, NOT a command for stock firmware. Refresh setting independent of measurement acquisition; default 1000 ms is provisional and configurable, not a user requirement. Display adapter should show stale/no reading, live ppm, history, session min/max, and alert indication. Physical alarm/display/BLE adapters and official DeltaX logo not yet integrated. No device flash or compilation for target performed. 
