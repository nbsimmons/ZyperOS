/* SPDX-License-Identifier: GPL-3.0-only */
/* G350 test build: the tested R36S card layout and RK3326 helpers. */
#include "build.h"

const dev_build device_build_g350 = {
	.id = "g350",
	.arch = "aarch64",
	.mcpu = "cortex-a53",
	.cpu = "cortex-a35",
	/* Its own platform layer, src/device/g350.c: the Pixel 2's with the
	 * R36S's keys */
	.backend = "g350",
	.diatom_port = "g350",
	.table = "mbr",
	.part_boot = 1,
	.part_root_a = 2,
	.part_root_b = 4,
	.part_games = 3,
	.helpers = DEV_HELPER_PORTKEYS | DEV_HELPER_ZYHOME | DEV_HELPER_UPDATE | DEV_HELPER_P2D |
	           DEV_HELPER_PORTS | DEV_HELPER_P8FX,
	/* Same landscape shader previews as the tested card. */
	.shaderdemo = "640x480",
	/* Its joypad driver's gain for each direction (plastron's kernel patch
	 * 8-px2-joypad-stick-tuning) */
	.sticks = "rocknix",
};
