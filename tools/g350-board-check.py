#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""G350 hardware/boot contracts that prevented the tested card from working."""
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
def read(path):
    return (ROOT / path).read_text()
def code(path):
    return re.sub(r'/\*.*?\*/|//[^\n]*', '', read(path), flags=re.S)

board = 'plastron/buildroot/board/g350/'
dts = code('plastron/buildroot/board/r36s/dts/rk3326-batlexp-g350-zyperos.dts')
# USB must never keep the G350 motor on. Merely enabling PWM0 leaves two
# competing owners of GPIO0_B7 and makes probe order decide the output.
assert '/delete-node/ &vcc_host;' in dts
assert re.search(r'&usb20_otg\s*\{\s*vbus-supply = <&otg_switch>;', dts)
assert re.search(r'&pwm0\s*\{\s*status = "okay";', dts)
assert 'pwms = <&pwm0 0 200000000 0>;' in dts
assert 'pwm-names = "enable";' in dts
assert 'amux-channel-mapping = <1 0 2 3>;' in dts
assert 'invert-absrx;' in dts
assert re.search(r'&\{/odroidgo3-joypad/sw13\}\s*\{\s*gpios = <&gpio3 21 1>;', dts)
assert 'horizontal=640,450,70,450 vertical=480,17,5,13' in dts
assert 'I seq=b9f11283' in dts
assert 'OUTPUT=SPK' in read(board + 'rootfs-overlay/etc/default/jackswitch')
# Select the baked-in panel directly, not an R36S panel overlay afterwards.
prelude = read(board + 'boot-prelude.cmd')
name = re.search(r'^setenv zy_dtb (\S+)$', prelude, re.M).group(1)
assert f'file a/{name}' in read(board + 'genimage.cfg')
assert name.removesuffix('.dtb') in read('plastron/buildroot/configs/g350_defconfig')
assert 'zy_overlay' not in prelude
assert 'G350BOOT' in read(board + 'genimage.cfg')
assert 'BOOT_LABEL=G350BOOT' in read(board + 'rootfs-overlay/etc/default/datapart')
assert '.userdata/g350' in read('sd/g350/device.sh')
# Kconfig defaults these on when their explicit "not set" lines are lost
# while copying a defconfig. Keep the tested R36S read-only/init policy.
config = read('plastron/buildroot/configs/g350_defconfig')
for option in ('BR2_TARGET_GENERIC_GETTY', 'BR2_TARGET_ROOTFS_EXT2',
               'BR2_TARGET_ROOTFS_TAR', 'BR2_TARGET_GENERIC_REMOUNT_ROOTFS_RW',
               'BR2_PACKAGE_URANDOM_SCRIPTS'):
    assert f'# {option} is not set' in config, option
# Without a board facts file usbdrive falls back to Pixel 2's portrait
# display, opposite A/B caps and unheld port; it would also lose its hold
# capability in /etc/zyperos/system.
drive = read(board + 'usbdrive.h')
assert re.search(r'#define DEV_TURNED\s+false', drive)
assert re.search(r'#define DEV_KEY_A\s+BTN_EAST', drive)
assert re.search(r'#define DEV_KEY_B\s+BTN_SOUTH', drive)
assert re.search(r'#define DEV_PORT_HOLD\s+"/run/usbrole/device"', drive)
assert 'ZyperOS G350 card' in drive
# Source only: the G350 build must not change the released R36S's defaults.
assert '.rumble = false' in code('src/device/r36s_profile.c')
assert 'OUTPUT=HP' in read('plastron/buildroot/board/r36s/rootfs-overlay/etc/default/jackswitch')
assert 'g350' not in read('config/devices').splitlines()
print('g350-board: motor ownership, speaker route, controls and boot isolation passed')
