#!/bin/sh
# The tested RK3326 bootloader and common A/B image assembly.
set -eu
BOARD_DIR=$(dirname "$0")
cp "$BOARD_DIR/../px2/bootloader/u-boot-px2.bin" "$BINARIES_DIR/"
sh "$BR2_EXTERNAL_PX2_PATH/board/zyperos/post-image-slots.sh" "$BOARD_DIR" "$BR2_EXTERNAL_PX2_PATH/board/zyperos/boot-slots.cmd"
