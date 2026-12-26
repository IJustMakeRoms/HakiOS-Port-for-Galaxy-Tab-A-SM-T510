# Exynos 7904 SCSC MIF: HakiOS platform gap analysis

Date: 2026-12-26

## Purpose

This document compares Samsung's SM-T510 SCSC platform MIF implementation with the hardware-facing facilities exposed by the current HakiOS driver layer. It defines the missing platform contract before any hardware-touching code is written.

This is source analysis only. It is not a driver, does not touch hardware, and has not been compiled or tested on the tablet.

## Source versions examined

- HakiOS: `oosexgang/hakios-xnu-kernel`, branch `common`.
- SM-T510 Android kernel: `gta3xlwifi-dev/android_kernel_gta3xlwifi`, branch `deprecated/android-4.4-p`.
- Samsung reference implementation: `drivers/misc/samsung/scsc/platform_mif.c`, with its public declarations in `platform_mif.h`.

## What Samsung's MIF layer actually provides

The Samsung `platform_mif_create()` path is more than an MMIO mapper. Its responsibilities include:

1. Obtaining the shared-memory base and size from reserved-memory registration, or from explicit device-tree properties when that facility is disabled.
2. Passing the shared-memory range to the Exynos secure monitor for WLBT/TZASC access configuration.
3. Mapping the R4 mailbox and, on the Exynos 7872/7885 family path, a second M4 mailbox bank.
4. Resolving three named interrupt resources: `MBOX`, `ALIVE`, and `WDOG`.
5. Resolving the PMU syscon through `samsung,syscon-phandle`.
6. Implementing mailbox interrupt status/mask/clear operations, handler registration, reset requests, suspend/resume preservation, and shared-memory address/reference translation.
7. Coordinating with the higher SCSC core for WLBT lifecycle and firmware operation.

The source also contains optional USB PLL ownership code behind `CONFIG_SCSC_CLK20MHZ`. It must not be assumed to apply to this tablet without matching device-tree properties and configuration evidence.

## HakiOS facilities found

The current HakiOS driver guidance and headers expose:

- `hakios_board()` / `hakios_board_has()` for board-described hardware.
- `ml_io_map()`, `ml_io_unmap()`, and `kvtophys()` for mapping and address translation.
- `rd()` / `wr()` from `drivers/board/mmio.h` for 32-bit MMIO access, including an optional write barrier mode.
- `hakios_cache_clean()`, `hakios_cache_flush()`, `hakios_cache_invalidate()`, and `hakios_barrier()` for cache visibility and ordering.
- `hakios_say()` for driver logging.
- Existing thread/sleep facilities documented by HakiOS.

These are useful building blocks, but they do not amount to a complete SCSC MIF port.

## Gaps that must be resolved

| Samsung MIF responsibility | HakiOS finding | Required work |
| --- | --- | --- |
| Device-tree resource discovery | HakiOS board data is generated from its own board/SoC description; the inspected board structure has no SCSC WLBT resource group. | Add explicit SCSC resource fields to the board schema and generated table, sourced from the SM-T510's final merged DT. |
| Two mailbox MMIO windows | Generic MMIO mapping/access exists. | Describe both windows and sizes in board data; validate mappings and bounds before use. |
| IRQ request and teardown | HakiOS has a GICv3 SPI API: `gic_v3_spi_attach()`, `gic_v3_spi_mask()`, `gic_v3_spi_unmask()`, and `gic_v3_spi_detach()`. | Reuse this existing API after confirming the tablet's GIC binding, SPI number translation, trigger type, and controller compatibility. |
| Shared-memory reservation | `kvtophys()` and cache maintenance exist, but no SCSC-specific reserved-memory allocator/ownership contract was found in the inspected headers. | Establish a fixed, firmware-compatible reserved region and a safe mapping/ownership contract. Do not allocate arbitrary RAM for WLBT. |
| Secure-world/TZASC handoff | No Exynos SMC/TZASC interface was found in the inspected HakiOS board layer. | Determine whether the boot firmware has already configured access, or whether HakiOS needs a reviewed Exynos secure-monitor call. No secure call should be guessed. |
| PMU syscon | Generic MMIO exists, but the inspected HakiOS layer has no Samsung syscon/regmap abstraction or Exynos WLBT PMU definitions. | Trace exact PMU registers, ownership, masks, and sequencing from the matching Samsung source and boot firmware before implementing. |
| MIF interrupt semantics | Samsung code implements mailbox interrupt mask/status/clear and reset signalling. | Port the register semantics only after confirming the tablet's effective DT, interrupt polarity/trigger, and register-bank layout. |
| Suspend/resume | HakiOS has a driver lifecycle, but no SCSC MIF suspend state implementation exists. | Initially keep WLAN disabled across suspend or refuse suspend while active; implement full retention only after protocol review. |

## Device-specific resource facts, still requiring runtime confirmation

The kernel source audit identified the base-node resources for `samsung,scsc_wifibt`:

- R4 mailbox: `0x120c0000`, size `0x180`.
- M4 mailbox: `0x120e0000`, size `0x180`.
- Named interrupts: `MBOX`, `ALIVE`, `WDOG`.
- PMU reference: `samsung,syscon-phandle`.

These are source-DTS findings, not verified live mappings. The final merged DTB/DTBO and runtime node status must be checked before they become HakiOS board data. HakiOS's GICv3 API attaches SPI INTIDs, not Linux-style DT specifier cells; resolve the interrupt-controller binding and translation before attaching any handler.

## Proposed implementation boundary

The first code unit should be a passive Exynos SCSC platform description and probe/survey path:

- Board data: two mailbox physical ranges, three interrupt specifiers, shared-memory region, PMU controller identity, and an explicit feature flag.
- Probe: verify board identity and resource completeness; map resources read-only; log observed addresses and sizes; perform no PMU writes, no interrupt unmasking, no firmware start, and no secure-monitor calls.
- Follow-up MIF core: only after the probe data is validated, add bounded mailbox access, interrupt lifecycle, shared-memory ownership/cache rules, and reset coordination.
- SCSC firmware/core and WLAN station/data adapters remain separate layers, as described in `hakios-wlan-integration-audit.md`.

The probe must be opt-in by boot argument and must refuse unknown boards, missing resources, invalid sizes, or inconsistent memory ranges.

## Explicit non-goals

- No direct reuse of Qualcomm WCN6750/SMEM/SMP2P/IPCC/GLINK/QMI code.
- No blind port of Linux's `regmap`, `devm_ioremap`, `request_irq`, or `exynos_smc` calls into HakiOS.
- No guessed PMU register writes, WLBT power sequence, TZASC setup, or firmware boot.
- No copying proprietary `mx140.bin` firmware into this repository.
- No claim of working Wi-Fi.

## Status

| Item | Status |
| --- | --- |
| Samsung MIF responsibilities mapped | Source verified |
| HakiOS MMIO/cache/logging facilities mapped | Header verified |
| Generic HakiOS IRQ API | GICv3 SPI attach/mask/unmask/detach found in `arch/arm64/kernel/gic_v3_irq.c`; tablet compatibility not verified |
| SCSC reserved-memory contract in HakiOS | Not implemented |
| Exynos secure-monitor/TZASC integration | Not implemented |
| Samsung PMU/syscon integration | Not implemented |
| Passive HakiOS SCSC probe | Not implemented |
| Compiled, booted, or hardware-tested | No |

## References

- HakiOS driver rules: `Documentation/writing-a-driver.md`
- HakiOS board data: `drivers/board/board.h`
- HakiOS MMIO: `drivers/board/mmio.h`
- HakiOS cache/barriers: `drivers/board/cache.h`
- HakiOS kernel mapping: `drivers/board/kernel.h`
- HakiOS network link: `include/board/net.h`
- HakiOS station API: `include/board/sta.h`
- Samsung MIF implementation: `drivers/misc/samsung/scsc/platform_mif.c`
- Samsung MIF declarations: `drivers/misc/samsung/scsc/platform_mif.h`
