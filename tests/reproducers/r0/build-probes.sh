#!/bin/sh
# Build the probes with one pair's compiler and SDK.
# usage: build-probes.sh PAIR OUTPUT_DIR
set -eu
here=$(CDPATH= cd -P -- "$(dirname -- "$0")" && pwd)
pair=$(realpath -e "$1"); mkdir -p "$2"
for name in crtprobe; do
	"$pair/bin/x86_64-aros-gcc" -O2 -Wall -Wextra -Werror "$here/$name.c" -o "$2/$name"
done
