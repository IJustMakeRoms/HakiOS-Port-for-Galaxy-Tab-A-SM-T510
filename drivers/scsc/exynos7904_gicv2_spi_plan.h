/* SPDX-License-Identifier: MIT
 * Pure GICv2 SPI configuration plan. No MMIO or hardware writes.
 */
#ifndef HAKIOS_EXYNOS7904_GICV2_SPI_PLAN_H
#define HAKIOS_EXYNOS7904_GICV2_SPI_PLAN_H

#include <stdbool.h>
#include <stdint.h>

#include "exynos7904_gicv2_regs.h"

struct hakios_gicv2_spi_plan {
    uint32_t disable_offset;
    uint32_t disable_mask;
    uint32_t priority_offset;
    uint32_t priority_mask;
    uint32_t priority_value;
    uint32_t target_offset;
    uint32_t target_mask;
    uint32_t target_value;
    uint32_t config_offset;
    uint32_t config_mask;
    uint32_t config_value;
    uint32_t enable_offset;
    uint32_t enable_mask;
};

/*
 * Build the ordered register values for an SPI setup operation.
 * The caller must serialize access and perform disable -> configure ->
 * enable using a validated Distributor mapping. This helper only calculates.
 */
static inline bool
hakios_gicv2_spi_make_plan(uint32_t intid, uint32_t implemented_last,
                            uint8_t cpu_target_mask, uint8_t priority,
                            bool edge_triggered,
                            struct hakios_gicv2_spi_plan *plan)
{
    uint32_t shift;
    uint32_t edge_bit;

    if (plan == 0 || cpu_target_mask == 0 ||
        !hakios_gicv2_spi_bank(intid, implemented_last,
                               HAKIOS_GICV2D_ICENABLER,
                               &plan->disable_offset, &plan->disable_mask) ||
        !hakios_gicv2_spi_priority(intid, implemented_last,
                                   &plan->priority_offset, &shift) ||
        !hakios_gicv2_spi_target(intid, implemented_last,
                                 &plan->target_offset, &shift) ||
        !hakios_gicv2_spi_config(intid, implemented_last,
                                 &plan->config_offset, &edge_bit) ||
        !hakios_gicv2_spi_bank(intid, implemented_last,
                               HAKIOS_GICV2D_ISENABLER,
                               &plan->enable_offset, &plan->enable_mask))
        return false;

    /* Recalculate each byte lane for the selected interrupt. */
    (void)hakios_gicv2_spi_priority(intid, implemented_last,
                                    &plan->priority_offset, &shift);
    plan->priority_mask = 0xffu << shift;
    plan->priority_value = (uint32_t)priority << shift;

    (void)hakios_gicv2_spi_target(intid, implemented_last,
                                  &plan->target_offset, &shift);
    plan->target_mask = 0xffu << shift;
    plan->target_value = (uint32_t)cpu_target_mask << shift;

    plan->config_mask = edge_bit;
    plan->config_value = edge_triggered ? edge_bit : 0u;
    return true;
}

#endif
