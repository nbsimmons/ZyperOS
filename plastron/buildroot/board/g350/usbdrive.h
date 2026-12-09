/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The G350 test build uses the adapted card's held-host-port protocol,
 * landscape panel and R36S-compatible evdev codes. Keep these explicit:
 * the fallback Pixel 2 facts turn the panel and swap the A/B caps.
 * Cable power sensing is not claimed; the held gadget's bus ends a drive.
 */
#define DEV_PART       "/dev/mmcblk0p3"
#define DEV_PART_STAT  "/sys/class/block/mmcblk0p3/stat"
#define DEV_GADGET     "/sys/kernel/config/usb_gadget/px2"
#define DEV_VBUS_IN    NULL
#define DEV_INQUIRY    "ZyperOS G350 card"
#define DEV_TURNED     false
#define DEV_PORT_HOLD  "/run/usbrole/device"
#define DEV_KEY_A      BTN_EAST
#define DEV_KEY_B      BTN_SOUTH
#define DEV_KEY_FN     BTN_MODE
