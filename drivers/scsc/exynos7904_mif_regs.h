/*
 * HakiOS SCSC / Exynos 7904 MIF register definitions.
 *
 * These are register offsets and board-resource values transcribed from the
 * SM-T510 Samsung kernel's Exynos 7885/7904 SCSC platform path. They are not
 * a complete driver. In particular, do not touch WLBT power/reset registers
 * until the final merged device tree, GICv2 path, secure-monitor ABI and
 * firmware compatibility have been verified on this board.
 *
 * Copyright (c) 2026 HakiOS port contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#ifndef HAKIOS_EXYNOS7904_MIF_REGS_H
#define HAKIOS_EXYNOS7904_MIF_REGS_H

/* Device-tree resources expected for the SM-T510 EUR OPEN board. */
#define HAKIOS_SCSC_R4_MBOX_PHYS          0x120C0000u
#define HAKIOS_SCSC_M4_MBOX_PHYS          0x120E0000u
#define HAKIOS_SCSC_MBOX_SIZE             0x00000180u

/* WLAN-only reserved shared memory. Bluetooth/ABOX memory is separate. */
#define HAKIOS_SCSC_WLAN_SHMEM_PHYS       0xE9000000u
#define HAKIOS_SCSC_WLAN_SHMEM_SIZE       0x00400000u

/* Mailbox register offsets, relative to either mailbox window. */
#define HAKIOS_MIF_MCUCTRL                0x000u
#define HAKIOS_MIF_INTGR0                 0x008u
#define HAKIOS_MIF_INTCR0                 0x00Cu
#define HAKIOS_MIF_INTMR0                 0x010u
#define HAKIOS_MIF_INTSR0                 0x014u
#define HAKIOS_MIF_INTMSR0                0x018u
#define HAKIOS_MIF_INTGR1                 0x01Cu
#define HAKIOS_MIF_INTCR1                 0x020u
#define HAKIOS_MIF_INTMR1                 0x024u
#define HAKIOS_MIF_INTSR1                 0x028u
#define HAKIOS_MIF_INTMSR1                0x02Cu
#define HAKIOS_MIF_INIT                   0x04Cu
#define HAKIOS_MIF_VERSION                0x050u
#define HAKIOS_MIF_ISSR(n)                (0x080u + (4u * (unsigned)(n)))
#define HAKIOS_MIF_SEMAPHORE(n)           (0x180u + (4u * (unsigned)(n)))

/*
 * INTMSR0/INTCR0 upper half: firmware-to-AP interrupt bits.
 * INTGR1 lower half: AP-to-firmware interrupt bits.
 */
#define HAKIOS_MIF_FW_TO_AP_SHIFT         16u
#define HAKIOS_MIF_CHANNEL_COUNT          16u
#define HAKIOS_MIF_CHANNEL_MASK           0x0000FFFFu
#define HAKIOS_MIF_FW_PENDING_MASK        0xFFFF0000u

/* Exynos PMU syscon resource and WLAN control registers. */
#define HAKIOS_EXYNOS7904_PMU_PHYS        0x11C80000u
#define HAKIOS_EXYNOS7904_PMU_SIZE        0x00010000u
#define HAKIOS_PMU_WIFI_CTRL_NS           0x0140u
#define HAKIOS_PMU_WIFI_CTRL_S            0x0144u
#define HAKIOS_PMU_WIFI_STAT              0x0148u

/* Bit positions reported by the Samsung Exynos 7885/7904 MIF source. */
#define HAKIOS_PMU_WIFI_PWRON             (1u << 1)
#define HAKIOS_PMU_WIFI_RESET_SET         (1u << 2)
#define HAKIOS_PMU_WIFI_START             (1u << 3)
#define HAKIOS_PMU_WIFI_ACCESS_MIF        (1u << 4)

/*
 * Linux device-tree interrupt specifiers (not GIC INTIDs):
 * MBOX <0 57 4>, ALIVE <0 21 4>, WDOG <0 286 4>.
 * The source tree declares a GICv2-compatible interrupt controller. These
 * tuples must be translated using the final merged DT and GIC binding before
 * any interrupt is attached. The following are conditional SPI candidates
 * only, not verified runtime INTIDs.
 */
#define HAKIOS_SCSC_MBOX_SPI_CANDIDATE    89u
#define HAKIOS_SCSC_ALIVE_SPI_CANDIDATE   53u
#define HAKIOS_SCSC_WDOG_SPI_CANDIDATE    318u

#endif /* HAKIOS_EXYNOS7904_MIF_REGS_H */
