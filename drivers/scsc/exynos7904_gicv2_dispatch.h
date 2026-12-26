#ifndef EXYNOS7904_GICV2_DISPATCH_H
#define EXYNOS7904_GICV2_DISPATCH_H

#include <stdint.h>

/*
 * Pure interrupt-ID classification shared by the future GICv2 dispatcher
 * and host tests. This does not acknowledge, mask, dispatch, or EOI hardware.
 */
#define EXYNOS7904_GICV2_SGI_SIGNAL 0u
#define EXYNOS7904_GICV2_SGI_STOP 1u
#define EXYNOS7904_GICV2_VTIMER_PPI 27u
#define EXYNOS7904_GICV2_SPI_MIN 32u
#define EXYNOS7904_GICV2_SPURIOUS_MIN 1020u
#define EXYNOS7904_GICV2_SPURIOUS_MAX 1023u

enum exynos7904_gicv2_irq_kind {
    EXYNOS7904_GICV2_IRQ_SPURIOUS = 0,
    EXYNOS7904_GICV2_IRQ_SIGNAL,
    EXYNOS7904_GICV2_IRQ_STOP,
    EXYNOS7904_GICV2_IRQ_VTIMER,
    EXYNOS7904_GICV2_IRQ_SPI,
    EXYNOS7904_GICV2_IRQ_UNHANDLED
};

static inline enum exynos7904_gicv2_irq_kind
exynos7904_gicv2_classify_irq(uint32_t intid)
{
    if (intid >= EXYNOS7904_GICV2_SPURIOUS_MIN &&
        intid <= EXYNOS7904_GICV2_SPURIOUS_MAX)
        return EXYNOS7904_GICV2_IRQ_SPURIOUS;
    if (intid == EXYNOS7904_GICV2_SGI_SIGNAL)
        return EXYNOS7904_GICV2_IRQ_SIGNAL;
    if (intid == EXYNOS7904_GICV2_SGI_STOP)
        return EXYNOS7904_GICV2_IRQ_STOP;
    if (intid == EXYNOS7904_GICV2_VTIMER_PPI)
        return EXYNOS7904_GICV2_IRQ_VTIMER;
    if (intid >= EXYNOS7904_GICV2_SPI_MIN &&
        intid < EXYNOS7904_GICV2_SPURIOUS_MIN)
        return EXYNOS7904_GICV2_IRQ_SPI;
    return EXYNOS7904_GICV2_IRQ_UNHANDLED;
}

#endif
