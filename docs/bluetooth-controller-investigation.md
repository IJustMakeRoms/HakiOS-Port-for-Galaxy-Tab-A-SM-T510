# SM-T510 Bluetooth controller investigation

## Target
- Device: Samsung Galaxy Tab A 10.1 (2019), Wi-Fi model SM-T510
- Codename: `gta3xlwifi`
- SoC: Exynos 7904
- Project audio scope: Bluetooth/wireless audio only

## Confirmed from Samsung's product specification
Samsung lists Bluetooth 5.0 and the A2DP audio profile for the SM-T510. This confirms the product supports Bluetooth audio under its original software, but it does not identify the radio chipset or prove HakiOS compatibility.

Reference: https://www.samsung.com/ie/business/tablets/galaxy-tab-a/galaxy-taba-t510-sm-t510nzsdbtu/

## Device-specific kernel-source inspection
Kernel source examined:
- Repository: https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi
- Commit: `18ac31143afefd3225e46410179091c01ce29d0f`
- SM-T510 device-tree overlay: `arch/arm64/boot/dts/exynos/dtbo/exynos7904-gta3xlwifi_eur_open_03.dts`
- Common device-tree include: `arch/arm64/boot/dts/exynos/dtbo/exynos7904-gta3xlwifi_common.dtsi`
- GPIO include: `arch/arm64/boot/dts/exynos/dtbo/exynos7904-gta3xlwifi_eur_open_gpio_03.dtsi`

Findings:
- The SM-T510 overlay includes the device-specific common and GPIO DTSI files.
- The inspected common DTSI and GPIO DTSI do not expose a clearly identified Bluetooth controller node or a confirmed Bluetooth host transport.
- The GPIO DTSI defines UART0 pin groups, but the available excerpt does not establish that UART0 is the Bluetooth transport. Do not assume it is.
- The kernel source contains Broadcom Bluetooth support files such as `drivers/bluetooth/hci_bcm.c` and `drivers/bluetooth/btbcm.c`, and Broadcom Wi-Fi SDIO support including BCM43455 firmware-name definitions. These are generic kernel support capabilities, not proof that this tablet uses a Broadcom combo chip or BCM43455.
- A reserved `wifibt_if` memory region in the collected live device tree is not sufficient to identify the chip.

## HakiOS source compatibility
The upstream HakiOS file `drivers/bluetooth/hakios.bt.c` was inspected. Its implementation is explicitly a read-only probe for the Qualcomm WCN6750 radio in the POCO X5 Pro. It reads Qualcomm-specific TLMM GPIOs and is not a generic Bluetooth transport driver.

It must not be copied or adapted by swapping guessed GPIO numbers. The SM-T510 needs its own verified controller, transport, power, reset, clock, and firmware details.

## Major new finding: Samsung SCSC Bluetooth stack
The device kernel source contains a Samsung-specific Bluetooth implementation under `drivers/misc/samsung/scsc_bt/`, not merely generic UART/SDIO Bluetooth support.

Relevant files at the pinned kernel commit:
- `drivers/misc/samsung/scsc_bt/scsc_bt_module.c`
- `drivers/misc/samsung/scsc_bt/scsc_bluez.c`
- `drivers/misc/samsung/scsc_bt/scsc_shm.c`
- `drivers/misc/samsung/scsc_bt/scsc_bt_priv.h`
- `drivers/misc/samsung/scsc_bt/Kconfig`
- `drivers/misc/samsung/scsc/Kconfig`

What the source establishes:
- `CONFIG_SCSC_BT` depends on `SCSC_CORE`.
- The Bluetooth service is opened through Samsung's SCSC Maxwell service API (`scsc_mx_service_open`, service ID `SCSC_SERVICE_ID_BT`).
- Bluetooth HCI frames are exchanged through a Samsung shared-memory interface (`scsc_bt_shm_init`, `scsc_bt_shm_h4_read`, `scsc_bt_shm_h4_write`) and the BlueZ-facing adapter registers an HCI device. This is not evidence of a UART HCI transport for this device.
- The Bluetooth host configuration is named `bt.hcf` and requested from the `bluetooth` firmware/configuration area.
- The driver allocates shared-memory regions for BHCS and BSMHCP protocol structures.
- The Bluetooth firmware is managed by the Maxwell/SCSC subsystem. This means a correct port needs the matching SCSC core/MIF/firmware lifecycle, not just an HCI packet transport.
- The Bluetooth driver has an ABOX audio integration path. It obtains the BT/ABOX shared-memory region through `scsc_mx_service_get_abox_shared_mem`, maps it, and publishes the Bluetooth audio ABOX interface metadata. The source explicitly notes that the ABOX driver must register first for audio routing.
- The device-tree reserved-memory include defines `btabox_rmem` with compatible `exynos,btabox_rmem`; the live tree previously showed a 4 MiB dynamic pool. This aligns with the SCSC BT/ABOX shared-memory path, but the exact physical allocation and runtime handoff still need to be respected.

Important: this is strong evidence of the Samsung SCSC/Maxwell Bluetooth architecture in the device kernel source. It does not yet prove that every SCSC firmware/configuration file is present in the current installed Android image, nor does it identify the underlying radio silicon part number.

## What remains unconfirmed
- Exact underlying Bluetooth/Wi-Fi combo-chip model and vendor silicon identifier.
- Exact SCSC Maxwell firmware package and the SM-T510-specific `bt.hcf` contents available in the installed firmware set.
- Exact board-level power/reset/clock/coexistence requirements and their initialization owner.
- Whether the target HakiOS build can reuse any existing compatible SCSC firmware interface or requires a new native SCSC core/MIF implementation.
- The exact A2DP audio path and how to connect it to HakiOS's audio framework.

## Next implementation gate
Do not write a controller-specific driver until the exact chip and transport are supported by device-specific evidence. Once identified, implement the controller bring-up and HCI transport first. Pairing/scanning is a separate milestone from A2DP audio playback. Then add A2DP output and test with wireless headphones or speakers on the actual SM-T510.

**Status:** Bluetooth 5.0/A2DP product capability is confirmed; the controller and HakiOS driver are not yet identified or implemented. No working Bluetooth or Bluetooth-audio HakiOS support is claimed.
