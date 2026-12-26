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

## What remains unconfirmed
- Exact Bluetooth controller model and vendor.
- Whether Bluetooth uses UART, SDIO, or another host transport.
- Controller power/reset GPIOs, regulators, clocks, wake lines, and coexistence wiring.
- Required controller firmware and board-specific configuration.
- Which HakiOS Bluetooth HCI transport implementation can be used or must be written.

## Next implementation gate
Do not write a controller-specific driver until the exact chip and transport are supported by device-specific evidence. Once identified, implement the controller bring-up and HCI transport first. Pairing/scanning is a separate milestone from A2DP audio playback. Then add A2DP output and test with wireless headphones or speakers on the actual SM-T510.

**Status:** Bluetooth 5.0/A2DP product capability is confirmed; the controller and HakiOS driver are not yet identified or implemented. No working Bluetooth or Bluetooth-audio HakiOS support is claimed.
