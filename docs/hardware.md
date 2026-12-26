
# Samsung Galaxy Tab A SM-T510
## Touchscreen Hardware

- Input device: sec_touchscreen
- Linux input: /dev/input/event1
- X axis: 0-1199
- Y axis: 0-1919
- Multitouch slots: 10
- Input property: INPUT_PROP_DIRECT

Status: Detected on existing Android installation.

Note: Native HakiOS compatibility has not yet been tested.

## Touchscreen Driver

- Driver: fts_touch
- Chip configuration: FTS1BA90A
- Kernel configuration: CONFIG_TOUCHSCREEN_FTS1BA90A=y
- I2C controller: 13870000.i2c
- I2C bus: 9
- I2C address: 0x49
- Kernel version: 4.4.177

Status: Driver confirmed in existing kernel.
Native HakiOS compatibility: Not tested.
