# G350: the same U-Boot, root-card order and watchdog handover as R36S.
# The complete G350 tree already contains its panel; no R36S panel overlay.
setenv kernel_addr_r 0x02200000
setenv zy_root /dev/mmcblk0p
setenv zy_dtb rk3326-batlexp-g350-zyperos.dtb
setenv zy_args "rootfstype=squashfs ro rootwait console=ttyS2,1500000 console=tty1 panic=10 loglevel=7 watchdog.open_timeout=60"
zypmicrst
