#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include "../drivers/scsc/exynos7904_gicv2_spi_registry.h"

int main(void)
{
    struct exynos7904_gicv2_spi_slot_view slots[4] = {
        { 0, 0 }, { 44, 0 }, { 0, 1 }, { 0, 0 }
    };

    assert(exynos7904_gicv2_spi_intid_valid(32, 1019));
    assert(exynos7904_gicv2_spi_intid_valid(1019, 1019));
    assert(!exynos7904_gicv2_spi_intid_valid(31, 1019));
    assert(!exynos7904_gicv2_spi_intid_valid(1020, 1019));
    assert(!exynos7904_gicv2_spi_intid_valid(318, 100));
    assert(exynos7904_gicv2_spi_attach_args_valid(318, 1019, true));
    assert(!exynos7904_gicv2_spi_attach_args_valid(318, 1019, false));

    assert(exynos7904_gicv2_spi_find(slots, 4, 44) == 1);
    assert(exynos7904_gicv2_spi_find(slots, 4, 45) == -1);
    assert(exynos7904_gicv2_spi_find(slots, 4, 0) == -1);
    assert(exynos7904_gicv2_spi_find(NULL, 4, 44) == -1);
    assert(exynos7904_gicv2_spi_find_free(slots, 4) == 0);
    assert(exynos7904_gicv2_spi_find_free(NULL, 4) == -1);

    slots[0].busy = 1;
    assert(exynos7904_gicv2_spi_find_free(slots, 4) == 3);
    slots[3].intid = 55;
    assert(exynos7904_gicv2_spi_find_free(slots, 4) == -1);

    return 0;
}
