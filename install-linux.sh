#!/usr/bin/env bash
set -euo pipefail

APPIMAGE_PATH="${1:-}"

if [[ -z "$APPIMAGE_PATH" ]]; then
    if command -v zenity >/dev/null 2>&1; then
        APPIMAGE_PATH="$(zenity --file-selection --title='Select Volcano Launcher AppImage' --file-filter='AppImage (*.AppImage) | *.AppImage' 2>/dev/null || true)"
    elif command -v kdialog >/dev/null 2>&1; then
        APPIMAGE_PATH="$(kdialog --getopenfilename "$HOME/Downloads" '*.AppImage' 2>/dev/null || true)"
    else
        printf 'Usage: %s /path/to/VolcanoLauncher.AppImage\n' "$0"
        exit 1
    fi
fi

if [[ -z "$APPIMAGE_PATH" || ! -f "$APPIMAGE_PATH" ]]; then
    echo "AppImage file not found. Nothing was installed."
    exit 1
fi

APPIMAGE_PATH="$(realpath "$APPIMAGE_PATH")"
case "$APPIMAGE_PATH" in
    *.AppImage) ;;
    *) echo "Selected file does not have an .AppImage extension."; exit 1 ;;
esac

INSTALL_DIR="$HOME/.local/opt/volcano-launcher"
APP_DIR="$HOME/.local/share/applications"
DESKTOP_DIR="$(xdg-user-dir DESKTOP 2>/dev/null || true)"
if [[ -z "$DESKTOP_DIR" ]]; then DESKTOP_DIR="$HOME/Desktop"; fi
ICON_DIR="$HOME/.local/share/icons/hicolor/256x256/apps"
APP_PATH="$INSTALL_DIR/VolcanoLauncher.AppImage"
ICON_PATH="$ICON_DIR/org.volcanolauncher.VolcanoLauncher.png"

mkdir -p "$INSTALL_DIR" "$APP_DIR" "$ICON_DIR" "$DESKTOP_DIR"
install -m 0755 "$APPIMAGE_PATH" "$APP_PATH"

# Extract the bundled application icon without launching the GUI.
TMP_DIR="$(mktemp -d)"
cleanup() { rm -rf "$TMP_DIR"; }
trap cleanup EXIT
if (cd "$TMP_DIR" && "$APP_PATH" --appimage-extract .DirIcon >/dev/null 2>&1); then
    if [[ -f "$TMP_DIR/squashfs-root/.DirIcon" ]]; then
        install -m 0644 "$TMP_DIR/squashfs-root/.DirIcon" "$ICON_PATH"
    fi
fi

if [[ ! -s "$ICON_PATH" ]]; then
    ICON_URL="https://raw.githubusercontent.com/mips091/VolcanoLauncher/develop/program_info/org.volcanolauncher.VolcanoLauncher.svg"
    if command -v curl >/dev/null 2>&1; then
        curl -fsSL "$ICON_URL" -o "$HOME/.local/share/icons/org.volcanolauncher.VolcanoLauncher.svg" || true
        ICON_PATH="$HOME/.local/share/icons/org.volcanolauncher.VolcanoLauncher.svg"
    fi
fi

# Desktop Exec fields require spaces and backslashes to be escaped.
escape_desktop_path() {
    printf '%s' "$1" | sed -e 's/\\/\\\\/g' -e 's/ /\\ /g'
}
EXEC_PATH="$(escape_desktop_path "$APP_PATH")"
ICON_VALUE="$(escape_desktop_path "$ICON_PATH")"
DESKTOP_FILE="$APP_DIR/org.volcanolauncher.VolcanoLauncher.desktop"

cat > "$DESKTOP_FILE" <<EOF
[Desktop Entry]
Version=1.0
Type=Application
Name=Volcano Launcher
Comment=A Minecraft launcher, focused on performance and utility
Exec=$EXEC_PATH %U
Icon=$ICON_VALUE
Terminal=false
Categories=Game;
StartupNotify=true
EOF
chmod 0644 "$DESKTOP_FILE"

if [[ -d "$DESKTOP_DIR" ]]; then
    install -m 0755 "$DESKTOP_FILE" "$DESKTOP_DIR/Volcano Launcher.desktop"
    if command -v gio >/dev/null 2>&1; then
        gio set "$DESKTOP_DIR/Volcano Launcher.desktop" metadata::trusted true 2>/dev/null || true
    fi
fi

if command -v update-desktop-database >/dev/null 2>&1; then
    update-desktop-database "$APP_DIR" >/dev/null 2>&1 || true
fi

echo "Volcano Launcher installed."
echo "Application menu: Volcano Launcher"
if [[ -d "$DESKTOP_DIR" ]]; then
    echo "Desktop shortcut: $DESKTOP_DIR/Volcano Launcher.desktop"
else
    echo "Desktop folder was not found; the application menu entry was created."
fi
echo "You can now launch Volcano Launcher from the Applications menu or desktop."
