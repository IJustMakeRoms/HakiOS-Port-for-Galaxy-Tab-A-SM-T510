#ifndef HAKIOS_GPIO_BANK_LIB_H_
#define HAKIOS_GPIO_BANK_LIB_H_

#include <Base.h>

typedef enum {
  HAKIOS_GPIO_CTRL_ALIVE = 0,
  HAKIOS_GPIO_CTRL_DISPAUD,
  HAKIOS_GPIO_CTRL_FSYS,
  HAKIOS_GPIO_CTRL_TOP
} HAKIOS_GPIO_CONTROLLER;

typedef struct {
  HAKIOS_GPIO_CONTROLLER Controller;
  UINT64                 ControllerBase;
  CONST CHAR8            *Name;
  UINT8                  PinCount;
  UINT16                 RegisterOffset;
} HAKIOS_GPIO_BANK;

VOID
GetGpioBanks (
  OUT CONST HAKIOS_GPIO_BANK **Bank,
  OUT UINT8                  *Count
  );

#endif
