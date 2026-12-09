/* SPDX-License-Identifier: GPL-3.0-only */
/* BatleXP G350, tested by nbsimmons on an adapted 1.1.1 R36S card.
 * docs/devices/g350.md records the sources and limits of that test.
 * The 3.5-inch 4:3 panel has 70 x 52.5 mm of active glass by its diagonal.
 * Keep the tested card's conservative R36S volume window; no G350-specific
 * maximum or boost is inferred. No borrowed 3D model or untested links.
 */
#include "profile.h"
#include "g350_input.h"
#include "r36s_levels.h"
extern const dev_default dev_coreopts_g350[];
static const dev_button g350_buttons[] = {
	{ IN_UP,     "UP",     DEV_CAP_DPAD,     DEV_ICON_NONE, 0 },
	{ IN_DOWN,   "DOWN",   DEV_CAP_DPAD,     DEV_ICON_NONE, 0 },
	{ IN_LEFT,   "LEFT",   DEV_CAP_DPAD,     DEV_ICON_NONE, 0 },
	{ IN_RIGHT,  "RIGHT",  DEV_CAP_DPAD,     DEV_ICON_NONE, 0 },
	{ IN_ACCEPT, "A",      DEV_CAP_ROUND,    DEV_ICON_NONE, 0 },
	{ IN_BACK,   "B",      DEV_CAP_ROUND,    DEV_ICON_NONE, 0 },
	{ IN_X,      "X",      DEV_CAP_ROUND,    DEV_ICON_NONE, 0 },
	{ IN_Y,      "Y",      DEV_CAP_ROUND,    DEV_ICON_NONE, 0 },
	{ IN_L1,     "L1",     DEV_CAP_SHOULDER, DEV_ICON_NONE, 0 },
	{ IN_R1,     "R1",     DEV_CAP_SHOULDER, DEV_ICON_NONE, 0 },
	{ IN_L2,     "L2",     DEV_CAP_SHOULDER, DEV_ICON_NONE, 0 },
	{ IN_R2,     "R2",     DEV_CAP_SHOULDER, DEV_ICON_NONE, 0 },
	/* The sticks, pressed: drawn as the stick, its name on it */
	{ IN_L3,     "L3",     DEV_CAP_STICK,    DEV_ICON_NONE, 0 },
	{ IN_R3,     "R3",     DEV_CAP_STICK,    DEV_ICON_NONE, 0 },
	/* Round blank keys, the words printed on the body under them: the
	 * glyph is the word */
	{ IN_SELECT, "SELECT", DEV_CAP_ROUND,    DEV_ICON_NONE, 0 },
	{ IN_START,  "START",  DEV_CAP_ROUND,    DEV_ICON_NONE, 0 },
	/* FN, printed over a round blank key */
	{ IN_MENU,   "FN",     DEV_CAP_ROUND,    DEV_ICON_NONE, 0 },
	{ IN_VOLUP,  "VOL+",   DEV_CAP_ROCKER,   DEV_ICON_NONE, 0 },
	{ IN_VOLDN,  "VOL-",   DEV_CAP_ROCKER,   DEV_ICON_NONE, 0 },
	{ IN_POWER,  "POWER",  DEV_CAP_PILL,     DEV_ICON_NONE, 0 },
};


static const char *const g350_zones[] = { "soc-thermal", "gpu-thermal", NULL };
const device_profile device_profile_g350 = {
    .id = "g350", .name = "BatleXP G350", .short_name = "G350",
    .kernel = { "ROCKNIX", "G350" },
    .userdata = "g350", .boot_label = "G350BOOT",
    .screen = {
        .panel_w = 640, .panel_h = 480, .turn = 0,
        .active_w_mm = 70.0f, .active_h_mm = 52.5f,
        .aspect_w = 4, .aspect_h = 3, .still = true,
    },
    .chords = {
        .bright = DEV_BRIGHT_MENU_VOL, .menu_on_release = true,
        .home_chord = true, .stick_dpad = true,
    },
    .input = G350_INPUT, .sdl_pad = G350_SDL_PAD,
    .buttons = g350_buttons, .n_buttons = sizeof g350_buttons / sizeof g350_buttons[0],
    .model = NULL,
    .gpu_shaders = true, .gpu_frames = true, .speaker_mono = true,
    .boost_vol_cells = R36S_BOOST_VOL_CELLS,
    .rumble = true, .stick_gains = true,
    .usb_shared_port = true, .no_charge_limit = true, .screen_colors = true,
    .wifi = DEV_WIFI_ADAPTER, .thermal_zones = g350_zones,
    .coreopts = dev_coreopts_g350,
};
