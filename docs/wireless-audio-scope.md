# SM-T510 Bluetooth audio scope

## User-selected project decision

The HakiOS port for the Samsung Galaxy Tab A SM-T510 will support **wireless/Bluetooth audio only**.

Included:
- Bluetooth audio output to wireless headphones and speakers (A2DP).
- Bluetooth audio input where the controller, profiles, and HakiOS stack support it.

Excluded:
- Built-in tablet speakers.
- Wired headphones.
- Other wired audio output.

This is the current user-selected scope and supersedes earlier notes that included built-in or wired audio.

## SM-T510 hardware evidence

The SM-T510 device-specific Linux kernel source has a Samsung SCSC Bluetooth driver under `drivers/misc/samsung/scsc_bt/`. It uses the Samsung Maxwell/SCSC service interface and shared-memory H4 HCI transport, not a confirmed UART transport. Its Bluetooth audio bridge obtains shared memory from ABOX. The device tree also reserves a `btabox_rmem` pool.

The collected kernel configuration enables the Exynos ABOX and COD3035X audio stack. That establishes the Linux hardware path, but does not by itself prove that a native HakiOS Bluetooth-audio route exists.

The exact Bluetooth combo-chip silicon identity is still unconfirmed. Do not assume the SM-T510 uses the same controller as another Exynos tablet or phone.

## HakiOS and external implementation findings

The inspected upstream HakiOS `drivers/bluetooth/hakios.bt.c` is a Qualcomm WCN6750 read-only probe for the POCO X5 Pro. It is not the SM-T510 driver.

A newer HakiOS-derived project, `nespaces/ios-a50-exynos9610`, contains a substantial native SCSC implementation in `core/drivers/wifi/hakios.scsc.c`. Its documented experimental Bluetooth mode starts the SCSC Bluetooth service, sends HCI commands, and exposes HCI events/ACL traffic to iOS through a kernel control. Its README reports that pairing and AirPods controls work on the Galaxy A50, but Bluetooth audio does not yet route to the headphones: A2DP negotiation occurs, while the audio remains on the tablet speaker because the required Apple Bluetooth audio HAL route is not loaded.

This is a valuable architecture reference, **not a drop-in driver**:
- The A50 is Exynos 9610 and its SCSC S620/Maxwell setup, register addresses, firmware, memory map, and power sequence are device-specific.
- The SM-T510 is Exynos 7904; its SCSC transport and firmware integration must be validated against its own kernel and device tree.
- The A50's ABOX and codec implementation is also board-specific and is not the SM-T510 Bluetooth audio route.
- The A50 project's reported A2DP negotiation is not proof of audio playback.

## Required implementation sequence

1. Confirm the SM-T510 controller identity and SCSC firmware/service contract from its own kernel source and device tree.
2. Port the required SCSC core/MIF, firmware lifecycle, shared-memory transport, and Bluetooth service for the SM-T510. Do not copy A50 register values or memory addresses.
3. Connect the resulting HCI transport to HakiOS's Bluetooth control interface and verify discovery, pairing, reconnect, and ACL traffic.
4. Implement the Bluetooth audio profile-to-audio-server route. A2DP negotiation alone is insufficient: the audio server must actually send encoded/PCM audio to the Bluetooth transport.
5. Validate playback, pause/resume, volume, disconnect/reconnect, and supported input profiles on the SM-T510.

## Current status

- [x] Bluetooth audio selected as the only audio scope.
- [x] SM-T510 Samsung SCSC shared-memory H4 transport identified in its Linux source.
- [x] ABOX shared-memory bridge identified in the SM-T510 Linux Bluetooth driver.
- [x] A HakiOS-derived SCSC Bluetooth/HCI implementation found as an architecture reference.
- [ ] Confirm exact SM-T510 combo-chip silicon and firmware identity.
- [ ] Implement and test the SM-T510 SCSC Bluetooth transport in HakiOS.
- [ ] Implement the Bluetooth A2DP audio route in HakiOS/iOS audio services.
- [ ] Test actual wireless playback on the SM-T510.

**No working SM-T510 Bluetooth or Bluetooth-audio HakiOS driver is claimed yet.** The next code milestone is the SM-T510-specific SCSC/HCI transport; actual wireless sound additionally requires the A2DP audio route.
