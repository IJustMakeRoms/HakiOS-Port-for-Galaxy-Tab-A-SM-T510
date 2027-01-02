# Parser tests include malformed ranges and overflow boundaries.
# GICv2 DT tuple parsing and all pure helpers are host-tested without hardware.
CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -pedantic
BUILD_DIR ?= build/host-tests

TESTS := \
	exynos7904_i2c4_clock_map_test \
	exynos7904_i2c4_gpio_map_test \
	exynos7904_fts_fifo_test \
	exynos7904_fts_input_test \
	exynos7904_fts_touch_test \
	exynos7904_gicv2_cpu_access_test \
	exynos7904_gicv2_dist_probe_test \
	exynos7904_gicv2_dt_regs_test \
	exynos7904_gicv2_cpu_test \
	exynos7904_gicv2_dispatch_test \
	exynos7904_gicv2_irq_dispatch_test \
	exynos7904_gicv2_regs_test \
	exynos7904_gicv2_spi_plan_test \
	exynos7904_gicv2_spi_registry_test \
	exynos7904_mif_protocol_test \
	exynos7904_mx140_fw_test \
	exynos7904_scsc_mif_probe_test \
	hakios_adb_reboot_policy_test \
	hakios_boot_recovery_policy_test \
	hakios_boot_rollback_policy_test

.PHONY: test clean

test: $(addprefix $(BUILD_DIR)/,$(TESTS))
	@set -e; for test_bin in $^; do echo "RUN $$test_bin"; "$$test_bin"; done
	@echo "All host helper tests passed."

$(BUILD_DIR)/%: tests/%.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -I. -Idrivers/scsc $< -o $@

clean:
	rm -rf $(BUILD_DIR)
