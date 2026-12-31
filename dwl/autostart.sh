#!/usr/bin/env sh

configDir=$(CDPATH= cd -P "$(dirname "$0")" && pwd -P) || exit 1

# Wallpaper
"$configDir/scripts/change-wallpaper.sh" --restore </dev/null

# Clipboard history
wl-paste --watch cliphist store </dev/null &

# Clipboard persistence
wl-clip-persist --clipboard regular </dev/null &

# Notification daemon, if desired
# fnott </dev/null &

# Status bar -- preserve dwl's standard input
exec "$configDir/bar.sh"
