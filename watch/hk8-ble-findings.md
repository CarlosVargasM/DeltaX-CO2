# HK8 PRO MAX — BLE diagnostic, 2026-12-09

Observed on physical device using nRF Connect: connection and discovery successful; NUS RX 6e400002-b5a3-f393-e0a9-e50e24dcca9e supports R/W/WNR, TX 6e400003-b5a3-f393-e0a9-e50e24dcca9e supports R/W/WNR/N. Additional paired channels use service UUIDs 6e400011-b5a3-f393-e0a9-e50e24dcca9e and 00000000-0000-0000-6473-5f696c666973. No address or personal identifiers retained.

Upon enabling TX notifications, seven frames arrived, including device info `AB 00 11 FF 92 C0 0A 02 00 8B 1D 00 00 00 00 28 0F E2 19 80` and info2 `AB 00 11 FF 9B 00 20 01 00 00 00 00 00 00 00 00 00 00 00 80`. Subsequent attempt to send device info command used ASCII instead of binary and yielded no new reply. No repeat necessary for current interpretation.

Reference (reverse engineered on a different Wearfit model): https://github.com/milcorix/wearfit-pro-ble/blob/master/PROTOCOL.md . Tentative decoding: version 10.02, model code 0x8B1D = 35613; 0x9B byte 15 = 0, suggesting no JS mini-app runtime; 0x92 byte 17 = 0xE2 indicates extended messages and weather under this reference. Actual notification display and dynamic custom face support not yet tested. Do not modify firmware or send undocumented commands. Next: test vendor companion notification display, then assess dynamic watchface capabilities independently. No changes to main or sensor sampling cadence.
