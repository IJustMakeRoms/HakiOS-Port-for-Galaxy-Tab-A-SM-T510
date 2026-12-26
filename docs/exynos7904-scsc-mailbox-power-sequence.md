# Exynos 7904 SCSC mailbox and WLBT power-sequence audit

Date: 2026-12-26

## Result

The Samsung Exynos 7885/7904 SCSC source provides a concrete mailbox register map and the direction of interrupt bits. It also shows the WLBT power/reset sequence and the memory-window programming performed before the R4 core is released.

This is still a source-level porting reference. HakiOS has no SCSC MIF implementation from this work, and none of these PMU or mailbox writes have been compiled or tested on the SM-T510. Do not execute the sequence until the GICv2, PMU access, secure-memory setup, final device tree, and firmware contract are verified.

## Register windows

The SM-T510 source DTS declares two mailbox windows on the SCSC node:

| Window | Physical base | Size |
| --- | ---: | ---: |
| R4 mailbox bank | `0x120C0000` | `0x180` |
| M4 mailbox bank | `0x120E0000` | `0x180` |

The Exynos 7885-family platform MIF source maps the second bank separately for M4. Do not treat the two banks as one contiguous region.

## Mailbox register map

Source: `drivers/misc/samsung/scsc/mif_reg_S5E7885.h`.

| Register | Offset | Meaning |
| --- | ---: | --- |
| `MCUCTRL` | `0x000` | MCU control |
| `INTGR0` | `0x008` | Interrupt generation register 0 |
| `INTCR0` | `0x00C` | Interrupt clear register 0 |
| `INTMR0` | `0x010` | Interrupt mask register 0 |
| `INTSR0` | `0x014` | Interrupt status register 0 |
| `INTMSR0` | `0x018` | Interrupt masked-status register 0 |
| `INTGR1` | `0x01C` | Interrupt generation register 1 |
| `INTCR1` | `0x020` | Interrupt clear register 1 |
| `INTMR1` | `0x024` | Interrupt mask register 1 |
| `INTSR1` | `0x028` | Interrupt status register 1 |
| `INTMSR1` | `0x02C` | Interrupt masked-status register 1 |
| `MIF_INIT` | `0x04C` | MIF initialization |
| `IS_VERSION` | `0x050` | Version information |
| `ISSR(n)` | `0x080 + 4*n` | Shared mailbox registers |
| `SEMAPHORE(n)` | `0x180 + 4*n` | Semaphore registers |

The register header describes R0 bits 31:16 as interrupts **from R4/M4 to the application processor**. R1 bits 15:0 are interrupts **from the application processor to R4/M4**.

For Exynos 7885/7904, the Linux MIF implementation uses the R4 bank for R4 traffic and the separate M4 bank for M4 traffic. In particular:

- Host-to-R4 notification writes a bit to R4-bank `INTGR1`.
- Host-to-M4 notification writes a bit to M4-bank `INTGR1`.
- Firmware-to-host pending bits are read from R4-bank `INTMSR0`, shifted right by 16.
- A firmware-to-host interrupt bit is cleared by writing its bit to R4-bank `INTCR0`, shifted left by 16.
- Mask/unmask operations update the corresponding upper-half bit in R4-bank `INTMR0`.

The Linux source explicitly treats a write of 1 to `INTCR0` as clearing an interrupt, and a 1 in the relevant `INTMR0` bit as masking it. HakiOS must preserve these write-one semantics and the upper/lower-half direction split. Do not use read-modify-write for write-one-to-clear registers.

## Outer interrupt versus mailbox interrupt bits

The SCSC node's MBOX interrupt is the outer GIC interrupt used to notify the application processor that mailbox activity needs service. The 16-bit mailbox interrupt fields are a second, internal notification layer between the application processor and the R4/M4 firmware.

They are not interchangeable:

- GIC MBOX/ALIVE/WDOG lines are platform-level interrupt inputs.
- INTGR/INTCR/INTMR/INTMSR bits are internal mailbox channels.

The MIF interrupt-bit manager allocates individual internal channels, masks and clears a channel before installing its handler, then unmasks it after registration. This ordering avoids delivering stale pending events to an unregistered handler.

## Shared-memory address window

Before releasing the R4 core, Samsung's MIF code programs the PMU memory-window registers using the reserved WLBT DRAM range:

| PMU register | Offset | Purpose |
| --- | ---: | --- |
| `WIFI2AP_MEM_CONFIG0` | `0x7300` | Section 0 size |
| `WIFI2AP_MEM_CONFIG1` | `0x7304` | Section 0 base |
| `WIFI2AP_MEM_CONFIG2` | `0x7308` | Section 1 size, used for BT-ABOX window in this code |
| `WIFI2AP_MEM_CONFIG3` | `0x730C` | Section 1 base, used for BT-ABOX window in this code |

For the Wi-Fi section, the Linux code writes:

- Base: `(mem_start & 0xFFFFFC000) >> 12`
- Size: `mem_size >> 12`

With the source DTS reservation of `0xE9000000` and `0x400000`, these encode a 4 KiB-aligned 4 MiB region. The separate BT-ABOX window is populated from its own reservation and must remain separate.

The PMU register offsets are relative to the Exynos PMU system-controller mapping. The source DTS maps that controller at `0x11C80000`, size `0x10000`. This is a source-derived mapping, not permission to write these registers from HakiOS.

## WLBT power and reset operations

The Samsung source splits the controls across PMU registers:

| Register | Offset | Relevant bit | Meaning |
| --- | ---: | ---: | --- |
| `WIFI_CTRL_NS` | `0x0140` | bit 1 | `WIFI_PWRON` |
| `WIFI_CTRL_NS` | `0x0140` | bit 2 | `WIFI_RESET_SET` |
| `WIFI_CTRL_S` | `0x0144` | bit 3 | `WIFI_START` |
| `WIFI_STAT` | `0x0148` | bit 4 | `WIFI_ACCESS_MIF` |

The Linux reset-release helper performs the following logical operations:

1. Enable the Exynos 7885 shared-PMU-register access mechanism.
2. Set `WIFI_PWRON`.
3. Clear `WIFI_RESET_SET` to release the reset hold.
4. Set `WIFI_START`.
5. Disable the shared-PMU-register access mechanism.

Before that helper is called, the MIF reset path programs the Wi-Fi shared-memory base and size registers. The source also has a separate reset/stop path that polls the central-sequencer state and applies a timeout. Do not simplify this to a single PMU bit write.

The source uses secure and non-secure PMU register regions, plus an Exynos-specific shared-register enable/disable operation. HakiOS must not assume it can directly access the secure register at `WIFI_CTRL_S`.

## Important implementation constraints

- The exact final DTB/DTBO and runtime resource layout remain unverified.
- The GICv2 path is still missing in HakiOS, so the outer MBOX/ALIVE/WDOG interrupts cannot yet be safely attached.
- The EL3 TZASC call and PMU secure-register access policy remain unverified.
- The source uses separate R4 and M4 register mappings and distinct mailbox operations.
- Firmware image, firmware build ID, and configuration compatibility remain unverified.
- The exact interrupt handler and firmware boot handshake still need to be traced end-to-end before implementing the mailbox service.

## Status

| Item | Status |
| --- | --- |
| R4 and M4 mailbox base addresses | Found in SM-T510 source DTS |
| Mailbox register offsets | Found in Exynos 7885 MIF header |
| Interrupt direction and bit semantics | Found in Linux MIF implementation |
| Internal mailbox channel allocation order | Found in MIF interrupt-bit manager |
| Wi-Fi memory-window programming | Found in Linux MIF reset path |
| WLBT power/reset/start operations | Found in Linux MIF source |
| Final merged DT/runtime validation | Not done |
| HakiOS GICv2/MIF/PMU implementation | Not implemented |
| Compiled or hardware-tested | No |
