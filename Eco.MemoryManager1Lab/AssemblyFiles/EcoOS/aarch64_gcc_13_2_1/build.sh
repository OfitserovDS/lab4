#!/usr/bin/env bash
set -eu
exec make -C "$(dirname -- "$0")" TARGET="${TARGET:-1}" DEBUG="${DEBUG:-0}" "$@"
