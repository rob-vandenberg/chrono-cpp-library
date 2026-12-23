#!/bin/bash
# --- Version ------------------------------------------------------------
# under_kwin.sh 6.0.82
# --- Version history ----------------------------------------------------
# v6.0.82: Initial release: a real KWin on a closed screen for the tests of the title bars (D-075)
#
# under_kwin.sh x11|wayland <program> [arguments]: runs the program on a closed screen of its own with a real KWin, never on the desktop.
# Wayland: KWin on a virtual screen. X11: an X server inside that, with the X11 KWin as its window manager. 77: KWin isn't here.
set -u
kind=$1
shift
for each in kwin_wayland dbus-run-session $([ "$kind" = x11 ] && echo kwin_x11 Xwayland xprop); do
    command -v "$each" > /dev/null || { echo "$each is not installed"; exit 77; }
done
work=$(mktemp -d)
# A service of the desktop can have a folder mounted in there.
trap 'mountpoint -q "$work/run/doc" && fusermount3 -u "$work/run/doc"; rm -rf "$work"' EXIT
mkdir -p "$work/home/.config" "$work/run"
chmod 700 "$work/run"
# The title bar has a larger font than the programs, as on many desktops: a title must fit in that one.
printf '[WM]\nactiveFont=Noto Sans,12,-1,5,400,0,0,0,0,0,0,0,0,0,0,1\n' > "$work/home/.config/kdeglobals"
# The program writes to 5: what the desktop's services write, and how long they stay, is not this test's.
cat > "$work/inner.sh" <<'INNER'
until_there() { for _ in $(seq 100); do [ -e "$1" ] && return; sleep 0.1; done; { echo "$1 did not come"; cat "$WORK"/*.log; } >&5; exit 1; }
until_kwin() { for _ in $(seq 100); do gdbus call --session -d org.kde.KWin -o /Scripting -m org.freedesktop.DBus.Peer.Ping > /dev/null 2>&1 && return; sleep 0.1; done; }
if [ "${IN_X11:-}" = yes ]; then
    env -u KWIN_COMPOSE kwin_x11 --no-kactivities > "$WORK/x11.log" 2>&1 &
    manager=$!
    until_kwin
    "$@" >&5 2>&1 5>&-
    result=$?
    kill $manager
    exit $result
fi
kwin_wayland --virtual --no-lockscreen --width 1920 --height 1080 -s chrono-test > "$WORK/wayland.log" 2>&1 &
screen=$!
until_there "$XDG_RUNTIME_DIR/chrono-test"
if [ "$KIND" = x11 ]; then
    # A number that no desktop uses.
    display=77
    while [ -e /tmp/.X11-unix/X$display ] || [ -e /tmp/.X$display-lock ]; do display=$((display + 1)); done
    WAYLAND_DISPLAY=chrono-test Xwayland :$display -geometry 1920x1080 -ac > "$WORK/server.log" 2>&1 &
    server=$!
    until_there /tmp/.X11-unix/X$display
    # A bus of its own: the other KWin has the name on the first one.
    IN_X11=yes DISPLAY=:$display QT_QPA_PLATFORM=xcb dbus-run-session bash "$WORK/inner.sh" "$@"
    result=$?
    kill $server
else
    until_kwin
    WAYLAND_DISPLAY=chrono-test QT_QPA_PLATFORM=wayland "$@" >&5 2>&1 5>&-
    result=$?
fi
kill $screen
exit $result
INNER
env -i HOME="$work/home" XDG_RUNTIME_DIR="$work/run" PATH="$PATH" LANG=C.UTF-8 XDG_CURRENT_DESKTOP=KDE KDE_FULL_SESSION=true KDE_SESSION_VERSION=6 KIND="$kind" WORK="$work" PICTURES="${PICTURES:-}" \
    KWIN_WAYLAND_NO_PERMISSION_CHECKS=1 KWIN_SCREENSHOT_NO_PERMISSION_CHECKS=1 KWIN_COMPOSE="${KWIN_COMPOSE:-Q}" \
    dbus-run-session bash "$work/inner.sh" "$@" 5>&1 > "$work/services.log" 2>&1
