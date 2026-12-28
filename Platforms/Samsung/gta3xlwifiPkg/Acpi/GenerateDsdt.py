#!/usr/bin/env python3
"""Compile the platform DSDT and emit a C header for the DXE installer."""
import pathlib
import subprocess
import tempfile

HERE = pathlib.Path(__file__).resolve().parent
ASL = HERE / "DSDT.asl"
HEADER = HERE / "DSDTData.h"

def main():
    with tempfile.TemporaryDirectory(prefix="hakios-dsdt-") as tmp:
        prefix = pathlib.Path(tmp) / "DSDT"
        subprocess.run(
            ["iasl", "-p", str(prefix), str(ASL)],
            check=True,
        )
        aml = prefix.with_suffix(".aml").read_bytes()

    if len(aml) < 36 or aml[:4] != b"DSDT":
        raise SystemExit("iasl output is not a valid DSDT table")
    declared_length = int.from_bytes(aml[4:8], "little")
    if declared_length != len(aml):
        raise SystemExit("DSDT header length does not match AML file")
    if sum(aml) & 0xFF:
        raise SystemExit("DSDT ACPI checksum is invalid")

    rows = []
    for offset in range(0, len(aml), 12):
        rows.append("  " + ", ".join(f"0x{b:02X}" for b in aml[offset:offset + 12]) + ",")
    HEADER.write_text(
        "#ifndef GTA3XLWIFI_DSDT_DATA_H\\n"
        "#define GTA3XLWIFI_DSDT_DATA_H\\n"
        "#include <Uefi.h>\\n"
        "STATIC CONST UINT8 mGta3xlwifiDsdt[] = {\\n"
        + "\\n".join(rows)
        + "\\n};\\n"
        "#endif\\n",
        encoding="ascii",
    )
    print(f"Generated {HEADER} ({len(aml)} bytes)")

if __name__ == "__main__":
    main()
