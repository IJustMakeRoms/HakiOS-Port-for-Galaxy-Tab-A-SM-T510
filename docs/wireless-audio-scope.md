# SM-T510 wireless audio scope

## Updated project decision

Bluetooth audio is now included in the HakiOS port scope, alongside:
- Built-in tablet speakers (first priority)
- Wired headphone output, if the board's audio routing supports it
- Bluetooth wireless audio (later milestone)

This document supersedes the earlier statement in `audio-driver-porting.md` that wireless audio was out of scope.

## What is known

The SM-T510 is the Wi-Fi-only Samsung Galaxy Tab A 10.1 (2019), based on Exynos 7904. The device's Bluetooth controller and its exact transport, firmware requirements, power/reset GPIOs, clocks, and coexistence wiring have not yet been positively identified from the collected evidence.

HakiOS common currently contains a generic Bluetooth driver source at `drivers/bluetooth/hakios.bt.c`. Its existence does not establish compatibility with the SM-T510 controller, and it does not by itself provide Bluetooth audio.

## Work required

1. Identify the exact SM-T510 Bluetooth controller and host transport from the device-specific kernel source and device tree.
2. Identify firmware, calibration, power sequencing, reset, UART/USB transport, and coexistence requirements.
3. Port and validate the controller transport and HCI integration for HakiOS/XNU.
4. Add the Bluetooth audio profile and audio routing required by the supported headset types.
5. Integrate Bluetooth audio with the Exynos ABOX/COD3035X audio path and HakiOS sound subsystem.
6. Build and test pairing, connection stability, playback, pause/resume, and reconnect on the actual SM-T510.

## Important separation

Bluetooth data connectivity and Bluetooth audio are different milestones. A controller that can scan or pair is not proof that A2DP audio works. Likewise, the tablet's Exynos ABOX/COD3035X speaker path is separate from Bluetooth audio transport.

The Linux kernel sources are hardware references. Linux HCI/ASoC drivers cannot be assumed to compile unchanged into HakiOS/XNU.

## Current status

- [x] Bluetooth audio added to project scope by user decision.
- [x] HakiOS generic Bluetooth driver source located.
- [ ] Identify exact SM-T510 Bluetooth controller and transport.
- [ ] Port and test SM-T510 Bluetooth controller support.
- [ ] Implement and test Bluetooth audio profiles and playback.
- [ ] Integrate and test with HakiOS audio routing.

**No working SM-T510 Bluetooth or Bluetooth-audio HakiOS driver is claimed yet.**
