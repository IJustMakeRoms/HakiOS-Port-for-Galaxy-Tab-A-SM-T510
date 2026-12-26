# Exynos 7904 GICv2 shared-interrupt handler port contract

Status: source-level port contract only. This is not a GICv2 driver and does not enable hardware interrupts.

## HakiOS reference behaviour

The inspected HakiOS kernel source is `oosexgang/hakios-xnu-kernel` at commit `af2c28996adea7dabcc63fe323a8170e1e8b9dd3`, file `arch/arm64/kernel/gic_v3_irq.c`.

Its SPI API is:

- `gic_v3_spi_attach(intid, edge, handler, context)`
- `gic_v3_spi_mask(intid)`
- `gic_v3_spi_unmask(intid)`
- `gic_v3_spi_detach(intid)`
- `gic_v3_spi_count(intid)`

The implementation has a fixed 48-slot registry. Attach rejects invalid/non-SPI IDs, duplicate IDs, null handlers and exhausted slots. It publishes the handler/context before enabling the interrupt. The interrupt path finds the slot, increments an in-flight counter, rechecks the slot ID, calls the handler, then decrements the counter. Detach masks and clears pending state, removes the slot with sequentially consistent ordering, and waits for in-flight handlers to finish. The callback runs in interrupt context with interrupts disabled; a level-triggered callback must quiet its device source or mask the interrupt before returning.

## GICv2 port requirements

The SM-T510 uses a GICv2-compatible controller description, so this API must be backed by the GICv2 CPU interface and distributor, not by GICv3 system registers or redistributors.

1. Keep the public attach/mask/unmask/detach/count contract stable where the HakiOS call sites require it.
2. Keep registry publication and detach synchronisation correct across CPUs. A plain lock in the interrupt path is not an acceptable substitute for the existing lock-free handler lookup.
3. Preserve a per-CPU acknowledged interrupt token. Read GICC_IAR once and write the complete acknowledge token to GICC_EOIR. Do not reconstruct the token from the INTID alone.
4. Treat INTIDs 1020–1023 as spurious and do not EOI them. For a real interrupt, dispatch the handler or mask/count an unhandled source, then EOI exactly once.
5. For SPIs, use distributor registers for group, priority, trigger, target CPU, pending, enable and disable. Read-modify-write shared configuration words under a lock so simultaneous attach operations cannot overwrite each other.
6. Wait for distributor write completion with a bounded timeout. A controller that never settles must fail safely rather than hang boot.
7. Validate the implemented interrupt range from GICD_TYPER and validate every register window against the final merged device tree before mapping or writing it.
8. Provide CPU-interface initialisation and shutdown for every CPU. GICv2 private interrupts are banked; there are no GICv3 redistributor frames. SGI signalling and stop requests must use GICD_SGIR with a verified target-list/CPU-topology mapping.
9. Preserve quiesce, sleep/wake and loader-return semantics. Detach/quiesce must leave no device SPI enabled for the next boot environment.

## SCSC Wi-Fi boundary

The tablet kernel source describes SCSC resources named MBOX, ALIVE and WDOG with interrupt specifiers `<0 57 4>`, `<0 21 4>` and `<0 286 4>`. Under a conventional three-cell ARM GIC binding these may resolve to INTIDs 89, 53 and 318 respectively, but this remains conditional on the final merged tree's interrupt-parent and binding. Do not register these numbers until that is confirmed from the actual booted DTB/DTBO.

The SCSC source must also be able to mask/acknowledge its device-side mailbox source. A GIC handler alone cannot make a level-triggered mailbox interrupt safe.

## Acceptance gates

- Implement registry logic with host-side concurrency/lifetime tests.
- Implement the GICv2 backend behind an explicit board/controller selection; never select GICv2 and GICv3 simultaneously.
- Review all MMIO ranges, CPU topology, security/group configuration and interrupt-parent data from the final device tree.
- Build and run static analysis and host tests.
- Start with a read-only probe. Do not enable interrupts or perform PMU/SMC writes until the probe and resource audit pass on the tablet.

## Explicitly not complete

No GICv2 hardware backend, interrupt registration API, interrupt dispatch, SCSC IRQ attachment, firmware startup, or working Wi-Fi is implemented by this document. The existing GICv2 helper files are calculation/protocol helpers only and have not been established as a bootable driver.
