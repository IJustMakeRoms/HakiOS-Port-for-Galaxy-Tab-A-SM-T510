# GICv2 CPU-interface helper port

This commit adds calculation-only helpers for the GICv2 CPU interface. It does
not read or write GICC registers and does not install an exception handler.

The helpers cover:
- Extracting the 10-bit interrupt ID and source CPU field from an IAR value.
- Recognising the architecturally reserved spurious INTIDs 1020–1023.
- Preserving the acknowledge token for the matching EOIR write.
- Building an SGIR value for a selected CPU target list or broadcast filter.

The test covers normal and spurious acknowledgements, source CPU extraction,
EOI-token preservation, SGI target lists, broadcast mode and invalid arguments.

## Integration warning

A real GICv2 implementation still needs the kernel's exception-entry path to
read GICC_IAR, dispatch timer/SGI/SPI interrupts, and write the matching
GICC_EOIR token. It must also initialise distributor and per-CPU interfaces,
route SPIs through GICD_ITARGETSR, and preserve CPU bring-up, shutdown,
sleep/wake and boot-loader handoff. The existing HakiOS GICv3 implementation
uses a different system-register interface and redistributor model; these
helpers alone do not replace it.

No tablet hardware is touched and no interrupt is enabled by this code.
