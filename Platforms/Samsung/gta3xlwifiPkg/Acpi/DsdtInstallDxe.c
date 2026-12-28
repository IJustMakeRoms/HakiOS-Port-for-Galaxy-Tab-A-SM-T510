#include <Uefi.h>
#include <Protocol/AcpiTable.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiDriverEntryPoint.h>

#include "DSDTData.h"
#include <IndustryStandard/Acpi.h>

extern VOID *MadtReferenceAcpiTable;
extern VOID *GtdtReferenceAcpiTable;
extern VOID *FadtReferenceAcpiTable;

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
  Status = AcpiTable->InstallAcpiTable (AcpiTable, MadtReferenceAcpiTable,
    ((EFI_ACPI_DESCRIPTION_HEADER *)MadtReferenceAcpiTable)->Length, &TableKey);
  if (EFI_ERROR (Status)) return Status;

  Status = AcpiTable->InstallAcpiTable (AcpiTable, GtdtReferenceAcpiTable,
    ((EFI_ACPI_DESCRIPTION_HEADER *)GtdtReferenceAcpiTable)->Length, &TableKey);
  if (EFI_ERROR (Status)) return Status;

  Status = AcpiTable->InstallAcpiTable (AcpiTable, FadtReferenceAcpiTable,
    ((EFI_ACPI_DESCRIPTION_HEADER *)FadtReferenceAcpiTable)->Length, &TableKey);
  if (EFI_ERROR (Status)) return Status;

  return AcpiTable->InstallAcpiTable (AcpiTable,
    (VOID *)(UINTN)mGta3xlwifiDsdt, sizeof (mGta3xlwifiDsdt), &TableKey);
}
