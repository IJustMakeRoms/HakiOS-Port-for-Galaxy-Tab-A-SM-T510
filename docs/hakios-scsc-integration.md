# HakiOS Bluetooth transport integration contract for SM-T510

## Purpose

This document records the verified interface between HakiOS's Darwin Bluetooth host bridge and the Samsung SCSC Bluetooth transport used by the Galaxy Tab A SM-T510. It is an implementation contract, not a claim that the driver is complete or working.

The selected audio scope remains Bluetooth audio only. Built-in speakers and wired headphones are excluded.

## Verified HakiOS side

The inspected HakiOS source has a generic controller interface in `include/board/bt.h`:

- `send(h4, length)`: transmit one complete H4 packet.
- `receive(h4, room, wait_ms)`: receive one complete H4 packet, or report that none arrived.
- `kick()`: interrupt a waiting receive when the host has data to send.
- `board_bt_start(controller)`: attach the controller to the existing Darwin Bluetooth host bridge.

The host bridge in `drivers/board/bt_host.c` publishes the IORegistry Bluetooth service and the `com.apple.uart.sk.bluetooth` kernel control/Skywalk packet channel expected by Darwin's `bluetoothd`. It moves complete H4 packets between the controller and Darwin. This is a better integration point than inventing a second Bluetooth host stack.

The current HakiOS WCN6750 driver is not suitable for this tablet: it is Qualcomm-specific and its board transport is UART. The generic host bridge is reusable; the WCN6750 controller bring-up is not.

Source revision inspected: `af2c28996adea7dabcc63fe323a8170e1e8b9dd3` in `oosexgang/hakios-xnu-kernel`.

## Verified SM-T510 side

The SM-T510 kernel source at `gta3xlwifi-dev/android_kernel_gta3xlwifi`, commit `18ac31143afefd3225e46410179091c01ce29d0f`, contains:

- `drivers/misc/samsung/scsc_bt/scsc_bt_module.c`: Samsung SCSC Bluetooth service lifecycle, firmware/configuration, interrupts, shared-memory setup, and Bluetooth audio bridge setup.
- `drivers/misc/samsung/scsc_bt/scsc_bluez.c`: adapts the SCSC H4 read/write interface into a Linux HCI device.
- `drivers/misc/samsung/scsc_bt/scsc_shm.h`: declares the shared-memory H4 read/write/poll interface.
- SCSC service integration through Samsung Maxwell/MIF APIs, including service ID BT.
- A Bluetooth-to-ABOX shared-memory interface. The Linux source explicitly requires ABOX registration before the Bluetooth audio interface is probed.

This is not a UART HCI controller. The H4 packet format is shared, but the underlying transport is Samsung SCSC shared memory and firmware service.

## Required native implementation

The SM-T510 implementation must provide the generic HakiOS controller callbacks using the tablet's actual SCSC service:

1. Port or implement the minimum SCSC core/MIF service lifecycle needed to start and stop the BT service safely.
2. Obtain and validate the correct SM-T510 firmware/configuration through the platform's supported firmware mechanism. Do not substitute another Exynos device's firmware.
3. Implement shared-memory H4 transmit and receive, including interrupt delivery, packet boundaries, backpressure, recovery, and teardown.
4. Implement `kick()` so Darwin host writes wake a blocked shared-memory receive.
5. Pass those callbacks to `board_bt_start()`, then validate controller reset, HCI events, scanning, pairing, reconnect, and sustained ACL traffic.

The existing HakiOS Bluetooth host bridge is currently documented as supporting pairing of keyboards and game controllers on its reference device. Its documentation also notes that the reference UART setup is 115200 baud and is not suitable evidence of audio throughput. The SM-T510 SCSC path needs its own sustained-throughput and latency validation.

## Bluetooth audio is a separate completion gate

A successful HCI connection or A2DP negotiation is not proof of sound output.

HakiOS's audio server exposes `/dev/hakios-audio` and a PCM sink callback. The tablet port still needs a real route from Darwin's Bluetooth audio service/profile to the SM-T510 controller's ACL transport, with the required codec/profile negotiation and continuous audio packet delivery. The Samsung Linux BT-to-ABOX shared-memory code is valuable hardware documentation, but it cannot be copied into XNU unchanged and does not itself provide a ready-made HakiOS A2DP sink.

The Bluetooth output milestone is complete only after real headphones receive continuous audio on the SM-T510, including pause/resume and reconnect tests.

## Status

- [x] Confirmed HakiOS has a generic H4 controller callback interface and Darwin Bluetooth host bridge.
- [x] Confirmed SM-T510 uses Samsung SCSC shared-memory H4 rather than a verified UART transport.
- [x] Identified the correct HakiOS integration boundary: implement the SCSC transport as a `board_bt_controller` and hand it to `board_bt_start()`.
- [ ] Implement SM-T510 SCSC core/MIF service support.
- [ ] Implement SM-T510 shared-memory H4 callbacks and connect them to the HakiOS host bridge.
- [ ] Validate HCI operation and sustained ACL throughput on hardware.
- [ ] Implement and validate the actual Darwin Bluetooth audio route and A2DP playback.

**No working SM-T510 HakiOS Bluetooth driver or wireless audio playback is claimed by this document.**


## Audio data-path contract (verified source interfaces)

The HakiOS audio interface in `userland/src/hakios.audio.h` defines one fixed output format:

- 48,000 frames/second.
- Stereo, signed 16-bit little-endian PCM.
- Four bytes per audio frame.
- The kernel offers frames to a registered `hakios_audio_sink_t` callback. The callback runs in the audio writer's thread and must not block; it returns the number of frames accepted.

This is a PCM source interface, not a Bluetooth audio transport. It does not perform A2DP negotiation, SBC encoding, RTP packetization, L2CAP channel management, or HCI ACL transmission.

The SM-T510 Linux SCSC source confirms a separate Bluetooth audio integration point: `scsc_bt_module.c` owns a `scsc_bt_audio_driver` and `scsc_bt_audio` instance, maps the ABOX shared-memory area, and probes/removes the audio bridge with the Bluetooth service. This is evidence of Samsung's hardware-side audio bridge, not a drop-in XNU driver or proof that HakiOS can send audio to headphones.

Therefore the complete wireless playback path still needs all of these verified pieces:

1. A working SCSC/MIF HCI transport and Darwin Bluetooth host stack.
2. A Darwin Bluetooth audio profile/route that selects the connected headphones.
3. A compatible A2DP source implementation, including codec negotiation and SBC encoding where negotiated.
4. Packetization and timely ACL/L2CAP delivery over the SCSC HCI transport.
5. A bounded, non-blocking PCM-to-A2DP queue so the HakiOS audio writer never stalls.

A pairing-only milestone is not an audio milestone. Completion means audible continuous playback through the user's JBL headphones, followed by pause/resume and reconnect testing on the actual SM-T510.
