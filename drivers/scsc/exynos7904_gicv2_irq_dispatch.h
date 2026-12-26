#ifndef EXYNOS7904_GICV2_IRQ_DISPATCH_H
#define EXYNOS7904_GICV2_IRQ_DISPATCH_H

#include <stdbool.h>
#include <stdint.h>

#define EXYNOS7904_GICV2_INTID_MASK       0x3ffu
#define EXYNOS7904_GICV2_SPURIOUS_FIRST   1020u
#define EXYNOS7904_GICV2_SPURIOUS_LAST    1023u
#define EXYNOS7904_GICV2_SGI_SIGNAL       0u
#define EXYNOS7904_GICV2_SGI_STOP          1u
#define EXYNOS7904_GICV2_PPI_VTIMER       27u
#define EXYNOS7904_GICV2_SPI_FIRST        32u

enum exynos7904_gicv2_irq_kind {
    EXYNOS7904_GICV2_IRQ_SPURIOUS = 0,
    EXYNOS7904_GICV2_IRQ_CPU_SIGNAL,
    EXYNOS7904_GICV2_IRQ_CPU_STOP,
    EXYNOS7904_GICV2_IRQ_VTIMER,
    EXYNOS7904_GICV2_IRQ_SPI,
    EXYNOS7904_GICV2_IRQ_UNHANDLED
};

struct exynos7904_gicv2_irq_ack {
    uint32_t iar_token;
    uint32_t intid;
    uint32_t source_cpu;
    bool has_acknowledgement;
};

static inline struct exynos7904_gicv2_irq_ack
exynos7904_gicv2_decode_iar(uint32_t iar)
{
    struct exynos7904_gicv2_irq_ack ack;
    ack.iar_token = iar;
    ack.intid = iar & EXYNOS7904_GICV2_INTID_MASK;
    ack.source_cpu = (iar >> 10) & 7u;
    ack.has_acknowledgement =
        !(ack.intid >= EXYNOS7904_GICV2_SPURIOUS_FIRST &&
          ack.intid <= EXYNOS7904_GICV2_SPURIOUS_LAST);
    return ack;
}

static inline enum exynos7904_gicv2_irq_kind
exynos7904_gicv2_classify_irq(uint32_t intid)
{
    if (intid >= EXYNOS7904_GICV2_SPURIOUS_FIRST &&
        intid <= EXYNOS7904_GICV2_SPURIOUS_LAST) {
        return EXYNOS7904_GICV2_IRQ_SPURIOUS;
    }
    if (intid == EXYNOS7904_GICV2_SGI_SIGNAL) {
        return EXYNOS7904_GICV2_IRQ_CPU_SIGNAL;
    }
    if (intid == EXYNOS7904_GICV2_SGI_STOP) {
        return EXYNOS7904_GICV2_IRQ_CPU_STOP;
    }
    if (intid == EXYNOS7904_GICV2_PPI_VTIMER) {
        return EXYNOS7904_GICV2_IRQ_VTIMER;
    }
    if (intid >= EXYNOS7904_GICV2_SPI_FIRST &&
        intid < EXYNOS7904_GICV2_SPURIOUS_FIRST) {
        return EXYNOS7904_GICV2_IRQ_SPI;
    }
    return EXYNOS7904_GICV2_IRQ_UNHANDLED;
}

/* Only real acknowledgements may be completed with the original IAR token. */
static inline bool
exynos7904_gicv2_should_eoi(const struct exynos7904_gicv2_irq_ack *ack)
{
    return ack != 0 && ack->has_acknowledgement;
}

#endif
