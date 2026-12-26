/*
 * ARM GICv2 register definitions for the Exynos 7904 SM-T510 port.
 *
 * This file defines architectural offsets only. Distributor and CPU-interface
 * physical bases and sizes must come from the validated board device tree.
 * It deliberately contains no MMIO accessors and performs no register writes.
 *
 * GICv2 CPU interfaces are memory-mapped; do not use the GICv3 ICC_*_EL1
 * system-register interface or GICD_IROUTER affinity routing here.
 *
 * Copyright (c) 2026 HakiOS port contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#ifndef HAKIOS_EXYNOS7904_GICV2_REGS_H
#define HAKIOS_EXYNOS7904_GICV2_REGS_H

/* Distributor interface (GICD), relative to the distributor base. */
#define HAKIOS_GICD_CTLR             0x0000u
#define HAKIOS_GICD_TYPER            0x0004u
#define HAKIOS_GICD_IIDR             0x0008u
#define HAKIOS_GICD_IGROUPR(n)       (0x0080u + 4u * (unsigned)(n))
#define HAKIOS_GICD_ISENABLER(n)     (0x0100u + 4u * (unsigned)(n))
#define HAKIOS_GICD_ICENABLER(n)     (0x0180u + 4u * (unsigned)(n))
#define HAKIOS_GICD_ISPENDR(n)       (0x0200u + 4u * (unsigned)(n))
#define HAKIOS_GICD_ICPENDR(n)       (0x0280u + 4u * (unsigned)(n))
#define HAKIOS_GICD_ISACTIVER(n)     (0x0300u + 4u * (unsigned)(n))
#define HAKIOS_GICD_ICACTIVER(n)     (0x0380u + 4u * (unsigned)(n))
#define HAKIOS_GICD_IPRIORITYR(n)    (0x0400u + (unsigned)(n))
#define HAKIOS_GICD_ITARGETSR(n)     (0x0800u + (unsigned)(n))
#define HAKIOS_GICD_ICFGR(n)         (0x0C00u + 4u * (unsigned)(n))
#define HAKIOS_GICD_SGIR             0x0F00u
#define HAKIOS_GICD_CPENDSGIR(n)     (0x0F10u + 4u * (unsigned)(n))
#define HAKIOS_GICD_SPENDSGIR(n)     (0x0F20u + 4u * (unsigned)(n))

/* Distributor control and typer fields. */
#define HAKIOS_GICD_CTLR_ENABLE_GRP0 (1u << 0)
#define HAKIOS_GICD_CTLR_ENABLE_GRP1 (1u << 1)
#define HAKIOS_GICD_TYPER_ITLINES_MASK 0x1Fu
#define HAKIOS_GICD_TYPER_CPU_NUMBER_SHIFT 5u
#define HAKIOS_GICD_TYPER_CPU_NUMBER_MASK  (0x7u << HAKIOS_GICD_TYPER_CPU_NUMBER_SHIFT)

/* CPU interface (GICC), relative to the CPU-interface base. */
#define HAKIOS_GICC_CTLR             0x0000u
#define HAKIOS_GICC_PMR              0x0004u
#define HAKIOS_GICC_BPR              0x0008u
#define HAKIOS_GICC_IAR              0x000Cu
#define HAKIOS_GICC_EOIR             0x0010u
#define HAKIOS_GICC_RPR              0x0014u
#define HAKIOS_GICC_HPPIR            0x0018u
#define HAKIOS_GICC_ABPR             0x001Cu
#define HAKIOS_GICC_AIAR             0x0020u
#define HAKIOS_GICC_AEOIR            0x0024u
#define HAKIOS_GICC_AHPPIR           0x0028u

#define HAKIOS_GICC_CTLR_ENABLE_GRP0 (1u << 0)
#define HAKIOS_GICC_CTLR_ENABLE_GRP1 (1u << 1)
#define HAKIOS_GICC_IAR_INTID_MASK   0x3FFu
#define HAKIOS_GIC_INTID_SGI_MIN     0u
#define HAKIOS_GIC_INTID_PPI_MIN     16u
#define HAKIOS_GIC_INTID_SPI_MIN     32u
#define HAKIOS_GIC_INTID_SPURIOUS_MIN 1020u
#define HAKIOS_GIC_INTID_SPURIOUS_MAX 1023u

/*
 * GICv2 uses GICD_ITARGETSR for SPI CPU routing. Each target byte is a
 * one-hot CPU-interface bit. GICv3 GICD_IROUTER is not present.
 *
 * The secure/non-secure view, interrupt groups, acknowledge mode, priority
 * mask, and EOIR behavior must be established from the boot firmware's
 * hand-off and the kernel's exception-entry path before enabling interrupts.
 */

#endif /* HAKIOS_EXYNOS7904_GICV2_REGS_H */
