# SM-T510 memory map and boot handoff research

## Result so far

The available SM-T510 kernel source gives one concrete reserved-memory range, but it does **not** establish the tablet's complete DRAM map or UEFI boot handoff.

## Verified reserved region in the tablet kernel DTS

The SM-T510-specific common device-tree source includes:

`arch/arm64/boot/dts/exynos/exynos7884-rmem_7884.dtsi`

That include defines:

- Label: `abox_rmem`
- Physical base: `0xE9400000`
- Size: `0x400000` (4 MiB)
- Compatible: `exynos,abox_rmem`

Source:
https://github.com/ibanezbass/gta3xlwifi-infinity-kernel/blob/ef6551e1bf0e53417f1a2b148c319cc555903eaa/arch/arm64/boot/dts/exynos/exynos7884-rmem_7884.dtsi

The tablet common DTS includes that file:
https://github.com/ibanezbass/gta3xlwifi-infinity-kernel/blob/ef6551e1bf0e53417f1a2b148c319cc555903eaa/arch/arm64/boot/dts/exynos/exynos7904-gta3xlwifi_common.dtsi

This is only the ABOX reserved-memory region. It is not the total RAM size, RAM base, firmware reservation, framebuffer allocation, or a complete memory map.

## Device-tree overlay identification

The kernel tree builds the tablet DTBO variants:
- `exynos7904-gta3xlwifi_eur_open_03.dtbo`
- `exynos7904-gta3xlwifi_eur_open_04.dtbo`

The corresponding source overlay identifies the board as `samsung,GTA3XLWIFI EUR OPEN 02` and the SoC as `samsung,EXYNOS7904`. The overlay includes the common tablet DTSI and board GPIO settings.

Source:
https://github.com/ibanezbass/gta3xlwifi-infinity-kernel/blob/ef6551e1bf0e53417f1a2b148c319cc555903eaa/arch/arm64/boot/dts/exynos/dtbo/exynos7904-gta3xlwifi_eur_open_03.dts

## Important source-quality warning

The TWRP device tree's old `BoardConfig.mk` labels the platform `exynos7885` and `universal7885`. That conflicts with the current Lineage device tree's `universal7904` / `exynos7904` identifiers. It is a recovery build configuration, not a trustworthy source for the tablet's silicon identity or physical memory map.

Current device-tree source:
https://github.com/gta3xlwifi-dev/device_samsung_gta3xlwifi/blob/lineage-19.1/BoardConfig.mk

Older recovery configuration:
https://github.com/gta3xlwifi-dev/android_device_samsung_gta3xlwifi_twrp/blob/twrp-11/BoardConfig.mk

## Still unknown

Do not fill these values from the Galaxy M20 or another Exynos device:

1. Full DRAM physical base and size as handed off by Samsung S-Boot.
2. Other reserved regions and their lifetimes.
3. Kernel, initrd, DTB/DTBO, and framebuffer placement at handoff.
4. Whether the display is already initialized and how its framebuffer is described.
5. Exact SM-T510 boot protocol and CPU execution state at the point a custom UEFI stage would start.

The Android device tree is a Linux handoff description. It does not by itself prove what S-Boot passes to a different firmware.

## Next evidence needed

Use read-only information from the running tablet and its existing boot images to identify the live device tree's `/memory`, `/reserved-memory`, and `/chosen` nodes, then compare those with the bootloader's actual handoff. Do not write to boot, recovery, or firmware partitions for this research.

## Status

- Confirmed: one ABOX reserved region at `0xE9400000`, size 4 MiB, in the referenced tablet kernel DTS.
- Not confirmed: total DRAM base/size or complete reserved-memory map.
- Not confirmed: Samsung S-Boot memory handoff for an independent UEFI stage.
- No SM-T510 UEFI firmware or flashable HakiOS image has been created.

## Live device-tree evidence collected from the running SM-T510

On 2026-12-26, the running Android system exposed:

- `/proc/device-tree` -> `/sys/firmware/devicetree/base`
- `/sys/firmware/fdt` exists and is 151,837 bytes.
- The live tree contains `memory@80000000`, `memory@C0000000`, and `reserved-memory`.

The user read the `reg` properties directly from the live tree. The byte sequences are 12 bytes each and decode as two 32-bit address cells followed by one 32-bit size cell (the root tree's `#address-cells` and `#size-cells` should still be read directly to document the encoding conclusively).

### Live memory ranges

| Node | Base | Size | End (exclusive) |
|---|---:|---:|---:|
| `memory@80000000` | `0x80000000` | `0x3DD00000` (989 MiB) | `0xBDD00000` |
| `memory@C0000000` | `0xC0000000` | `0x40000000` (1,024 MiB) | `0x100000000` |

Total described RAM: 2,013 MiB. There is a 35 MiB gap between the two ranges (`0xBDD00000` to `0xC0000000`). This is the live Linux device-tree memory description, not independent confirmation of every DRAM chip-select or the original S-Boot handoff.

### Live fixed reserved-memory ranges

| Node | Base | Size | End (exclusive) |
|---|---:|---:|---:|
| `abox_rmem@0xE9400000` | `0xE9400000` | `0x00400000` (4 MiB) | `0xE9800000` |
| `cp_ram_logging` | `0xFDC00000` | `0x02000000` (32 MiB) | `0xFFC00000` |
| `framebuffer@0xEC000000` | `0xEC000000` | `0x01400000` (20 MiB) | `0xED400000` |
| `gnss_if` | `0xFFC00000` | `0x00040000` (256 KiB) | `0xFFC40000` |
| `modem_if` | `0xF5400000` | `0x08800000` (136 MiB) | `0xFDC00000` |
| `sec_debug_magic` | `0x80000000` | `0x00001000` (4 KiB) | `0x80001000` |
| `seclog_mem` | `0xC0000000` | `0x00080000` (512 KiB) | `0xC0080000` |
| `tima_region@0xB8000000` | `0xB8000000` | `0x00200000` (2 MiB) | `0xB8200000` |
| `wifibt_if` | `0xE9000000` | `0x00400000` (4 MiB) | `0xE9400000` |

The live properties for `cp_ram_logging` and `modem_if` both report `status = "disabled"`. Their `reg` values are still present in the tree, but the nodes are marked disabled and must not be treated as active reservations without further evidence.

### Live dynamic reserved-memory pool requests

The user also read the properties of the dynamic reserved-memory nodes. Device-tree integer properties are big-endian. The decoded values are:

| Node | Requested size | Alignment | Additional properties |
|---|---:|---:|---|
| `btabox_rmem` | `0x00400000` (4 MiB) | Not reported | `size` only |
| `crypto` | `0x02000000` (32 MiB) | `0x00400000` (4 MiB) | `ion,reusable` |
| `video_frame` | `0x07800000` (120 MiB) | `0x00400000` (4 MiB) | `ion,reusable`, `ion,secure` |
| `video_scaler` | `0x03800000` (56 MiB) | `0x00400000` (4 MiB) | `ion,reusable`, `ion,secure` |
| `video_stream` | `0x04800000` (72 MiB) | `0x00400000` (4 MiB) | `ion,reusable`, `ion,secure`; `alloc-ranges` |

The `video_stream` `alloc-ranges` property decodes as base `0x80000000`, size `0x80000000` (a 2 GiB permitted allocation window ending at `0x100000000`). This is an allocation constraint, not a statement that the whole range is free.

The empty `ion,reusable` and `ion,secure` properties are boolean flags. They are not the standard `reusable` or `no-map` reserved-memory properties. The requested sizes and flags do not reveal the final physical base selected for each dynamic pool. Do not add these pool sizes to the fixed map as though they were extra DRAM, and do not assume they are safe for HakiOS to occupy. In particular, secure video pools must be treated as unavailable unless their ownership and lifetime are established.

### Next read-only checks

Read the raw values of the root and reserved-memory `#address-cells` and `#size-cells` properties to confirm the cell encoding. Then inspect each dynamic node's `compatible`, and inspect `/proc/device-tree/chosen` for boot arguments and initrd bounds if present. Do not write to any partition.


### Live reserved-memory compatible identifiers

On 2026-12-26, the running device tree reported these `compatible` strings:

| Node | Compatible string | Interpretation / caution |
|---|---|---|
| `abox_rmem@0xE9400000` | `exynos,abox_rmem` | Samsung Exynos audio reserved-memory region |
| `btabox_rmem` | `exynos,btabox_rmem` | Bluetooth-audio-related reserved-memory node |
| `cp_ram_logging` | `exynos,cp_ram_logging` | CP logging node; its status is disabled |
| `crypto` | `exynos8890-ion,crypto` | Legacy/vendor ION pool identifier; does not identify the tablet SoC as Exynos 8890 |
| `framebuffer@0xEC000000` | `exynos,dpu_fb_handover` | Display-controller framebuffer handover reservation; useful lead for preserving an already initialized display |
| `gnss_if` | `exynos,gnss_if` | GNSS interface reservation |
| `modem_if` | `exynos,modem_if` | Modem interface node; its status is disabled |
| `sec_debug_magic` | `exynos,sec_debug_magic` | Secure/debug-related marker region |
| `seclog_mem` | `exynos,seclog` | Secure log memory |
| `tima_region@0xB8000000` | `removed-dma-pool` | Device-tree DMA pool; do not assume it is free |
| `video_frame` | `exynos8890-ion,vframe` | Vendor ION video-frame pool |
| `video_scaler` | `exynos8890-ion,vscaler` | Vendor ION video-scaler pool |
| `video_stream` | `exynos8890-ion,vstream` | Vendor ION video-stream pool |
| `wifibt_if` | `exynos,wifibt_if` | Wi-Fi/Bluetooth interface reservation |

The `exynos8890-ion,*` strings are compatibility identifiers used by vendor software. They are not evidence that the SM-T510 contains an Exynos 8890; the tablet's board and SoC identity remain Exynos 7904. Likewise, `exynos,dpu_fb_handover` is evidence of a framebuffer handover reservation in the Linux device tree, not proof that an independent UEFI stage can safely reuse it without matching format, stride, dimensions, and display-controller state.

The user supplied the compatible-string output, but the output for root and `reserved-memory` `#address-cells` and `#size-cells` was not included in that message. Those cell-count values remain to be confirmed directly.


## Confirmed device-tree cell counts

The user read all four cell-count properties directly from the running tablet on 2026-12-26:

| Property | Value |
|---|---:|
| Root `#address-cells` | 2 |
| Root `#size-cells` | 1 |
| `reserved-memory/#address-cells` | 2 |
| `reserved-memory/#size-cells` | 1 |

This confirms that the live tree encodes addresses as two 32-bit big-endian cells (64-bit address) and sizes as one 32-bit big-endian cell. The earlier caveat that these counts still needed confirmation is superseded.

## Live `/chosen` boot handoff properties

The running tablet's `/proc/device-tree/chosen` contains `bootargs`, `linux,initrd-start`, and `linux,initrd-end`.

- `linux,initrd-start`: bytes `89 00 00 00`, interpreted as `0x89000000`.
- `linux,initrd-end`: bytes `89 04 5d a4`, interpreted as `0x89045DA4`.
- Difference: `0x45DA4` bytes (286,116 bytes, approximately 279.4 KiB). The end address is treated as exclusive.

Selected boot arguments reported by the user:

- `androidboot.hardware=exynos7904`
- `androidboot.em.model=SM-T510`
- `androidboot.bootloader=T510XXU5CWA1`
- `s3cfb.bootloaderfb=0xec000000`
- `root=/dev/mmcblk0p25`
- `skip_initramfs`
- `androidboot.selinux=enforcing`
- `androidboot.verifiedbootstate=orange`

The framebuffer address in the boot arguments matches the fixed live reserved-memory node at `0xEC000000`, compatible with `exynos,dpu_fb_handover`. This is strong evidence that the Linux boot path receives a bootloader framebuffer handover address. It does not establish the pixel format, stride, active display-controller state, or whether a different firmware can safely reuse the buffer. The user's bootargs also contained a device serial number; it is intentionally omitted here.

## Live board identity and compatibility strings

The live tree reports:

- `model`: `Samsung GTA3XLWIFI EUR OPEN 03 board based on EXYNOS7904`
- `compatible`: `samsung,armv8`, `samsung,exynos7885`

This apparent difference is recorded without treating it as a SoC identity conflict: the model string and boot arguments identify the device as Exynos 7904, while the compatible list includes the Exynos 7885 family identifier. Compatible strings can describe a supported platform family / fallback match. The Exynos 7904 identity is also independently present in the boot arguments.

## Live graphics, GPU, CPU, input, storage, and kernel report

The user supplied the following read-only runtime information on 2026-12-26:

### Display / framebuffer

- Framebuffer sysfs device: `/sys/devices/platform/14860000.decon_f/graphics/fb0`
- `virtual_size`: `1200,1920`
- `bits_per_pixel`: `32`
- `modes`: `U:1200x1920p-0`
- `/sys/class/graphics/fb0/name` returned no readable value.
- Platform driver directory includes `exynos-decon`, `exynos-dpp`, and `exynos-dsim`.

The framebuffer is therefore exposed by the DECON display-controller platform device. The 32-bpp setting does not by itself identify channel ordering, pixel format, stride, or physical framebuffer length.

### GPU

- Mali misc device: `/sys/devices/platform/11500000.mali/misc/mali0`
- Platform driver directory includes `mali`.
- The sysfs devfreq devices include display, camera, audio, filesystem, MIF, and INT domains.

This confirms a live Mali platform device and driver registration. The exact Mali GPU model and userspace/kernel driver ABI still need separate confirmation; do not infer those from the sysfs path alone.

### CPU

- Eight online processor entries were shown in `/proc/cpuinfo`.
- Processors 0–5 report `ARMv8 Processor rev 4 (v8l)`.
- Processors 6–7 report `ARMv8 Processor rev 2 (v8l)`.
- All report `CPU architecture: 8` and ARMv8 feature flags including NEON, AES, SHA1/SHA2, and CRC32.

This is consistent with a heterogeneous eight-core ARMv8 CPU configuration. The exact core microarchitecture names should be confirmed from a trusted SoC specification or kernel topology data before assigning Cortex model names.

### Touchscreen and input

- Touchscreen input name: `sec_touchscreen`
- Input sysfs path: `/devices/platform/13870000.i2c/i2c-9/9-0049/input/input1`
- I²C controller: `13870000.i2c`
- I²C bus: 9
- I²C address: `0x49`
- Input handler: `event1`

Other registered input devices include accelerometer, significant-motion detector, tilt, step counter, step detector, grip sensor, codec headset events, and GPIO keys. The touchscreen driver source and exact controller variant still require confirmation.

### Storage

- Main eMMC block device: `mmcblk0`
- Reported size: 30,535,680 blocks (512-byte sectors), approximately 14.56 GiB.
- Partitions `mmcblk0p1` through `mmcblk0p33` are present.
- eMMC boot areas `mmcblk0boot0`, `mmcblk0boot1`, and `mmcblk0rpmb` are also present.
- The running boot arguments identify `/dev/mmcblk0p25` as the root device.

Partition names, filesystem types, and safe update/boot partition roles have not been established by this report. Do not write to any partition as part of this research.

### Kernel

Runtime `uname -a` reports:

`Linux localhost 4.4.177 #3 SMP PREEMPT Wed Sep 7 19:27:18 PDT 2022 armv8l`

This is the currently running kernel, not necessarily the exact kernel version/source revision intended for the HakiOS platform work.

## Updated research status

- Confirmed: live device-tree cell counts (2 address cells, 1 size cell).
- Confirmed: live initrd start/end properties and their decoded values.
- Confirmed: bootargs framebuffer address matches the `exynos,dpu_fb_handover` reserved node.
- Confirmed: DECON framebuffer sysfs path and 1200x1920, 32-bpp mode.
- Confirmed: Mali platform device at `0x11500000`.
- Confirmed: touchscreen I²C location, eMMC block device, and running Linux 4.4.177 kernel.
- Still unknown: actual framebuffer pixel channel format, stride, and complete controller state.
- Still unknown: exact Mali model/driver ABI, exact touchscreen controller variant, and safe UEFI entry/boot protocol.
- No SM-T510 UEFI firmware or flashable HakiOS image has been created.


## Kernel-source display and GPU configuration cross-check

The public `gta3xlwifi-dev/android_kernel_gta3xlwifi` source tree was inspected at commit `18ac31143afefd3225e46410179091c01ce29d0f`. Its `arch/arm64/configs/exynos7885-gta3xlwifi_defconfig` is labelled Linux/arm64 4.4.177, matching the running kernel version reported by the user.

The defconfig contains these relevant settings:

- `CONFIG_MALI_TMIX=y`
- `CONFIG_MALI_TMIX_R26P0=y`
- `CONFIG_MALI_MIDGARD=y`
- `CONFIG_MALI_PLATFORM_THIRDPARTY=y`
- `CONFIG_MALI_PLATFORM_THIRDPARTY_NAME="exynos"`
- `CONFIG_EXYNOS_DECON_FB=y`
- `CONFIG_EXYNOS_DPP=y`
- `CONFIG_EXYNOS_MIPI_DSIM=y`
- `CONFIG_EXYNOS_DECON_7885=y`
- `CONFIG_EXYNOS_SUPPORT_FB_HANDOVER=y`
- `CONFIG_DPU_20=y`

The source tree's `drivers/video/fbdev/exynos/Makefile` maps `CONFIG_EXYNOS_DECON_7885` to the `dpu_7885/` driver directory. That directory's Kconfig describes a Samsung Exynos 7885 display system containing DPP, DECON, and MIPI support, and its Makefile builds the DECON core, DSI, helper, window-update, and bandwidth/throttling components.

This matches the live runtime evidence: the framebuffer sysfs path is under `14860000.decon_f`, the live platform driver list contains `exynos-decon`, `exynos-dpp`, and `exynos-dsim`, and the bootargs contain `s3cfb.bootloaderfb=0xec000000`, matching the `exynos,dpu_fb_handover` reserved region.

### Important panel-config caveat

The same defconfig selects `CONFIG_EXYNOS_DECON_LCD_HX8279D_GTA3XLLTE=y`. The name references GTA3XLLTE, not GTA3XLWIFI / SM-T510. Do not assume this is the SM-T510 panel driver solely because the defconfig filename contains `gta3xlwifi`. The exact panel binding must be checked against the SM-T510 device-tree overlay and live panel identification before using this setting in any port.

### GPU conclusion

The defconfig selects the vendor Mali Midgard/TMIX R26P0 kernel driver family. Combined with the live `/sys/devices/platform/11500000.mali/misc/mali0` node, this establishes that the tablet kernel source is configured for a Mali Midgard/TMIX R26P0 driver stack. It does not independently identify the precise GPU product name or prove that HakiOS has a compatible GPU driver. HakiOS would need its own supported GPU implementation or a documented compatible path; Linux kernel config symbols cannot simply be copied into HakiOS.

### Source references

- Kernel defconfig: https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/18ac31143afefd3225e46410179091c01ce29d0f/arch/arm64/configs/exynos7885-gta3xlwifi_defconfig
- DECON directory Makefile: https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/18ac31143afefd3225e46410179091c01ce29d0f/drivers/video/fbdev/exynos/Makefile
- DPU 7885 Kconfig: https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/18ac31143afefd3225e46410179091c01ce29d0f/drivers/video/fbdev/exynos/dpu_7885/Kconfig
- DPU 7885 Makefile: https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/18ac31143afefd3225e46410179091c01ce29d0f/drivers/video/fbdev/exynos/dpu_7885/Makefile

This is source-level corroboration, not proof that the running device uses every setting in this exact defconfig. No firmware or boot partition has been modified.
