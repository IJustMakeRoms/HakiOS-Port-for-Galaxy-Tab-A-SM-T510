# SM-T510 Bluetooth audio driver reference

**Target:** Samsung Galaxy Tab A 10.1 (2019), SM-T510 / `gta3xlwifi`, Exynos 7904  
**Status:** reference collected; this is NOT a working HakiOS driver.

## Device-matched source

The closest hardware-matched source is the Samsung Exynos 7904 kernel tree, whose repository description explicitly identifies SM-T510/SM-T515:

- Repository: https://github.com/samsung-exynos7904-devs/android_kernel_samsung_gta3xl
- Bluetooth implementation directory: `drivers/misc/samsung/scsc_bt/`
- Important files include `scsc_bt_module.c`, `scsc_bluez.c`, `scsc_shm.h`, and `scsc_bt_priv.h`.
- The Linux implementation uses Samsung SCSC/Maxwell service management and shared-memory H4 transport. It is a hardware reference, not source that can be dropped unchanged into XNU.

## HakiOS integration reference

- Experimental Exynos HakiOS-derived project: https://github.com/nespaces/ios-a50-exynos9610
- Its SCSC work is for the Galaxy A50 / Exynos 9610, not this Exynos 7904 tablet. Treat it as an architectural reference only. Do not copy board-specific firmware, memory addresses, register values, or power sequencing.

## Required HakiOS work

1. Implement the SM-T510-compatible SCSC/Maxwell service and firmware lifecycle.
2. Implement shared-memory H4 transmit/receive and connect it to HakiOS's board Bluetooth controller interface.
3. Bring up the Bluetooth host stack and verify pairing.
4. Implement the A2DP audio route, including codec negotiation, SBC where negotiated, packetization, and ACL/L2CAP transport.
5. Test actual continuous playback through Bluetooth headphones, including pause, resume, and reconnect.

## Important distinction

The Linux kernel source contains the device's Bluetooth hardware implementation, but it is not a HakiOS/XNU driver. The A50 project is not a ready-made working SM-T510 Bluetooth audio driver. No driver in this repository should be labelled working until it builds for HakiOS and has been tested on the SM-T510 with audible Bluetooth playback.

Do not flash or install this reference document or any untested driver binary.
