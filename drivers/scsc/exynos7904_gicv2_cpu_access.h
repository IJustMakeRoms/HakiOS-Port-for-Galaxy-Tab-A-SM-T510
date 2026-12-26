/* SPDX-License-Identifier: MIT
 * Mockable GICv2 CPU-interface transaction layer.
 *
 * This file does not map MMIO or provide a hardware read/write backend.
 * A platform integration must validate the final GICC resource first.
 */
#ifndef HAKIOS_EXYNOS7904_GICV2_CPU_ACCESS_H
#define HAKIOS_EXYNOS7904_GICV2_CPU_ACCESS_H

#include <stdbool.h>
#include <stdint.h>

#include "exynos7904_gicv2_cpu.h"
#include "exynos7904_gicv2_regs.h"

struct hakios_gicv2_cpu_io {
    void *context;
    uint32_t region_size;
    uint32_t (*read32)(void *context, uint32_t offset);
    void (*write32)(void *context, uint32_t offset, uint32_t value);
};

struct hakios_gicv2_ack {
    uint32_t token;
    bool outstanding;
};

static inline bool
hakios_gicv2_cpu_region_valid(const struct hakios_gicv2_cpu_io *io)
{
    return io != 0 && io->read32 != 0 && io->write32 != 0 &&
           io->region_size >= HAKIOS_GICV2C_EOIR + sizeof(uint32_t);
}

/*
 * Read GICC_IAR exactly once. A valid acknowledgement remains outstanding
 * until the matching token is written to GICC_EOIR.
 */
static inline bool
hakios_gicv2_cpu_acknowledge(const struct hakios_gicv2_cpu_io *io,
                             struct hakios_gicv2_ack *ack,
                             uint32_t *intid)
{
    uint32_t token;
    uint32_t id;

    if (!hakios_gicv2_cpu_region_valid(io) || ack == 0 || intid == 0 ||
        ack->outstanding)
        return false;

    token = io->read32(io->context, HAKIOS_GICV2C_IAR);
    id = hakios_gicv2_iar_intid(token);
    *intid = id;

    if (hakios_gicv2_iar_is_spurious(token)) {
        ack->token = 0;
        ack->outstanding = false;
        return true;
    }

    ack->token = hakios_gicv2_eoir_token(token);
    ack->outstanding = true;
    return true;
}

/* Complete only the matching outstanding acknowledge transaction. */
static inline bool
hakios_gicv2_cpu_complete(const struct hakios_gicv2_cpu_io *io,
                          struct hakios_gicv2_ack *ack)
{
    if (!hakios_gicv2_cpu_region_valid(io) || ack == 0 ||
        !ack->outstanding)
        return false;

    io->write32(io->context, HAKIOS_GICV2C_EOIR, ack->token);
    ack->token = 0;
    ack->outstanding = false;
    return true;
}

#endif
