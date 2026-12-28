/*
 * HakiOS Exynos 7904 GPIO bank metadata.
 *
 * Bank names, controller grouping and register offsets are based on the
 * SM-T510 vendor device tree and the GPL Samsung Exynos pinctrl driver.
 * This file contains descriptors only; it does not touch GPIO hardware.
 */
#include "GpioBankLib.h"

STATIC CONST HAKIOS_GPIO_BANK mGpioBanks[] = {
  /* ALIVE, pinctrl_0, base 0x11CB0000 */
  { HAKIOS_GPIO_CTRL_ALIVE,  0x11CB0000ULL, "gpa0", 8, 0x040 },
  { HAKIOS_GPIO_CTRL_ALIVE,  0x11CB0000ULL, "gpa1", 8, 0x060 },
  { HAKIOS_GPIO_CTRL_ALIVE,  0x11CB0000ULL, "gpa2", 8, 0x080 },
  { HAKIOS_GPIO_CTRL_ALIVE,  0x11CB0000ULL, "gpq0", 5, 0x0A0 },

  /* DISPAUD, pinctrl_1, base 0x148F0000 */
  { HAKIOS_GPIO_CTRL_DISPAUD, 0x148F0000ULL, "gpb0", 5, 0x000 },
  { HAKIOS_GPIO_CTRL_DISPAUD, 0x148F0000ULL, "gpb1", 4, 0x020 },
  { HAKIOS_GPIO_CTRL_DISPAUD, 0x148F0000ULL, "gpb2", 5, 0x040 },

  /* FSYS, pinctrl_2, base 0x13430000 */
  { HAKIOS_GPIO_CTRL_FSYS, 0x13430000ULL, "gpf0", 4, 0x000 },
  { HAKIOS_GPIO_CTRL_FSYS, 0x13430000ULL, "gpf2", 8, 0x020 },
  { HAKIOS_GPIO_CTRL_FSYS, 0x13430000ULL, "gpf3", 6, 0x040 },
  { HAKIOS_GPIO_CTRL_FSYS, 0x13430000ULL, "gpf4", 6, 0x060 },

  /* TOP, pinctrl_3, base 0x139B0000 */
  { HAKIOS_GPIO_CTRL_TOP, 0x139B0000ULL, "gpp0", 4, 0x000 },
  { HAKIOS_GPIO_CTRL_TOP, 0x139B0000ULL, "gpg0", 3, 0x020 },
  { HAKIOS_GPIO_CTRL_TOP, 0x139B0000ULL, "gpp1", 4, 0x040 },
  { HAKIOS_GPIO_CTRL_TOP, 0x139B0000ULL, "gpp2", 4, 0x060 },
  { HAKIOS_GPIO_CTRL_TOP, 0x139B0000ULL, "gpp3", 3, 0x080 },
  { HAKIOS_GPIO_CTRL_TOP, 0x139B0000ULL, "gpp4", 6, 0x0A0 },
  { HAKIOS_GPIO_CTRL_TOP, 0x139B0000ULL, "gpp5", 4, 0x0C0 },
  { HAKIOS_GPIO_CTRL_TOP, 0x139B0000ULL, "gpp6", 5, 0x0E0 },
  { HAKIOS_GPIO_CTRL_TOP, 0x139B0000ULL, "gpp7", 2, 0x100 },
  { HAKIOS_GPIO_CTRL_TOP, 0x139B0000ULL, "gpp8", 2, 0x120 },
  { HAKIOS_GPIO_CTRL_TOP, 0x139B0000ULL, "gpg1", 8, 0x140 },
  { HAKIOS_GPIO_CTRL_TOP, 0x139B0000ULL, "gpg2", 8, 0x160 },
  { HAKIOS_GPIO_CTRL_TOP, 0x139B0000ULL, "gpg3", 8, 0x180 },
  { HAKIOS_GPIO_CTRL_TOP, 0x139B0000ULL, "gpg4", 2, 0x1A0 },
  { HAKIOS_GPIO_CTRL_TOP, 0x139B0000ULL, "gpc0", 4, 0x1C0 },
  { HAKIOS_GPIO_CTRL_TOP, 0x139B0000ULL, "gpc1", 8, 0x1E0 },
  { HAKIOS_GPIO_CTRL_TOP, 0x139B0000ULL, "gpc2", 8, 0x200 }
};

VOID
GetGpioBanks (
  OUT CONST HAKIOS_GPIO_BANK **Bank,
  OUT UINT8                  *Count
  )
{
  if (Bank == NULL || Count == NULL) {
    return;
  }

  *Bank = mGpioBanks;
  *Count = (UINT8)(sizeof (mGpioBanks) / sizeof (mGpioBanks[0]));
}
