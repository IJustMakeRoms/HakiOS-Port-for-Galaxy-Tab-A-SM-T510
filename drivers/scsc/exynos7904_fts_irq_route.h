#ifndef HAKIOS_EXYNOS7904_FTS_IRQ_ROUTE_H
#define HAKIOS_EXYNOS7904_FTS_IRQ_ROUTE_H

#include <stdbool.h>
#include <stdint.h>

/*
 * Samsung Exynos7885 DTS represents GPA0's eight individual wakeup lines
 * as GIC SPI tuples <0, pin, flags>. GICv2 SPI INTIDs are 32 + SPI number.
 * This adapter maps GPA0 pin 0..7 to GIC INTID 32..39.
 *
 * The tuple flags and ST vendor stm,irq_type value are not decoded here.
 * The board must establish the actual trigger mode before enabling an IRQ.
 */
#define EXYNOS7904_FTS_IRQ_GPIO_PIN 0u
#define EXYNOS7904_GPA0_IRQ_PIN_COUNT 8u
#define EXYNOS7904_GPA0_GIC_SPI_BASE 32u
#define EXYNOS7904_GPA0_GIC_SPI_LAST 39u

static inline bool
exynos7904_gpa0_pin_valid(uint32_t pin)
{
    return pin < EXYNOS7904_GPA0_IRQ_PIN_COUNT;
}

static inline bool
exynos7904_gpa0_gic_intid(uint32_t pin, uint32_t *intid)
{
    if (!exynos7904_gpa0_pin_valid(pin) || intid == 0)
        return false;
    *intid = EXYNOS7904_GPA0_GIC_SPI_BASE + pin;
    return true;
}

static inline bool
exynos7904_fts_gic_intid(uint32_t *intid)
{
    return exynos7904_gpa0_gic_intid(EXYNOS7904_FTS_IRQ_GPIO_PIN, intid);
}

#endif
