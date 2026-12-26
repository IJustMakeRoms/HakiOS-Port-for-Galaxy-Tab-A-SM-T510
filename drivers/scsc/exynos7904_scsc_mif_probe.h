/* SPDX-License-Identifier: MIT
 * Read-only, mockable SCSC MIF resource/probe core.
 *
 * Platform code supplies validated mappings and read32 callback. This
 * helper never maps memory, writes registers, starts WLBT, or loads firmware.
 */
#ifndef HAKIOS_EXYNOS7904_SCSC_MIF_PROBE_H
#define HAKIOS_EXYNOS7904_SCSC_MIF_PROBE_H

#include <stdbool.h>
#include <stdint.h>

#define HAKIOS_SCSC_MIF_REG_MIF_INIT   0x04Cu
#define HAKIOS_SCSC_MIF_REG_IS_VERSION 0x050u
#define HAKIOS_SCSC_MIF_MIN_WINDOW     0x054u
#define HAKIOS_SCSC_WLBT_MIN_ALIGNMENT 0x1000u

struct hakios_scsc_mif_region {
    uint64_t base;
    uint64_t size;
};

struct hakios_scsc_mif_resources {
    struct hakios_scsc_mif_region r4_mailbox;
    struct hakios_scsc_mif_region m4_mailbox;
    struct hakios_scsc_mif_region wlbt_shared_memory;
    struct hakios_scsc_mif_region pmu;
    uint32_t irq_mbox;
    uint32_t irq_alive;
    uint32_t irq_wdog;
};

typedef bool (*hakios_scsc_mif_read32_fn)(void *context,
                                          uint32_t offset,
                                          uint32_t *value);

struct hakios_scsc_mif_probe_result {
    uint32_t r4_mif_init;
    uint32_t r4_version;
    uint32_t m4_mif_init;
    uint32_t m4_version;
};

static inline bool
hakios_scsc_mif_region_valid(const struct hakios_scsc_mif_region *region,
                             uint64_t minimum_size, uint64_t alignment)
{
    if (region == 0 || region->size < minimum_size ||
        region->base > UINT64_MAX - region->size)
        return false;
    if (alignment != 0u && (region->base % alignment) != 0u)
        return false;
    return true;
}

static inline bool
hakios_scsc_mif_resources_valid(
    const struct hakios_scsc_mif_resources *resources)
{
    if (resources == 0)
        return false;

    if (!hakios_scsc_mif_region_valid(&resources->r4_mailbox,
                                      HAKIOS_SCSC_MIF_MIN_WINDOW, 4u) ||
        !hakios_scsc_mif_region_valid(&resources->m4_mailbox,
                                      HAKIOS_SCSC_MIF_MIN_WINDOW, 4u) ||
        !hakios_scsc_mif_region_valid(&resources->wlbt_shared_memory,
                                      HAKIOS_SCSC_WLBT_MIN_ALIGNMENT,
                                      HAKIOS_SCSC_WLBT_MIN_ALIGNMENT) ||
        !hakios_scsc_mif_region_valid(&resources->pmu, 0x14Cu, 4u))
        return false;

    if (resources->irq_mbox == 0u || resources->irq_alive == 0u ||
        resources->irq_wdog == 0u)
        return false;

    if (resources->irq_mbox == resources->irq_alive ||
        resources->irq_mbox == resources->irq_wdog ||
        resources->irq_alive == resources->irq_wdog)
        return false;

    return true;
}

/*
 * Reads only the documented MIF_INIT and IS_VERSION words from each
 * separately supplied mailbox window. Caller owns mapping and lifetime.
 */
static inline bool
hakios_scsc_mif_read_probe(
    const struct hakios_scsc_mif_resources *resources,
    hakios_scsc_mif_read32_fn read_r4,
    void *r4_context,
    hakios_scsc_mif_read32_fn read_m4,
    void *m4_context,
    struct hakios_scsc_mif_probe_result *result)
{
    struct hakios_scsc_mif_probe_result observed;

    if (!hakios_scsc_mif_resources_valid(resources) ||
        read_r4 == 0 || read_m4 == 0 || result == 0)
        return false;

    if (!read_r4(r4_context, HAKIOS_SCSC_MIF_REG_MIF_INIT,
                 &observed.r4_mif_init) ||
        !read_r4(r4_context, HAKIOS_SCSC_MIF_REG_IS_VERSION,
                 &observed.r4_version) ||
        !read_m4(m4_context, HAKIOS_SCSC_MIF_REG_MIF_INIT,
                 &observed.m4_mif_init) ||
        !read_m4(m4_context, HAKIOS_SCSC_MIF_REG_IS_VERSION,
                 &observed.m4_version))
        return false;

    *result = observed;
    return true;
}

#endif
