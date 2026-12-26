#ifndef EXYNOS7904_GICV2_SPI_REGISTRY_H
#define EXYNOS7904_GICV2_SPI_REGISTRY_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * Pure registry decision helpers. The caller owns storage, locking and atomics.
 * Do not use these helpers as a substitute for acquire/release or seq_cst
 * publication and in-flight lifetime synchronisation.
 */
#define EXYNOS7904_GICV2_SPI_REGISTRY_CAPACITY 48u
#define EXYNOS7904_GICV2_SPI_INTID_MIN 32u
#define EXYNOS7904_GICV2_SPI_INTID_MAX 1019u

struct exynos7904_gicv2_spi_slot_view {
    uint32_t intid; /* zero means free */
    uint32_t busy;
};

static inline bool
exynos7904_gicv2_spi_intid_valid(uint32_t intid, uint32_t implemented_most)
{
    return intid >= EXYNOS7904_GICV2_SPI_INTID_MIN &&
        intid <= EXYNOS7904_GICV2_SPI_INTID_MAX &&
        intid <= implemented_most;
}

/* Returns the first free, idle slot, or -1. Caller must hold registry lock. */
static inline int
exynos7904_gicv2_spi_find_free(const struct exynos7904_gicv2_spi_slot_view *slots,
    size_t count)
{
    if (slots == NULL) {
        return -1;
    }
    for (size_t i = 0; i < count; ++i) {
        if (slots[i].intid == 0 && slots[i].busy == 0) {
            return (int)i;
        }
    }
    return -1;
}

/* Returns slot index, -1 when absent. Caller must use atomic/acquire loads. */
static inline int
exynos7904_gicv2_spi_find(const struct exynos7904_gicv2_spi_slot_view *slots,
    size_t count, uint32_t intid)
{
    if (slots == NULL || intid == 0) {
        return -1;
    }
    for (size_t i = 0; i < count; ++i) {
        if (slots[i].intid == intid) {
            return (int)i;
        }
    }
    return -1;
}

/* Attach validation result; caller separately checks duplicate and free slot. */
static inline bool
exynos7904_gicv2_spi_attach_args_valid(uint32_t intid, uint32_t implemented_most,
    bool handler_present)
{
    return handler_present &&
        exynos7904_gicv2_spi_intid_valid(intid, implemented_most);
}

#endif
