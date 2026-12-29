#!/bin/sh
name=org.freedesktop.portal.Desktop
object=/org/freedesktop/portal/desktop

given() {
  printf '%s' "$portal" | sed -n "s/.*'$1': <uint32 \([0-9]*\)>.*/\1/p"
}

setting() {
  gsettings get "org.gnome.desktop.$1" "$2"
}

tell() {
  portal=$(gdbus call --session --dest "$name" --object-path "$object" \
    --method org.freedesktop.portal.Settings.ReadAll \
    "['org.freedesktop.appearance']")
  scheme=$(given color-scheme)
  if [ -z "$scheme" ]; then
    case "$(setting interface color-scheme)" in *dark*) scheme=1 ;; esac
  fi
  motion=$(given reduced-motion)
  if [ "$motion" != 1 ]; then
    [ "$(setting interface enable-animations)" = false ] && motion=1
  fi
  panels=$(given contrast)
  if [ "$panels" != 1 ]; then
    [ "$(setting a11y.interface high-contrast)" = true ] && panels=1
  fi
  [ "$scheme" = 1 ] && echo scheme dark || echo scheme light
  [ "$motion" = 1 ] && echo motion still || echo motion moving
  [ "$panels" = 1 ] && echo panels solid || echo panels clear
}

tell
if [ -n "$portal" ]; then
  gdbus monitor --session --dest "$name" --object-path "$object" &
  heard=$!
else
  gsettings monitor org.gnome.desktop.interface &
  heard=$!
  gsettings monitor org.gnome.desktop.a11y.interface &
  heard="$heard $!"
fi
while read -r line; do tell; done
kill $heard
