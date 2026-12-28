##
# HakiOS SM-T510 UEFI platform build entry point.
# Based on the Samsung S5E7904 gta3xllte Mu-Silicium platform builder.
##

import logging
import os
import subprocess
import sys

from edk2toolext.environment import shell_environment
from edk2toolext.environment.uefi_build import UefiBuilder
from edk2toolext.invocables.edk2_platform_build import BuildSettingsManager, Edk2PlatformBuild
from edk2toolext.invocables.edk2_pr_eval import PrEvalSettingsManager
from edk2toolext.invocables.edk2_setup import RequiredSubmodule, SetupSettingsManager, Edk2PlatformSetup
from edk2toolext.invocables.edk2_update import UpdateSettingsManager, Edk2Update
from edk2toolext.invocables.edk2_parse import ParseSettingsManager

class CommonPlatform:
    PackagesSupported = ("gta3xlwifiPkg",)
    ArchSupported = ("AARCH64",)
    TargetsSupported = ("DEBUG", "RELEASE")
    Scopes = ("gta3xlwifi", "gcc_aarch64_linux", "edk2-build")
    WorkspaceRoot = os.path.abspath(os.environ.get(
        "HAKIOS_UEFI_WORKSPACE",
        os.path.join(os.path.dirname(__file__), "..", "..", "..")
    ))
    PackagesPath = (
        "Platforms/Samsung",
        "Common/Mu",
        "Common/Mu_OEM_Sample",
        "Mu_Basecore",
        "Silicon/Samsung",
        "Silicon/Silicium",
        "Silicium-ACPI",
        "Silicium-ACPI/Platforms/Samsung",
        "Silicium-ACPI/Silicon/Samsung",
    )

class SettingsManager(UpdateSettingsManager, SetupSettingsManager,
                      PrEvalSettingsManager, ParseSettingsManager):
    def GetPackagesSupported(self):
        return CommonPlatform.PackagesSupported
    def GetArchitecturesSupported(self):
        return CommonPlatform.ArchSupported
    def GetTargetsSupported(self):
        return CommonPlatform.TargetsSupported
    def GetRequiredSubmodules(self):
        return [
            RequiredSubmodule("Binaries", True),
            RequiredSubmodule("Common/Mu", True),
            RequiredSubmodule("Common/Mu_OEM_Sample", True),
            RequiredSubmodule("Mu_Basecore", True),
            RequiredSubmodule("Silicium-ACPI", True),
            RequiredSubmodule("Silicon/Silicium/OpensslPkg/Library/OpensslLib/openssl", True),
        ]
    def SetArchitectures(self, requested):
        unsupported = set(requested) - set(self.GetArchitecturesSupported())
        if unsupported:
            raise Exception("Unsupported architecture: " + " ".join(sorted(unsupported)))
        self.ActualArchitectures = requested
    def GetWorkspaceRoot(self):
        return CommonPlatform.WorkspaceRoot
    def GetActiveScopes(self):
        return CommonPlatform.Scopes
    def GetPlatformDscAndConfig(self):
        return ("gta3xlwifiPkg/gta3xlwifi.dsc", {})
    def GetName(self):
        return "gta3xlwifi"
    def GetPackagesPath(self):
        return CommonPlatform.PackagesPath

class PlatformBuilder(UefiBuilder, BuildSettingsManager):
    def __init__(self):
        UefiBuilder.__init__(self)
    def AddCommandLineOptions(self, parser):
        parser.add_argument("-a", "--arch", dest="build_arch", type=str,
                            default="AARCH64", help="AARCH64 only")
    def RetrieveCommandLineOptions(self, args):
        if args.build_arch.upper() != "AARCH64":
            raise Exception("SM-T510 UEFI supports AARCH64 only")
    def GetWorkspaceRoot(self):
        return CommonPlatform.WorkspaceRoot
    def GetPackagesPath(self):
        return [shell_environment.GetBuildVars().GetValue("FEATURE_CONFIG_PATH", "")] + list(CommonPlatform.PackagesPath)
    def GetActiveScopes(self):
        return CommonPlatform.Scopes
    def GetName(self):
        return "gta3xlwifiPkg"
    def SetPlatformEnv(self):
        self.env.SetValue("PRODUCT_NAME", "gta3xlwifi", "SM-T510 platform")
        self.env.SetValue("ACTIVE_PLATFORM", "gta3xlwifiPkg/gta3xlwifi.dsc", "SM-T510 platform")
        self.env.SetValue("TARGET_ARCH", "AARCH64", "SM-T510 platform")
        self.env.SetValue("TOOL_CHAIN_TAG", "CLANGPDB", "EDK2 toolchain")
        self.env.SetValue("EMPTY_DRIVE", "FALSE", "Default")
        self.env.SetValue("RUN_TESTS", "FALSE", "Default")
        self.env.SetValue("SHUTDOWN_AFTER_RUN", "FALSE", "Default")
        self.env.SetValue("BLD_*_BUILDID_STRING", "Unknown", "Default")
        self.env.SetValue("BUILDREPORTING", "TRUE", "Build report")
        self.env.SetValue("BUILDREPORT_TYPES", "PCD DEPEX FLASH BUILD_FLAGS LIBRARY FIXED_ADDRESS HASH", "Build report")
        self.env.SetValue("BLD_*_MEMORY_PROTECTION", "TRUE", "Default")
        self.env.SetValue("BLD_*_SHIP_MODE", "FALSE", "Default")
        self.env.SetValue("BLD_*_ENABLE_SECUREBOOT", self.env.GetValue("ENABLE_SECUREBOOT"), "Default")
        self.env.SetValue("BLD_*_FD_BASE", self.env.GetValue("FD_BASE"), "Default")
        self.env.SetValue("BLD_*_FD_SIZE", self.env.GetValue("FD_SIZE"), "Default")
        self.env.SetValue("BLD_*_FD_BLOCKS", self.env.GetValue("FD_BLOCKS"), "Default")
        return 0
    def PlatformPreBuild(self):
        package = os.path.join(CommonPlatform.WorkspaceRoot, "Platforms", "Samsung", "gta3xlwifiPkg", "Acpi")
        generator = os.path.join(package, "GenerateDsdt.py")
        subprocess.run([sys.executable, generator], check=True)
        return 0
    def PlatformPostBuild(self):
        return 0
    def FlashRomImage(self):
        return 0

if __name__ == "__main__":
    import argparse
    parser = argparse.ArgumentParser(add_help=False)
    group = parser.add_mutually_exclusive_group()
    group.add_argument("--update", "--UPDATE", action="store_true")
    group.add_argument("--setup", "--SETUP", action="store_true")
    args, remaining = parser.parse_known_args()
    sys.argv = ["stuart", "-c", os.path.relpath(__file__)] + remaining
    if args.setup:
        Edk2PlatformSetup().Invoke()
    elif args.update:
        Edk2Update().Invoke()
    else:
        Edk2PlatformBuild().Invoke()
