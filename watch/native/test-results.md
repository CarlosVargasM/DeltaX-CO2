# Native core host verification — 2026-12-09
Exact source blob: `9b70354925e3642cce0cd357cad11a7d85f85cc6` (verified with git hash-object against fetched repository source).
Compiler: GCC 14.2.0 (Debian 14.2.0-19).
Command: `cc -std=c11 -Wall -Wextra -Werror -DDX_SELF_TEST dx_watch_core.c -o dx_test && ./dx_test`
Result: exit 0; `DeltaX watch core: self-test passed`. All 14 assert expressions passed. Synthetic test packets only; no actual sensor readings or physical watch tested. No target cross-compilation, BLE adapter, display driver, or firmware installation verified.
Support contact for exact factory firmware and hardware documentation verified on Google Play: https://play.google.com/store/apps/details?id=com.wakeup.howear . No email sent.
