[Defines]
  PLATFORM_NAME                  = gta3xlwifi
  PLATFORM_GUID                  = F54E121F-3F08-4971-9860-56892E7E78CB
  PLATFORM_VERSION               = 0.1
  DSC_SPECIFICATION              = 0x00010005
  OUTPUT_DIRECTORY               = Build/gta3xlwifiPkg
  SUPPORTED_ARCHITECTURES        = AARCH64
  BUILD_TARGETS                  = RELEASE|DEBUG
  SKUID_IDENTIFIER               = DEFAULT
  FLASH_DEFINITION               = gta3xlwifiPkg/gta3xlwifi.fdf
  USE_CUSTOM_DISPLAY_DRIVER      = 0

  # 0 = S5E7885, 1 = S5E7904.
  SOC_TYPE                       = 1

!include S5E7885Pkg/S5E7885Pkg.dsc.inc

[PcdsFixedAtBuild]
  gArmTokenSpaceGuid.PcdSystemMemoryBase|0x80000000
  gArmPlatformTokenSpaceGuid.PcdCPUCoresStackBase|0x8F400000
  gArmPlatformTokenSpaceGuid.PcdCPUCorePrimaryStackSize|0x40000

  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemManufacturer|"Samsung"
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemModel|"Galaxy Tab A 10.1 (2019)"
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemRetailModel|"gta3xlwifi"
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemRetailSku|"Galaxy_A_10_1_2019_gta3xlwifi"
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemBoardModel|"Galaxy Tab A 10.1 (2019)"

  # Simple framebuffer handover dimensions, not proof of panel initialization.
  gSiliciumPkgTokenSpaceGuid.PcdFrameBufferWidth|1200
  gSiliciumPkgTokenSpaceGuid.PcdFrameBufferHeight|1920
  gSiliciumPkgTokenSpaceGuid.PcdFrameBufferColorDepth|32

[LibraryClasses]
  MemoryMapLib|gta3xlwifiPkg/Library/MemoryMapLib/MemoryMapLib.inf

[Components]
  # Basic firmware framebuffer protocol; preserves bootloader handover where available.
  SiliciumPkg/Drivers/SimpleFbDxe/SimpleFbDxe.inf

  # ACPI table objects and runtime DSDT installer.
  gta3xlwifiPkg/Acpi/AcpiTables.inf
  gta3xlwifiPkg/Acpi/DsdtInstallDxe.inf
