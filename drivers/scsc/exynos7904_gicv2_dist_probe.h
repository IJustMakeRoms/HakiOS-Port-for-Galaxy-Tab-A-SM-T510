/* SPDX-License-Identifier: MIT
 * Read-only, mockable GICv2 distributor identification.
 *
 * This probe reads GICD_TYPER only. It has no write callback and cannot
 * change interrupt state. A real platform must validate DT resources first.
 */
#ifndef HAKIOS_EXYNOS7904_GICV2_DIST_PROBE_H
#define HAKIOS_EXYNOS7904_GICV2_DIST_PROBE_H

#include <stdbool.h>
#include <stdint.h>

#define HAKIOS_GICV2D_TYPER             0x004u
#define HAKIOS_GICV2D_TYPER_ITLINES_MASK 0x1fu
#define HAKIOS_GICV2D_TYPER_CPUNUM_SHIFT 5u
#define HAKIOS_GICV2D_TYPER_CPUNUM_MASK  0x7u

struct hakios_gicv2_dist_read_io {
    void *context;
    uint32_t region_size;
    uint32_t (*read32)(void *context, uint32_t offset);
};

struct hakios_gicv2_dist_info {
    uint32_t raw_typer;
    uint32_t max_intid;
    uint32_t spi_count;
    uint32_t cpu_interface_count;
};

static inline bool
hakios_gicv2_dist_region_valid(const struct hakios_gicv2_dist_read_io *io)
{
    return io != 0 && io->read32 != 0 &&
           io->region_size >= HAKIOS_GICV2D_TYPER + sizeof(uint32_t);
}

/*
 * GICD_TYPER.ITLinesNumber describes 32*(N+1) interrupt IDs, including
 * SGI/PPI IDs 0..31. Therefore N==0 means no SPIs, not SPI 31.
 */
static inline bool
hakios_gicv2_dist_read_info(const struct hakios_gicv2_dist_read_io *io,
                            struct hakios_gicv2_dist_info *info)
{
    uint32_t typer;
    uint32_t line_field;
    uint32_t total_ids;
    uint32_t cpu_field;

    if (!hakios_gicv2_dist_region_valid(io) || info == 0)
        return false;

    typer = io->read32(io->context, HAKIOS_GICV2D_TYPER);
    line_field = typer & HAKIOS_GICV2D_TYPER_ITLINES_MASK;
    total_ids = 32u * (line_field + 1u);
    cpu_field = (typer >> HAKIOS_GICV2D_TYPER_CPUNUM_SHIFT) &
                HAKIOS_GICV2D_TYPER_CPUNUM_MASK;

    info->raw_typer = typer;
    info->max_intid = total_ids - 1u;
    info->spi_count = total_ids > 32u ? total_ids - 32u : 0u;
    info->cpu_interface_count = cpu_field + 1u;
    return true;
}

#endif
