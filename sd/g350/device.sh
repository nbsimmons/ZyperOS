#!/bin/sh
# G350 test build. Runtime and diagnostics inherited from sd/r36s/device.sh.

export USERDATA_PATH=$SDCARD/.userdata/g350

HAS_PORTS=1        # bash and the rest in its image (plastron's board/zyperos/ports.config)
HAS_PORTMASTER=1   # its files in this payload (ZyperOS/portmaster, src/device/g350_build.c)
HAS_PORTKEYS=1     # portkeys in this payload: its FN from its profile, its hardware tools/pkdev_g350.c
HAS_PORT_STILL=1   # the loading screen held by plastron's splash, at the panel's own 640x480
HAS_PORT_TURN=0    # its panel is not turned
HAS_ZYHOME=1       # MENU+START held: zyhome reads its FN from src/device/r36s_input.h
HAS_USBDRIVE=1
HAS_OFF_PENDING=1  # its power-off has the Pixel 2's last step (plastron's lastoff)
export ZYPEROS_SDL_PAD="19003982010000008811000088010000,r36s_Gamepad," ZYPEROS_SDL_PAD_CRC=8239 \
	ZYPEROS_SDL_PAD_DPAD=13 ZYPEROS_SDL_PAD_A=1
EQ_SLAVE=mixed
EQ_SLAVE_USB=usb

device_boot_mount() {
	mkdir -p /tmp/zyperos-boot &&
		mount -t vfat -o ro,noatime,nosuid,nodev /dev/mmcblk0p1 /tmp/zyperos-boot 2> /dev/null &&
		BOOT_DIR=/tmp/zyperos-boot
}
device_boot_unmount() { umount /tmp/zyperos-boot 2> /dev/null; }

WIFI_DOWN="no adapter, or it did not come up"

wifi_follow() {
	i=0
	while [ $i -lt 200 ] && pidof splash > /dev/null; do
		sleep 0.1
		i=$((i + 1))
	done
	had=
	while : ; do
		if [ -d /sys/class/net/wlan0 ]; then
			if [ -z "$had" ]; then
				had=1
				boot_env
				[ "$WIFI" = 1 ] && wifi_on &
			fi
		elif [ -n "$had" ]; then
			had=
			/etc/init.d/wpa_supplicant stop > /dev/null 2>&1
		fi
		sleep 2
	done
}
device_radios() { wifi_follow; }

device_log() {
	{
		echo "g350: model $(tr -d '\0' < /proc/device-tree/model 2> /dev/null)"
		echo "g350: cmdline $(cat /proc/cmdline 2> /dev/null)"
		ls /dev/mmcblk* 2> /dev/null | sed 's/^/g350: card /'
		dmesg 2> /dev/null | grep -iE 'panel|dsi|st7703|generic-dsi|mmc[0-9]|battery at start|joypad|rk817|frame buffer device' |
			sed 's/^/kernel: /'
		grep -E '^(N|H):' /proc/bus/input/devices 2> /dev/null | sed 's/^/g350: input /'
		for f in /sys/class/power_supply/*/uevent; do
			sed "s|^|g350: $(basename "$(dirname "$f")") |" "$f"
		done 2> /dev/null
		for f in /sys/class/usb_role/*/role /sys/class/extcon/*/state; do
			[ -e "$f" ] && echo "g350: $f $(tr '\n' ' ' < "$f")"
		done 2> /dev/null
		cat /run/usbrole/state 2> /dev/null | sed 's/^/g350: usbrole /'
		dmesg 2> /dev/null | grep -iE 'jackswitch' | sed 's/^/kernel: /'
		device_bootstage
	} >> "$LOG" 2>&1 &
	device_usb_follow >> "$LOG" 2>&1 &
	device_jack_follow >> "$LOG" 2>&1 &
}

device_bootstage() {
	for kind in mark accum; do
		for d in /proc/device-tree/bootstage/*; do
			[ -f "$d/$kind" ] || continue
			set -- $(od -An -tu1 "$d/$kind" 2> /dev/null)
			[ $# -eq 4 ] || continue
			echo "$((($1 << 24) | ($2 << 16) | ($3 << 8) | $4)) $(tr -d '\0' < "$d/name" 2> /dev/null)"
		done | sort -n | while read -r us name; do
			printf 'g350: u-boot %s %d.%06d s %s\n' "$kind" $((us / 1000000)) $((us % 1000000)) "$name"
		done
	done
}

device_jack_follow() {
	grep -q ' /sys/kernel/debug ' /proc/mounts || mount -t debugfs debugfs /sys/kernel/debug 2> /dev/null
	pin=$(grep -h '(gpio2-22)' /sys/kernel/debug/pinctrl/*/pinconf-pins 2> /dev/null | head -n 1)
	[ -n "$pin" ] || pin="none in the pinctrl debugfs"
	echo "g350: jack pin: $pin"
	last=
	n=0
	while [ $n -lt 600 ]; do
		line=$(grep -h -i -E 'headphone|hp-det' /sys/kernel/debug/gpio 2> /dev/null | tr -s ' ')
		irq=$(grep 'Headphone detection' /proc/interrupts 2> /dev/null | tr -s ' ')
		now="gpio [${line:-none}] irq [${irq:-none}]"
		if [ "$now" != "$last" ]; then
			echo "g350: jack at $(cut -d' ' -f1 /proc/uptime) s: $now"
			last=$now
		fi
		n=$((n + 1))
		sleep 1
	done
}

device_usb_follow() {
	cat /dev/kmsg 2> /dev/null | while IFS= read -r rec; do
		case "$rec" in
		" "*) continue ;;                  # a record's key=value lines
		esac
		msg=${rec#*;}
		case "$msg" in
		*"Mode Mismatch"*) continue ;;      # a register read in the other mode
		*usbrole*|*dwc2*|*"usb "[0-9]*|*usb[0-9]*|*gadget*|*udc*|*UDC*|*ncm*|*extcon*) ;;
		"VFS: Mounted root"*|"splash: "*|"zyperos: first frame at "*|"zyboot: "*) ;;
		*) continue ;;
		esac
		us=$(echo "${rec%%;*}" | cut -d, -f3)
		case "$us" in
		''|*[!0-9]*) echo "kernel: $msg" ;;
		*) printf 'kernel: [%5d.%06d] %s\n' $((us / 1000000)) $((us % 1000000)) "$msg" ;;
		esac
	done
}
