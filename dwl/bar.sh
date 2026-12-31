#!/usr/bin/env bash

# Variables
# Color Palette (Tokyo Night)
background="1a1b26"
backgroundDark="16161e"
highlight="292e42"
terminalBlack="414868"
foreground="c0caf5"
foregroundDark="a9b1d6"
comment="565f89"
red="f7768e"
orange="ff9e64"
yellow="e0af68"
green="9ece6a"
teal="73daca"
cyan="7dcfff"
blue="7aa2f7"
blueBright="2ac3de"
purple="bb9af7"
gray="444b6a"
white="$foregroundDark"

# Module Colors
clockColor="$cyan"

batteryColor="$cyan"
batteryChargingColor="$cyan"
batteryHighColor="$green"
batteryMedColor="$yellow"
batteryLowColor="$red"

memoryColor="$cyan"
memoryHighColor="$red"
memoryMedColor="$yellow"
memoryLowColor="$green"

# Module Formats
clock=""
clockFormat="%(%H:%M:%S)T"

battery=""
batteryMedPercent=30
batteryLowPercent=15
batteryHighSuffix="% 󰁹"
batteryMedSuffix="% 󰁼"
batteryLowSuffix="% 󰁺"
batteryChargingSuffix="% 󰂄"

memory=""
memoryHighPercent=60
memoryMedPercent=30
memorySuffix="% 󰍛 "

separator=" │ "
titleFormat=""
moduleFormat=""

# Functions
updateBar() {
    titleFormat="^fg($clockColor)$clock^fg()"

    moduleFormat="^fg($batteryColor)$battery"
    moduleFormat+="^fg($white)$separator"
    moduleFormat+="^fg($memoryColor)$memory"
    moduleFormat+="^fg()"

    dwlb -title all "$titleFormat"
    dwlb -status all "$moduleFormat"
}

getClock() {
    printf -v clock "$clockFormat" -1
}

getBattery() {
    battery=""
    local device capacity

    # Trick to grab the first battery values
    for device in /sys/class/power_supply/BAT*; do
        # See if file exists and have permissions to read it
        # If not try the next until no more left then just exit
        [[ -r "$device/capacity" ]] || continue

        # Read capacity
        capacity=$(<"$device/capacity")
        battery="$capacity"

        # Format based on a few simple conditions
        if [[ $(<"$device/status") == "Charging" ]]; then
            batteryColor="$batteryChargingColor"
            battery+="$batteryChargingSuffix"
        elif (( capacity <= batteryLowPercent )); then
            batteryColor="$batteryLowColor"
            battery+="$batteryLowSuffix"
        elif (( capacity <= batteryMedPercent )); then
            batteryColor="$batteryMedColor"
            battery+="$batteryMedSuffix"
        else
            batteryColor="$batteryHighColor"
            battery+="$batteryHighSuffix"
        fi

        break
    done
}

getMemory() {
    local key val total available memoryPct

    memory="$memoryPrefix"

    while read -r key val _; do
        case $key in
            MemTotal:) total=$val ;;
            MemAvailable:) available=$val; break ;;
        esac
    done < /proc/meminfo

    if [[ -z "$total" || -z "$available" ]] || (( total == 0 )); then
        memory="${memoryPrefix}N/A"
        memoryColor="$comment"
        return
    fi

    memoryPct=$(( (total - available) * 100 / total ))
    memory+="$memoryPct"

    if (( memoryPct >= memoryHighPercent )); then
        memoryColor="$memoryHighColor"
    elif (( memoryPct >= memoryMedPercent )); then
        memoryColor="$memoryMedColor"
    else
        memoryColor="$memoryLowColor"
    fi

    memory+="$memorySuffix"
}



# Actually starting to do shit now

# Keep dwl status pipe for no ipc
exec 3<&0

dwlb \
    -no-ipc \
    -no-bottom \
    -no-hidden \
    -hide-vacant-tags \
    -status-commands \
    -center-title \
    -custom-title \
    -font "JetBrainsMono Nerd Font:style=Bold:pixelsize=16" \
    -vertical-padding 4 \
    -active-fg-color "$background" \
    -active-bg-color "$purple" \
    -occupied-fg-color "$cyan" \
    -occupied-bg-color "$background" \
    -inactive-fg-color "$white" \
    -inactive-bg-color "$background" \
    -urgent-fg-color "$background" \
    -urgent-bg-color "$red" \
    -no-active-color-title \
    -middle-bg-color "$background" \
    -middle-bg-color-selected "$background" \
    <&3 3<&- &

bar_pid=$!
exec 3<&-

trap 'kill "$bar_pid" 2>/dev/null; wait "$bar_pid" 2>/dev/null' EXIT
trap 'exit 0' TERM INT HUP

sleep 1

# Update bar while it is still alive
while kill -0 "$bar_pid" 2>/dev/null; do
    getClock
    getBattery
    getMemory

    updateBar

    sleep 1
done
