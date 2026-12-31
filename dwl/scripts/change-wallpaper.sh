#!/usr/bin/env sh

configDir=$(CDPATH= cd -P "$(dirname "$0")/.." && pwd -P) || exit 1

wallpaperDir="${WALLPAPER_DIR:-$HOME/wallpapers}"
stateDir="${XDG_STATE_HOME:-$HOME/.local/state}/${configDir##*/}"
stateFile="$stateDir/wallpaper"

: "${XDG_RUNTIME_DIR:?Runtime directory not set}"
: "${WAYLAND_DISPLAY:?Wayland display not set}"

pidFile="$XDG_RUNTIME_DIR/swaybg-${WAYLAND_DISPLAY##*/}.pid"

# Restore the wallpaper at startup
if [ "${1-}" = "--restore" ]; then
    rm -f "$pidFile"

    if [ -r "$stateFile" ]; then
        IFS= read -r wallpaper < "$stateFile"
    else
        wallpaper="$wallpaperDir/bsod.png"
    fi

    [ -f "$wallpaper" ] || exit 0

# Otherwise, open the wallpaper picker
else
    selection=$(
        for file in "$wallpaperDir"/*; do
            [ -f "$file" ] || continue

            case "$file" in
                *.png|*.jpg|*.jpeg|*.webp)
                    printf '%s\n' "${file##*/}"
                    ;;
            esac
        done | fuzzel \
            --config "$configDir/fuzzel-config" \
            --dmenu \
            --only-match \
            --placeholder="Wallpapers"
    ) || exit 0

    [ -n "$selection" ] || exit 0

    case "$selection" in
        */*) exit 1 ;;
    esac

    wallpaper="$wallpaperDir/$selection"

    [ -f "$wallpaper" ] || exit 1
fi

mkdir -p "$stateDir" || exit 1

# Stop the previous wallpaper process
if [ -r "$pidFile" ]; then
    IFS= read -r oldPid < "$pidFile"

    if [ "$oldPid" -gt 1 ] 2>/dev/null; then
        process=$(ps -p "$oldPid" -o comm= 2>/dev/null)

        if [ "${process##*/}" = "swaybg" ]; then
            kill "$oldPid" 2>/dev/null
        fi
    fi
fi

# Start and remember the new wallpaper
swaybg -i "$wallpaper" -m fill </dev/null &
printf '%s\n' "$!" > "$pidFile"
printf '%s\n' "$wallpaper" > "$stateFile"
