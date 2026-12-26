/* SPDX-License-Identifier: MIT
 * Pure GICv2 CPU-interface and SGI calculations. No hardware access.
 */
#ifndef HAKIOS_EXYNOS7904_GICV2_CPU_H
#define HAKIOS_EXYNOS7904_GICV2_CPU_H

#include <stdbool.h>
#include <stdint.h>

#define HAKIOS_GICV2_IAR_INTID_MASK 0x3ffu
#define HAKIOS_GICV2_IAR_CPUID_SHIFT 10u
#define HAKIOS_GICV2_IAR_CPUID_MASK 0x7u
#define HAKIOS_GICV2_SPURIOUS_ID 1023u
#define HAKIOS_GICV2_SGI_COUNT 16u
#define HAKIOS_GICV2_SGIR_TARGET_MASK 0xffu
#define HAKIOS_GICV2_SGIR_TARGET_SHIFT 16u
#define HAKIOS_GICV2_SGIR_FILTER_SHIFT 24u
#define HAKIOS_GICV2_SGIR_SGI_SHIFT 0u

static inline uint32_t
hakios_gicv2_iar_intid(uint32_t iar)
{
    return iar & HAKIOS_GICV2_IAR_INTID_MASK;
}

static inline uint32_t
hakios_gicv2_iar_source_cpu(uint32_t iar)
{
    return (iar >> HAKIOS_GICV2_IAR_CPUID_SHIFT) &
           HAKIOS_GICV2_IAR_CPUID_MASK;
}

static inline bool
hakios_gicv2_iar_is_spurious(uint32_t iar)
{
    return hakios_gicv2_iar_intid(iar) >= 1020u;
}

/* Preserve the complete acknowledge token when writing GICC_EOIR. */
static inline uint32_t
hakios_gicv2_eoir_token(uint32_t iar)
{
    return iar & 0x1fffu;
}

static inline bool
hakios_gicv2_sgir_value(uint32_t sgi, uint32_t target_list,
                        uint32_t target_filter, uint32_t *value)
{
    if (value == 0 || sgi >= HAKIOS_GICV2_SGI_COUNT ||
        target_list > HAKIOS_GICV2_SGIR_TARGET_MASK ||
        target_filter > 2u)
        return false;

    /* Filter 0 uses target_list; filters 1 and 2 are broadcast modes. */
    if (target_filter != 0u && target_list != 0u)
        return false;

    *value = (sgi << HAKIOS_GICV2_SGIR_SGI_SHIFT) |
             ((target_list & HAKIOS_GICV2_SGIR_TARGET_MASK) << HAKIOS_GICV2_SGIR_TARGET_SHIFT) |
             (target_filter << HAKIOS_GICV2_SGIR_FILTER_SHIFT);
    return true;
}

#endif
