#!/usr/bin/env sh

configDir=$(CDPATH= cd -P "$(dirname "$0")/.." && pwd -P) || exit 1

selection=$(cliphist list | fuzzel \
    --config "$configDir/fuzzel-config" \
    --dmenu \
    --only-match \
    --with-nth 2 \
    --placeholder="Clipboard") || exit 0

[ -n "$selection" ] || exit 0

printf '%s\n' "$selection" | cliphist decode | wl-copy
