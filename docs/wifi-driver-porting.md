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


## Follow-up: WLBT platform resource trace

The device-tree build rules establish an important relationship:

- The kernel builds `exynos/dtbo/exynos7885.dtb` as the base DTB.
- It separately builds `exynos/dtbo/exynos7904-gta3xlwifi_eur_open_03.dtbo` and the EUR OPEN 04 overlay.
- The EUR OPEN 03 board overlay includes `exynos7904-gta3xlwifi_common.dtsi` and `exynos7904-gta3xlwifi_eur_open_gpio_03.dtsi`.
- The common and GPIO includes do not declare or replace a `scsc_wifibt` node. The base Exynos 7885 DTS therefore supplies the WLBT node unless another later overlay changes it.

The base node at `scsc_wifibt@120c0000` declares:

- R4 mailbox register window: `0x120c0000`, size `0x180`.
- M4 mailbox register window: `0x120e0000`, size `0x180`.
- Three named interrupts: `MBOX`, `ALIVE`, and `WDOG`, with GIC specifiers `<0 57 4>`, `<0 21 4>`, and `<0 286 4>`.
- PMU syscon reference: `<&pmu_system_controller>`.
- Compatible string: `samsung,scsc_wifibt`.

The node's `status` property is commented out in the base DTS, so its effective enabled state must be established from the final merged DTB/DTBO, not inferred from the source fragment alone.

## What the MIF driver actually requires

The device kernel's `platform_mif_create()` implementation confirms that SCSC platform bring-up is substantially more than mapping one mailbox:

- It obtains the shared-memory base and size from reserved-memory setup when `CONFIG_OF_RESERVED_MEM` is enabled; otherwise it requires `sharedmem-base` and `sharedmem-size` properties.
- It maps the first mailbox memory resource and, for the Exynos 7885 platform build path, maps a second M4 mailbox resource.
- It obtains three IRQ resources and requires the names `MBOX`, `ALIVE`, and `WDOG`.
- It resolves the PMU syscon through `samsung,syscon-phandle`.
- It uses Exynos secure-monitor/TZASC setup for WLBT shared DRAM access and PMU control paths for power, reset, start and reset sequencing.

The device defconfig selects the SCSC 7885-family platform configuration and sets `CONFIG_SCSC_WLBT_CONFIG_PLATFORM="lassen_univ"`. It also enables the SCSC core, platform MIF, WLAN and Android WLAN integration. This identifies the software platform profile; it does not, by itself, identify the physical radio silicon or prove that the HakiOS port can reuse the firmware.

## Porting consequence

The next engineering unit is the **Exynos 7904 WLBT platform/MIF layer**, not the user-facing Wi-Fi network interface. HakiOS must first provide safe shared-memory allocation/mapping, mailbox MMIO, named interrupt handling, PMU/syscon access, reset/start sequencing and the required secure-world handoff. Only then can the SCSC firmware and WLAN service be brought up.

Do not copy the generic base node into a new HakiOS device tree as a blind recipe. The source build relationship is now established, but the final merged DTB/DTBO and runtime resource values still need validation against the actual SM-T510 boot configuration. No register writes or firmware startup have been attempted.

Additional source references:

- Base DTB and board DTBO build rules: https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/deprecated/android-4.4-p/arch/arm64/boot/dts/Makefile
- Base WLBT node: https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/deprecated/android-4.4-p/arch/arm64/boot/dts/exynos/dtbo/exynos7885.dts
- SM-T510 EUR OPEN 03 overlay: https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/deprecated/android-4.4-p/arch/arm64/boot/dts/exynos/dtbo/exynos7904-gta3xlwifi_eur_open_03.dts
- SCSC MIF resource and power implementation: https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/deprecated/android-4.4-p/drivers/misc/samsung/scsc/platform_mif.c


## Follow-up: firmware loader contract

The SCSC firmware loader source (`drivers/misc/samsung/scsc/mx140_file.c`) identifies the expected firmware naming and lookup behavior:

- Default firmware variant: `mx140`.
- Main WLBT image filename: `mx140.bin` under the configured firmware base directory, normally `/system/etc/wifi` for this device build.
- The loader can try hardware-revision suffix variants as well as the plain `mx140.bin`; the exact selected variant depends on the radio hardware revision and the loader's detection path.
- Configuration files are looked up under the selected variant's `conf` directory. The build's platform profile is `lassen_univ`, so the loader can fall back to a platform-specific subdirectory under that profile.
- The loader reads files from the mounted filesystem using file operations; it is not simply a hard-coded firmware blob compiled into the WLAN driver.

This establishes the firmware loader's expected filename and directory scheme, but **does not establish that a compatible `mx140.bin` or the matching configuration files are present, legally redistributable, or suitable for this tablet's exact WLBT revision**. No proprietary firmware has been copied into this HakiOS repository.

HakiOS therefore needs a firmware-loading interface that can read the correct external firmware files after the filesystem is available, while preserving the SCSC image validation and startup contract. A file with the right name alone is not enough: the firmware header, hardware revision, build ID, configuration set and memory requirements must match.

Source: https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/deprecated/android-4.4-p/drivers/misc/samsung/scsc/mx140_file.c
