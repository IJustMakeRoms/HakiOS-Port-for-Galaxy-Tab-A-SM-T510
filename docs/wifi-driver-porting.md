# SM-T510 Wi-Fi port investigation

## Target

- Device: Samsung Galaxy Tab A 10.1 (2019), Wi-Fi model SM-T510
- Codename: `gta3xlwifi`
- SoC: Exynos 7904 / universal7904
- Goal: native HakiOS Wi-Fi support
- Status: source path identified; no HakiOS driver implemented or tested

## Confirmed device-kernel configuration

Kernel source examined:

- Repository: https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi
- Branch: `deprecated/android-4.4-p`
- Device defconfig: `arch/arm64/configs/exynos7885-gta3xlwifi_defconfig`

The SM-T510 defconfig enables:

- `CONFIG_SCSC_CORE=y`
- `CONFIG_SCSC_PLATFORM=y`
- `CONFIG_SCSC_WLAN=y`
- `CONFIG_CFG80211=y`
- `CONFIG_SCSC_WLAN_ANDROID=y`
- `CONFIG_SCSC_CORE_FW_LOCATION="/system/etc/wifi"`
- `CONFIG_SCSC_WLBT_CONFIG_PLATFORM="lassen_univ"`

This is direct evidence that the tablet's Samsung kernel build uses Samsung SCSC WLAN, rather than a generic Realtek, Broadcom, or Qualcomm Wi-Fi driver.

## Driver architecture found in source

Relevant source directories:

- `drivers/net/wireless/scsc/`
- `drivers/misc/samsung/scsc/`

The WLAN module is built as `scsc_wlan.ko` from the SCSC WLAN sources. Its Kconfig identifies it as the Samsung SCSC Maxwell Wi-Fi driver and requires both SCSC core support and cfg80211.

The SCSC core has a platform MIF implementation. Its platform driver matches the device-tree compatible string:

```dts
compatible = "samsung,scsc_wifibt";
```

The platform MIF source handles mailbox registers, shared memory, interrupts, reset and power control. The WLAN service communicates through this SCSC firmware/MIF architecture. This is not evidence of a standalone SDIO or PCIe WLAN function, and a conventional SDIO/PCIe driver must not be assumed.

## Important device-tree limitation

The kernel tree contains a generic Exynos 7885 device-tree node named `scsc_wifibt` at `0x120c0000`, with mailbox register resources and three interrupts. However, finding this node in a generic SoC DTS file does not prove that the SM-T510 selects that exact node or resource layout at boot.

The SM-T510 board overlay includes its own common and regional DTSI files. The board's active WLBT node, memory mapping, interrupt wiring, power/reset sequencing and reserved-memory relationship still need to be traced through the exact DTB/DTBO composition used by this model. Do not copy the generic node's addresses or interrupts into HakiOS until that is verified.

## Firmware dependency

The device defconfig points SCSC firmware lookup at `/system/etc/wifi` and selects the platform string `lassen_univ`. The exact firmware filenames, versions, licensing/redistribution status and compatibility with HakiOS have not yet been established. A driver without matching firmware and the correct WLBT startup sequence will not provide working Wi-Fi.

## HakiOS port requirements

1. Identify the exact active SM-T510 WLBT device-tree node and all resources it consumes.
2. Confirm the Exynos 7904 SCSC MIF register definitions and shared-memory layout used by this board.
3. Identify the firmware images and startup protocol expected by this kernel build.
4. Define a HakiOS network-device interface and a platform/firmware boundary for SCSC.
5. Port the minimum required SCSC core, MIF and WLAN service layers, or implement a compatible replacement only after the firmware protocol is understood.
6. Build and test on the SM-T510 before marking Wi-Fi supported.

## Current result

- SCSC WLAN is confirmed in the SM-T510 kernel configuration.
- Samsung's SCSC Maxwell WLAN driver and platform MIF source are present in the device kernel tree.
- The firmware directory and platform configuration string are known.
- The exact board-active WLBT resources and firmware payload are not yet confirmed.
- No HakiOS Wi-Fi driver, bootable image, or working Wi-Fi result is claimed.

## Source references

- Device kernel: https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi
- WLAN Kconfig: https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/deprecated/android-4.4-p/drivers/net/wireless/scsc/Kconfig
- WLAN Makefile: https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/deprecated/android-4.4-p/drivers/net/wireless/scsc/Makefile
- SCSC platform MIF driver: https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/deprecated/android-4.4-p/drivers/misc/samsung/scsc/platform_mif_module.c
- SCSC platform MIF implementation: https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/deprecated/android-4.4-p/drivers/misc/samsung/scsc/platform_mif.c
- Generic Exynos 7885 WLBT DTS reference (not assumed to be the active SM-T510 node): https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/deprecated/android-4.4-p/arch/arm64/boot/dts/exynos/dtbo/exynos7885.dts
