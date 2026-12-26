# HakiOS for Samsung Galaxy Tab A 10.1 (SM-T510)

Experimental native HakiOS port for the Samsung Galaxy Tab A Wi-Fi model.

> **Development status:** this repository is source code and hardware research, not a flashable ROM. There is currently no verified SM-T510 boot image, installer, or release build. Do not flash files from this repository to a device.

## Target hardware

| Item | Target |
|---|---|
| Device | Samsung Galaxy Tab A 10.1 (2019), SM-T510 |
| Device codename | `gta3xlwifi` |
| SoC | Samsung Exynos 7904 / universal7904 |
| CPU | 2× Cortex-A73 + 6× Cortex-A53 |
| GPU | ARM Mali-G71 MP2 |
| Native CPU architecture | ARM64 |
| Display | 1200 × 1920 |

## Project repositories

- [HakiOS device port](https://github.com/IJustMakeRoms/HakiOS-Port-for-Galaxy-Tab-A-SM-T510)
- [HakiOS XNU kernel fork](https://github.com/IJustMakeRoms/hakios-xnu-kernel)
- [Android device tree reference](https://github.com/IJustMakeRoms/device_samsung_gta3xlwifi)
- [Kernel source reference](https://github.com/IJustMakeRoms/android_kernel_gta3xlwifi)

## Current engineering focus

The port is being developed in small, testable stages. Existing work includes Exynos 7904 hardware notes, touchscreen/I²C investigations, GICv2 helper code and host-side tests.

The next critical platform milestone is completing the GICv2 resource-discovery design using verified SM-T510 device-tree data. A generic GICv3 redistributor description is not interchangeable with the GICv2 CPU interface.

See [the device support matrix](devices/gta3xlwifi/README.md) and [the development roadmap](docs/roadmap.md) before treating any component as supported.

## Audio scope

Audio work for this port targets **Bluetooth wireless audio only**. Built-in speakers and wired headphone output are outside the current scope.

## Run host-side tests

A C11 compiler and Make are required:

```sh
make test
```

GitHub Actions runs the same host test suite on pushes and pull requests. Passing host tests only validates the tested helper logic; it does not prove that the tablet boots or that a driver works on physical hardware.

## Safety and status rules

- Never mark hardware supported solely because a configuration entry exists.
- A driver is only considered supported after it builds, is integrated, and is tested on the SM-T510.
- Do not reuse firmware, memory maps, or flashing procedures from another Exynos 7904 device without device-specific validation.
- No install or flashing instructions are provided until a verified image and recovery path exist.
