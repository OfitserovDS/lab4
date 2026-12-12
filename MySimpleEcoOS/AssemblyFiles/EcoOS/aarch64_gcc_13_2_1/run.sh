#!/usr/bin/env bash
set -eu

cd -- "$(dirname -- "$0")"
case $(uname -s) in
    Darwin) display=cocoa ;;
    *) display=gtk ;;
esac

image=kernel8.img
if [ "${DEBUG:-0}" = 1 ]; then
    image=debug/kernel8.img
fi
exec "${QEMU:-qemu-system-aarch64}" -M raspi3b -kernel "$image" \
    -serial stdio -display "${QEMU_DISPLAY:-$display}" "$@"
