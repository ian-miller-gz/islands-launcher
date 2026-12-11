#!/bin/sh
asked=$(gdbus call --session --dest org.freedesktop.portal.Desktop \
  --object-path /org/freedesktop/portal/desktop \
  --method org.freedesktop.portal.Settings.Read \
  org.freedesktop.appearance color-scheme 2>/dev/null)
case "$asked" in
*'uint32 1'*) echo scheme dark ;;
*uint32*) echo scheme light ;;
*)
  case "$(gsettings get org.gnome.desktop.interface color-scheme 2>/dev/null)" in
  *dark*) echo scheme dark ;;
  *) echo scheme light ;;
  esac
  ;;
esac
