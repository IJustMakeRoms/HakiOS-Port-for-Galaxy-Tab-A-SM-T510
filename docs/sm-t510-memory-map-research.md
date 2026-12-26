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
