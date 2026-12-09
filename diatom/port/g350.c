/* SPDX-License-Identifier: GPL-3.0-only */
/* G350: the tested R36S input and RK3326 port, its own save folder. */
#define RK_PORT          "g350"
#include "../../src/device/r36s_input.h"
#define RK_KEYS          R36S_KEYS
#define RK_STICKS        1
#define RK_STICK_DEAD    R36S_STICK_DEAD
#define RK_DMC           0
#define RK_JACK          0

/* Keep the tested card's conservative R36S gain limits until G350-specific
 * speaker and headphone limits are measured; the board selects SPK.
 */
#define RK_LEVELS          1
#define SPK_ATT_TOP        24
#define SPK_ATT_BOTTOM     121
#define HP_ATT_TOP         18
#define HP_ATT_BOTTOM      188
#define RK_BOOST_VOL_CELLS 4

#include "pixel2.c"
