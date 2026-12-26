# Exynos 7904 GICv2: board-data gap in HakiOS

Status: source audit only. No kernel source or board schema has been changed.

Audited upstream HakiOS at
`oosexgang/hakios-xnu-kernel`, commit
`af2c28996adea7dabcc63fe323a8170e1e8b9dd3`.

## What the current board schema says

In `tools/boards.py`, the SoC `platform` schema currently has:

- `gic_dist`: required physical distributor base.
- `gic_redist`: required physical redistributor base.
- `gic_redist_size` and `gic_redist_stride`: optional redistributor geometry.

There is no `gic_cpu` or CPU-interface size field in that schema. The existing
GICv3 driver obtains its distributor and redistributor resources from the
runtime device-tree node `/arm-io/gic`; it does not use a GICv2 CPU-interface
resource in the board table.

The SM-T510's controller is GICv2-compatible, so its CPU interface is a
memory-mapped GICC block, not a GICv3 redistributor. The current HakiOS schema
therefore cannot describe all the GICv2 resources through its existing
`platform` fields.

## Required upstream design decision

Before writing the real backend, HakiOS needs one consistent source of
controller resources:

**Option A: device-tree resources.** Extend the generic interrupt-controller
device-tree parser to expose distributor and CPU-interface regions for GICv2,
then have the GICv2 backend consume those validated regions. This is closest
to the existing GICv3 resource-discovery pattern.

**Option B: generated SoC platform data.** Extend the SoC schema, generated
tables and kernel board structure with explicit GICv2 CPU-interface base and
size fields, and make the controller type explicit. The GICv2 backend must
not interpret a redistributor address as a CPU-interface address.

Do not mix these models or silently infer the CPU-interface address from the
distributor. The final SM-T510 DTB/DTBO must establish the actual resource
ranges and whether the CPU interface is accessible in the kernel's security
state.

## SM-T510-specific validation still required

- Confirm the final merged device tree's GIC distributor and CPU-interface
  `reg` ranges, not just a generic Exynos DTS fragment.
- Confirm the GIC binding and interrupt-parent relationship for the SCSC
  mailbox interrupts.
- Confirm CPU-interface accessibility and interrupt group/security state.
- Confirm CPU-to-GIC target mapping for SGIs and interrupt routing.
- Only then map the blocks with `ml_io_map()` and begin a read-only hardware
  identification pass.

## Consequence for Wi-Fi

The SCSC MIF's mailbox interrupts cannot be attached through HakiOS'
GICv3-only API on this tablet. A GICv2 backend and the resource-discovery
decision above are prerequisites. The previously committed GICv2 helpers
remain host-testable building blocks, not a working interrupt controller.
