#!/usr/bin/env sh

dir="$HOME/pictures/screenshots"
mkdir -p "$dir" || exit 1

geometry="$(slurp \
    -b '#1a1b2680' \
    -c '#7dcfffff' \
    -s '#00000000' \
    -w 2 \
    </dev/null)" || exit 0

file="$dir/screenshot_$(date '+%Y-%m-%d-%H-%M-%S').png"

grim -g "$geometry" -t png "$file" || exit 1
wl-copy -t image/png < "$file"
