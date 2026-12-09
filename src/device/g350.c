/* SPDX-License-Identifier: GPL-3.0-only */
/* G350: the tested R36S runtime, with its own folder. Speaker routing is
 * SPK in the board's jackswitch file. Jack detection is untested, so it
 * does not select an output or change the volume window here.
 */
#define RK_ID            "g350"
#define RK_DC_ONLINE     "/sys/class/power_supply/dc-charger/online"
#define RK_LEVELS_H      "r36s_levels.h"
#define RK_JACK          0

#include "pixel2.c"

#include "usbport.h"

const usb_port *plat_usb_port(void)
{
	static const usb_port port = { true, usbport_udc_peer, S_XFER_CABLE_A_TO_C };

	return &port;
}
