/* SPDX-License-Identifier: MIT
 * Pure parser for the first two GICv2 DT reg tuples.
 *
 * Input cells must already be converted from DT big-endian encoding to
 * host-order uint32_t values by the caller. This helper performs no DT
 * lookup, address mapping, or MMIO.
 */
#ifndef HAKIOS_EXYNOS7904_GICV2_DT_REGS_H
#define HAKIOS_EXYNOS7904_GICV2_DT_REGS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

struct hakios_gicv2_dt_region {
    uint64_t base;
    uint64_t size;
};

struct hakios_gicv2_dt_regions {
    struct hakios_gicv2_dt_region distributor;
    struct hakios_gicv2_dt_region cpu_interface;
};

static inline bool
hakios_gicv2_dt_cells_value(const uint32_t *cells, unsigned count,
                            uint64_t *value)
{
    uint64_t result = 0;
    unsigned i;

    if (cells == 0 || value == 0 || count == 0u || count > 2u)
        return false;

    for (i = 0; i < count; ++i)
        result = (result << 32) | (uint64_t)cells[i];

    *value = result;
    return true;
}

/*
 * GICv2 binding order: GICD first, GICC second. Additional tuples (for
 * optional virtualization interfaces) are accepted but not interpreted.
 * Address/size cell counts are taken from the DT parent, never guessed.
 */
static inline bool
hakios_gicv2_dt_parse_reg(const uint32_t *cells, size_t cell_count,
                          unsigned address_cells, unsigned size_cells,
                          struct hakios_gicv2_dt_regions *out)
{
    size_t tuple_cells;
    size_t tuple_count;
    size_t i;
    struct hakios_gicv2_dt_regions parsed;

    if (cells == 0 || out == 0 ||
        address_cells == 0u || address_cells > 2u ||
        size_cells == 0u || size_cells > 2u)
        return false;

    tuple_cells = (size_t)address_cells + (size_t)size_cells;
    if (tuple_cells == 0u || cell_count < tuple_cells * 2u ||
        cell_count % tuple_cells != 0u)
        return false;

    tuple_count = cell_count / tuple_cells;
    for (i = 0; i < 2u; ++i) {
        uint64_t base;
        uint64_t size;
        size_t offset = i * tuple_cells;

        if (!hakios_gicv2_dt_cells_value(cells + offset,
                                         address_cells, &base) ||
            !hakios_gicv2_dt_cells_value(
                cells + offset + address_cells, size_cells, &size) ||
            size == 0u || base > UINT64_MAX - size)
            return false;

        if (i == 0u) {
            parsed.distributor.base = base;
            parsed.distributor.size = size;
        } else {
            parsed.cpu_interface.base = base;
            parsed.cpu_interface.size = size;
        }
    }

    (void)tuple_count;
    *out = parsed;
    return true;
}

#endif
