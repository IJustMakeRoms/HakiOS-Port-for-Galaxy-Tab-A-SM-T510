# SM-T510 audio support scope

## User-selected scope

HakiOS audio support for the Samsung Galaxy Tab A SM-T510 is **wireless/Bluetooth audio only**.

Included:
- Bluetooth audio output to wireless headphones and speakers.
- Bluetooth audio input where the controller, profiles, and HakiOS stack support it.

Explicitly excluded:
- Built-in tablet speakers.
- Wired headphone output.
- Other wired audio output.

This scope supersedes earlier project notes that prioritised the built-in speakers or wired headphones.

## Important architecture distinction

Bluetooth audio does not require enabling the tablet's built-in speaker path. The Exynos ABOX/COD3035X Linux audio sources documented in `exynos7904-audio-driver-source-map.md` describe the onboard audio subsystem; they are useful reference material but are **not** the priority for the selected Bluetooth-only scope.

Bluetooth audio still needs:
1. Identification of the SM-T510 Bluetooth controller, host transport, firmware, and power/reset sequence.
2. A working HakiOS/XNU Bluetooth controller transport and HCI integration.
3. Bluetooth audio profile support, including A2DP playback and any supported input profile.
4. An audio data path and routing from HakiOS to the Bluetooth profile/transport.
5. Pairing, playback, pause/resume, disconnect, and reconnect tests on the actual SM-T510.

Linux drivers are hardware references, not drop-in HakiOS drivers.

## Current status

- [x] Bluetooth audio selected as the only audio output scope.
- [ ] Identify exact SM-T510 Bluetooth controller and transport.
- [ ] Port and test SM-T510 Bluetooth controller support.
- [ ] Implement Bluetooth audio profiles and playback.
- [ ] Build and test wireless audio on the actual SM-T510.

**No working HakiOS Bluetooth or Bluetooth-audio driver is claimed yet.**
