#!/bin/bash
# .exe ni Wine ichida ochadi, Enter bosib poygani boshlaydi va rasmga oladi.
# O'yin ochilmasa, yopilib qolsa yoki oyna bo'sh bo'lsa, xato bilan tugaydi.
set -eu
exe=$(realpath "$1")
export DISPLAY=:9 WINEDEBUG=-all WINEPREFIX="$HOME/wine-sinov" LIBGL_ALWAYS_SOFTWARE=1

Xvfb :9 -screen 0 1280x720x24 +extension GLX >/dev/null 2>&1 &
sleep 2
timeout 120 wineboot -i >/dev/null 2>&1 || true
wine explorer /desktop=sinov,1280x720 "$exe" >/dev/null 2>&1 &

shot() {
    import -window root "$1"
    echo "$1: $(identify -format %k "$1") xil rang"
}
sleep 12
shot menyu.png
xdotool key --delay 100 Return
sleep 5
xdotool keydown w
sleep 1.5
shot poyga.png
xdotool keyup w

pgrep -f MoshinaPoyga.exe >/dev/null || { echo "O'yin yopilib qolgan"; exit 1; }
for f in menyu.png poyga.png; do
    [ "$(identify -format %k "$f")" -gt 20 ] || { echo "$f bo'sh: o'yin chizilmadi"; exit 1; }
done
if [ "$(compare -metric AE menyu.png poyga.png null: 2>&1 | cut -d. -f1 | cut -d' ' -f1)" = 0 ]; then
    echo "Enter bosilgandan keyin hech narsa o'zgarmadi"
    exit 1
fi
echo "O'yin ochildi va poyga boshlandi"
