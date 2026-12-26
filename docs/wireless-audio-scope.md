# SM-T510 Bluetooth audio scope

## User-selected project decision

The HakiOS port for the Samsung Galaxy Tab A SM-T510 will support **wireless/Bluetooth audio only**.

Included:
- Bluetooth audio output to wireless headphones and speakers.
- Bluetooth audio input where supported by the controller, profiles, and HakiOS stack.

Excluded:
- Built-in tablet speakers.
- Wired headphones.
- Other wired audio output.

This is the current user-selected scope and supersedes earlier notes that included built-in or wired audio.

## What is known

The SM-T510 is the Wi-Fi-only Samsung Galaxy Tab A 10.1 (2019), based on Exynos 7904. The exact Bluetooth controller, host transport, firmware requirements, power/reset GPIOs, clocks, and coexistence wiring have not yet been positively identified from the collected evidence.

HakiOS upstream has `drivers/bluetooth/hakios.bt.c`, but the inspected implementation is explicitly a Qualcomm WCN6750 read-only hardware probe for the POCO X5 Pro (redwood), not a generic SM-T510 Bluetooth driver. It cannot be reused as-is for the Exynos 7904 tablet, and it does not provide Bluetooth audio.

## Work required

1. Identify the exact SM-T510 Bluetooth controller and host transport from the device-specific kernel source, device tree, and available firmware/configuration evidence. Current investigation is recorded in `docs/bluetooth-controller-investigation.md`.
2. Identify firmware, calibration, power sequencing, reset, transport, and coexistence requirements.
3. Port and validate the controller transport and HCI integration for HakiOS/XNU.
4. Implement Bluetooth audio profile support, especially A2DP playback; add input profiles only where supported.
5. Connect the Bluetooth audio profile to the HakiOS audio data path.
6. Build and test pairing, playback, pause/resume, connection stability, and reconnect on the actual SM-T510.

## Important separation

Bluetooth data connectivity and Bluetooth audio are different milestones. A controller that can scan or pair is not proof that A2DP audio works.

The Exynos ABOX/COD3035X Linux sources describe the tablet's onboard audio subsystem. They are retained as hardware research but are not the target for the current Bluetooth-only audio scope.

Linux HCI/audio drivers are hardware references. They cannot be assumed to compile unchanged into HakiOS/XNU.

## Current status

- [x] Bluetooth audio selected as the only audio scope.
- [x] HakiOS generic Bluetooth driver source located.
- [ ] Identify exact SM-T510 Bluetooth controller and transport.
- [ ] Port and test SM-T510 Bluetooth controller support.
- [ ] Implement and test Bluetooth audio profiles and playback.
- [ ] Integrate and test wireless audio on HakiOS.

**No working SM-T510 Bluetooth or Bluetooth-audio HakiOS driver is claimed yet.**
