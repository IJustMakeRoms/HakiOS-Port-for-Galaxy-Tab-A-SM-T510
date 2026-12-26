/*
 * Exynos 7904 SCSC MIF mailbox protocol helpers.
 *
 * Ported from the SM-T510 Samsung 4.4 SCSC platform_mif.c behavior.
 * These helpers only calculate register values. They perform no MMIO,
 * power sequencing, interrupt attachment, or firmware startup.
 *
 * Copyright (c) 2026 HakiOS port contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#ifndef HAKIOS_EXYNOS7904_MIF_PROTOCOL_H
#define HAKIOS_EXYNOS7904_MIF_PROTOCOL_H

#include <stdbool.h>
#include <stdint.h>

#define HAKIOS_SCSC_MIF_CHANNELS       16u
#define HAKIOS_SCSC_MIF_CHANNEL_MASK   0x0000FFFFu
#define HAKIOS_SCSC_MIF_FW_SHIFT       16u
#define HAKIOS_SCSC_MIF_FW_MASK        0xFFFF0000u

/*
 * Linux platform_mif_irq_get(): INTMSR0's upper half is the set of
 * firmware-to-AP interrupts that are pending and unmasked.
 */
static inline uint16_t
hakios_scsc_fw_pending(uint32_t intmsr0)
{
    return (uint16_t)((intmsr0 & HAKIOS_SCSC_MIF_FW_MASK) >>
                      HAKIOS_SCSC_MIF_FW_SHIFT);
}

/* Linux platform_mif_irq_bit_clear(): write-one-to-clear in INTCR0[31:16]. */
static inline bool
hakios_scsc_fw_clear_value(unsigned bit, uint32_t *value)
{
    if (value == 0 || bit >= HAKIOS_SCSC_MIF_CHANNELS)
        return false;

    *value = (uint32_t)1u << (bit + HAKIOS_SCSC_MIF_FW_SHIFT);
    return true;
}

/* INTMR0 upper half: one masks a firmware-to-AP channel, zero unmasks it. */
static inline bool
hakios_scsc_fw_mask_update(uint32_t current, unsigned bit, bool masked,
                           uint32_t *value)
{
    uint32_t channel;

    if (value == 0 || bit >= HAKIOS_SCSC_MIF_CHANNELS)
        return false;

    channel = (uint32_t)1u << (bit + HAKIOS_SCSC_MIF_FW_SHIFT);
    *value = masked ? (current | channel) : (current & ~channel);
    return true;
}

/*
 * Linux platform_mif_irq_bit_set(): AP-to-firmware doorbells are written
 * to INTGR1[15:0]. The Exynos 7885-family implementation uses INTGR1 on
 * the selected R4 or M4 mailbox window.
 */
static inline bool
hakios_scsc_ap_doorbell_value(unsigned bit, uint32_t *value)
{
    if (value == 0 || bit >= HAKIOS_SCSC_MIF_CHANNELS)
        return false;

    *value = (uint32_t)1u << bit;
    return true;
}

/* INTMR1 lower half: zero unmasks an AP-to-firmware channel. */
static inline bool
hakios_scsc_ap_unmask_update(uint32_t current, unsigned bit,
                             uint32_t *value)
{
    if (value == 0 || bit >= HAKIOS_SCSC_MIF_CHANNELS)
        return false;

    *value = current & ~((uint32_t)1u << bit);
    return true;
}

#endif /* HAKIOS_EXYNOS7904_MIF_PROTOCOL_H */
