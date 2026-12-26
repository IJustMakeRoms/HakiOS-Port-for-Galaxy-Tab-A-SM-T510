#include <assert.h>
#include "../drivers/scsc/exynos7904_gicv2_dispatch.h"

int main(void)
{
    assert(exynos7904_gicv2_classify_irq(0) == EXYNOS7904_GICV2_IRQ_SIGNAL);
    assert(exynos7904_gicv2_classify_irq(1) == EXYNOS7904_GICV2_IRQ_STOP);
    assert(exynos7904_gicv2_classify_irq(27) == EXYNOS7904_GICV2_IRQ_VTIMER);
    assert(exynos7904_gicv2_classify_irq(32) == EXYNOS7904_GICV2_IRQ_SPI);
    assert(exynos7904_gicv2_classify_irq(89) == EXYNOS7904_GICV2_IRQ_SPI);
    assert(exynos7904_gicv2_classify_irq(1019) == EXYNOS7904_GICV2_IRQ_SPI);
    assert(exynos7904_gicv2_classify_irq(16) == EXYNOS7904_GICV2_IRQ_UNHANDLED);
    assert(exynos7904_gicv2_classify_irq(31) == EXYNOS7904_GICV2_IRQ_UNHANDLED);
    assert(exynos7904_gicv2_classify_irq(1020) == EXYNOS7904_GICV2_IRQ_SPURIOUS);
    assert(exynos7904_gicv2_classify_irq(1021) == EXYNOS7904_GICV2_IRQ_SPURIOUS);
    assert(exynos7904_gicv2_classify_irq(1022) == EXYNOS7904_GICV2_IRQ_SPURIOUS);
    assert(exynos7904_gicv2_classify_irq(1023) == EXYNOS7904_GICV2_IRQ_SPURIOUS);
    assert(exynos7904_gicv2_classify_irq(1024) == EXYNOS7904_GICV2_IRQ_UNHANDLED);
    return 0;
}
