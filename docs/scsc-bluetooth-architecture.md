# Samsung SCSC Bluetooth architecture for SM-T510

## Scope
HakiOS on the Samsung Galaxy Tab A SM-T510 targets Bluetooth audio only. Built-in speakers and wired headphones are out of scope.

## Source basis
Device kernel repository:
- https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi
- Pinned commit: `18ac31143afefd3225e46410179091c01ce29d0f`

Samsung Bluetooth implementation:
- `drivers/misc/samsung/scsc_bt/Kconfig`
- `drivers/misc/samsung/scsc_bt/Makefile`
- `drivers/misc/samsung/scsc_bt/scsc_bt_module.c`
- `drivers/misc/samsung/scsc_bt/scsc_bluez.c`
- `drivers/misc/samsung/scsc_bt/scsc_shm.h`
- `drivers/misc/samsung/scsc_bt/scsc_bt_priv.h`
- `drivers/misc/samsung/scsc/Kconfig`
- `arch/arm64/boot/dts/exynos/dtbo/exynos7885-rmem.dtsi`

## Architecture established by source
1. The Samsung Bluetooth kernel module is `SCSC_BT`, and it depends on `SCSC_CORE`.
2. The driver opens the Bluetooth service through Samsung's Maxwell/SCSC service API using `SCSC_SERVICE_ID_BT`.
3. HCI traffic uses Samsung's shared-memory H4 interface. The source exposes `scsc_bt_shm_h4_read()` and `scsc_bt_shm_h4_write()`; BlueZ-facing code registers a normal HCI device above this transport.
4. The driver creates shared-memory structures for BHCS (Bluetooth Host Configuration Service) and BSMHCP (Bluetooth Shared Memory Host Controller Protocol).
5. The host configuration file is named `bt.hcf`, requested through the SCSC/Maxwell firmware/configuration service.
6. The SCSC service manages firmware lifecycle. This is not a simple UART controller where HakiOS can just open a serial port and send H4 packets.
7. The driver includes a Bluetooth-to-ABOX shared-memory integration. It asks the SCSC service for ABOX shared memory, maps the BT/ABOX region, and initializes the shared audio interface structure. The code comments that the ABOX driver must register first for audio routing.
8. The device tree reserves a `btabox_rmem` pool with compatible `exynos,btabox_rmem`. The previously collected live device tree reports a 4 MiB dynamic pool. This is consistent with the source's Bluetooth audio shared-memory integration.

## Implications for HakiOS
- Do not write a guessed UART HCI driver for this target based only on generic kernel files.
- The likely porting foundation is the SCSC core/MIF service lifecycle plus the SCSC Bluetooth shared-memory HCI protocol.
- HakiOS will need an appropriate native transport/HCI layer and a compatible Bluetooth host stack.
- For wireless audio, the Samsung BT/ABOX shared-memory interface is a key hardware reference. HakiOS still needs a native audio routing implementation and an A2DP profile/codec path.
- The Linux SCSC sources depend on Linux kernel primitives and Samsung platform services. They cannot be compiled unchanged into XNU/HakiOS.
- The kernel source reveals the architecture but does not prove the matching Maxwell firmware and `bt.hcf` are present in the current Android firmware partition. Do not copy proprietary firmware blobs into the repository without verifying licensing and provenance.

## Work sequence
1. Identify and inventory the exact SCSC core/MIF platform dependencies used by the SM-T510 build.
2. Locate the matching device firmware/configuration assets and document provenance without committing restricted blobs.
3. Map the SCSC shared-memory protocol and interrupt/event lifecycle to a native HakiOS transport.
4. Bring up HCI first and validate controller initialization, scan, pair, and reconnect.
5. Implement Bluetooth audio routing through the BT/ABOX shared-memory interface and A2DP output.
6. Test real wireless headphones/speakers on the SM-T510.

## Status
- [x] Device kernel source contains Samsung SCSC Bluetooth driver.
- [x] HCI transport identified as Samsung SCSC shared-memory H4, not a confirmed UART path.
- [x] SCSC Maxwell firmware/configuration dependency identified; host config filename is `bt.hcf`.
- [x] Bluetooth/ABOX shared-memory audio integration identified.
- [ ] Port SCSC core/MIF and Bluetooth transport to HakiOS.
- [ ] Implement HakiOS Bluetooth audio routing and A2DP.
- [ ] Build and test on SM-T510.

**No working HakiOS Bluetooth driver or wireless audio implementation is claimed.**
