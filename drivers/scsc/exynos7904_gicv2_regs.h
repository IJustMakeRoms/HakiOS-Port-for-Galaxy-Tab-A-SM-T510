/* SPDX-License-Identifier: MIT
 * Pure GICv2 register calculations for the Exynos 7904 HakiOS port.
 *
 * No MMIO, CPU-interface access, interrupt registration or hardware writes.
 */
#ifndef HAKIOS_EXYNOS7904_GICV2_REGS_H
#define HAKIOS_EXYNOS7904_GICV2_REGS_H

#include <stdbool.h>
#include <stdint.h>

#define HAKIOS_GICV2_INTID_SPI_MIN 32u
#define HAKIOS_GICV2_INTID_MAX     1019u

#define HAKIOS_GICV2D_ISENABLER 0x0100u
#define HAKIOS_GICV2D_ICENABLER 0x0180u
#define HAKIOS_GICV2D_ICPENDR   0x0280u
#define HAKIOS_GICV2D_ICACTIVER 0x0380u
#define HAKIOS_GICV2D_IPRIORITYR 0x0400u
#define HAKIOS_GICV2D_ITARGETSR  0x0800u
#define HAKIOS_GICV2D_ICFGR     0x0c00u

#define HAKIOS_GICV2C_CTLR 0x0000u
#define HAKIOS_GICV2C_PMR  0x0004u
#define HAKIOS_GICV2C_BPR  0x0008u
#define HAKIOS_GICV2C_IAR  0x000cu
#define HAKIOS_GICV2C_EOIR 0x0010u

static inline bool
hakios_gicv2_spi_valid(uint32_t intid, uint32_t implemented_last)
{
    return intid >= HAKIOS_GICV2_INTID_SPI_MIN &&
           intid <= HAKIOS_GICV2_INTID_MAX &&
           intid <= implemented_last;
}

static inline bool
hakios_gicv2_spi_bank(uint32_t intid, uint32_t implemented_last,
                      uint32_t register_base, uint32_t *offset,
                      uint32_t *mask)
{
    if (offset == 0 || mask == 0 ||
        !hakios_gicv2_spi_valid(intid, implemented_last))
        return false;

    *offset = register_base + (intid / 32u) * 4u;
    *mask = 1u << (intid % 32u);
    return true;
}

static inline bool
hakios_gicv2_spi_priority(uint32_t intid, uint32_t implemented_last,
                          uint32_t *offset, uint32_t *byte_shift)
{
    if (offset == 0 || byte_shift == 0 ||
        !hakios_gicv2_spi_valid(intid, implemented_last))
        return false;

    *offset = HAKIOS_GICV2D_IPRIORITYR + (intid & ~3u);
    *byte_shift = (intid % 4u) * 8u;
    return true;
}

static inline bool
hakios_gicv2_spi_target(uint32_t intid, uint32_t implemented_last,
                        uint32_t *offset, uint32_t *byte_shift)
{
    if (offset == 0 || byte_shift == 0 ||
        !hakios_gicv2_spi_valid(intid, implemented_last))
        return false;

    *offset = HAKIOS_GICV2D_ITARGETSR + (intid & ~3u);
    *byte_shift = (intid % 4u) * 8u;
    return true;
}

static inline bool
hakios_gicv2_spi_config(uint32_t intid, uint32_t implemented_last,
                        uint32_t *offset, uint32_t *edge_bit)
{
    if (offset == 0 || edge_bit == 0 ||
        !hakios_gicv2_spi_valid(intid, implemented_last))
        return false;

    *offset = HAKIOS_GICV2D_ICFGR + (intid / 16u) * 4u;
    *edge_bit = 1u << ((intid % 16u) * 2u + 1u);
    return true;
}

#endif
