# Exynos 7904 SCSC shared-memory and PMU audit

Date: 2026-12-26

## Result

The Samsung kernel source identifies a dedicated 4 MiB WLBT shared-memory reservation for the Exynos 7885/7904 platform, and the SCSC MIF driver grants the WLBT firmware access to that DRAM range through an Exynos secure-monitor TZASC call. The MIF also depends on a PMU syscon mapping.

These are required platform services, not optional Wi-Fi tuning. HakiOS must reproduce the board's memory ownership and secure-access contract before loading or starting SCSC firmware. This audit is source analysis only; no secure-monitor call or hardware register write has been implemented.

## Reserved-memory region

Source: `arch/arm64/boot/dts/exynos/dtbo/exynos7885-rmem.dtsi`.

The source declares:

```dts
wifibt_if {
    compatible = "exynos,wifibt_if";
    reg = <0x0 0xE9000000 0x400000>;
};
```

This describes physical base `0xE9000000`, size `0x400000` (4 MiB).

In `drivers/misc/samsung/scsc/platform_mif.c`, the SCSC driver registers a `RESERVEDMEM_OF_DECLARE` callback for compatible `exynos,wifibt_if`. The callback copies the reserved-memory base and size into `sharedmem_base` and `sharedmem_size`; `platform_mif_create()` then uses those values as the WLBT shared-memory range when `CONFIG_OF_RESERVED_MEM` is enabled.

The same source separately declares `exynos,btabox_rmem` for Bluetooth/ABOX shared memory. That is a distinct reservation and must not be merged into the Wi-Fi shared-memory range.

The source DTS value is a strong board-specific candidate, but the final boot DTB/DTBO and runtime memory map still need confirmation before HakiOS reserves or maps it.

## Secure DRAM access requirement

For Exynos 7885-family targets, `platform_mif_create()` calls:

```c
exynos_smc(EXYNOS_SMC_WLBT_TZASC_CMD,
           WLBT_TZASC,
           platform->mem_start,
           platform->mem_size);
```

The SCSC register header defines:

- `EXYNOS_SMC_WLBT_TZASC_CMD = 0x82000710`
- `WLBT_TZASC = 0`

The source comment says this configures TZASC so WLBT can access DRAM. It also states that the base address must be 4 KiB aligned and that the operation needs appropriate EL3 monitor support. The Linux driver logs an error if the call fails and warns that DRAM may not be accessible in secure mode.

**Do not issue this SMC from HakiOS yet.** The exact EL3 firmware contract, argument ABI, return semantics, security state, and whether the boot firmware already configured the region must be established first. An incorrect secure-monitor call can affect platform security or stability.

## PMU syscon dependency

The Exynos DTS defines:

```dts
pmu_system_controller: system-controller@11c80000 {
    compatible = "samsung,exynos7885-pmu", "syscon";
    reg = <0x0 0x11c80000 0x10000>;
};
```

The SCSC node references it through `samsung,syscon-phandle = <&pmu_system_controller>`. The Linux MIF driver resolves this phandle to a regmap and uses it for WLBT power/reset state handling.

The Exynos 7885 MIF register header identifies relevant PMU offsets:

- `WIFI_CTRL_NS`: offset `0x0140`
- `WIFI_CTRL_S`: offset `0x0144`
- `WIFI_STAT`: offset `0x0148`

The Linux source uses PMU bit updates for Wi-Fi active/reset-request handling. HakiOS must not copy these writes until the secure/non-secure access policy, write-one-to-clear behavior, power sequencing, and firmware ownership are understood.

## MIF resource layout

The source SCSC node supplies two mailbox register resources:

| Resource | Physical base | Size |
| --- | ---: | ---: |
| R4 mailbox | `0x120C0000` | `0x180` |
| M4 mailbox | `0x120E0000` | `0x180` |

The MIF source maps both resources on Exynos 7885-family builds. These are register windows, not the 4 MiB shared DRAM region.

## HakiOS porting requirements

1. Parse and validate the final SM-T510 memory map and ensure `0xE9000000..0xE93FFFFF` is reserved from all HakiOS allocators.
2. Confirm whether the live firmware has already configured WLBT TZASC access and whether HakiOS must request it.
3. Implement an Exynos-specific secure-monitor interface only after its ABI and EL3 behavior are verified.
4. Add a safe PMU syscon abstraction with explicit register ownership and documented read/modify/write semantics.
5. Map R4 and M4 mailbox windows separately and port their register semantics.
6. Keep the Bluetooth/ABOX reservation separate from the WLAN shared-memory region.
7. Only after those pieces are verified, continue to firmware loading and SCSC boot sequencing.

## Status

| Item | Status |
| --- | --- |
| WLBT shared-memory reservation in source DTS | Found: `0xE9000000`, 4 MiB |
| Linux reserved-memory callback | Found in SCSC MIF source |
| TZASC secure-monitor command and arguments | Found in source; EL3 behavior not verified |
| PMU syscon base and size | Found: `0x11C80000`, 64 KiB |
| PMU WLAN control/status offsets | Found in source header |
| R4/M4 mailbox windows | Found in source DTS |
| Final merged DT and live reserved-memory confirmation | Not done |
| HakiOS reservation, SMC, PMU, or MIF code | Not implemented |
| Compiled or hardware-tested | No |
