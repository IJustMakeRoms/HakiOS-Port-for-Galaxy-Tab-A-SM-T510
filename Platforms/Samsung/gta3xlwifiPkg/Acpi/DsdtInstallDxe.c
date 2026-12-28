#include <Uefi.h>
#include <Protocol/AcpiTable.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiDriverEntryPoint.h>

#include "DSDTData.h"

EFI_STATUS
EFIAPI
DsdtInstallDxeEntryPoint (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
  EFI_STATUS             Status;
  EFI_ACPI_TABLE_PROTOCOL *AcpiTable;
  UINTN                  TableKey;

  Status = gBS->LocateProtocol (
                  &gEfiAcpiTableProtocolGuid,
                  NULL,
                  (VOID **)&AcpiTable
                  );
  if (EFI_ERROR (Status)) {
    return Status;
  }

  TableKey = 0;
  return AcpiTable->InstallAcpiTable (
                      AcpiTable,
                      (VOID *)(UINTN)mGta3xlwifiDsdt,
                      sizeof (mGta3xlwifiDsdt),
                      &TableKey
                      );
}
