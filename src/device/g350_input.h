/* SPDX-License-Identifier: GPL-3.0-only */
/* The G350 tree translates its GPIOs to the same evdev codes and pad
 * identity as the R36S. Keep the shared mapping and SDL GUID in one place.
 * GPIO wiring and axis routing live in rk3326-batlexp-g350-zyperos.dts.
 */
#include "r36s_input.h"
#define G350_INPUT R36S_INPUT
#define G350_SDL_PAD R36S_SDL_PAD
