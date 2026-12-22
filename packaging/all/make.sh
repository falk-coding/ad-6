#!/bin/bash
# Lägger ihop alla fyra till en fil per system.
# Kör: make.sh <mapp med ad-6-mac.zip, ad-6-windows.zip, sh-812-mac.zip ...> <ny utmapp> "AD-6 1.2.0, SH-812 2.3.0, ..."
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"; in="$(cd "$1" && pwd)"; mkdir "$2"; out="$(cd "$2" && pwd)"; versions="$3"
for os in mac windows; do
    top="Falk Instruments - $os"; w="$out/work-$os"; mkdir -p "$w/$top/Plugins"
    for s in ad-6 sh-812 mdl4 ls-40; do
        mkdir "$w/$s"; unzip -q "$in/$s-$os.zip" -d "$w/$s"
        find "$w/$s" -name __MACOSX -prune -o \( -name '*.vst3' -o -name '*.component' \) -type d -print -prune | while read -r p; do cp -R "$p" "$w/$top/Plugins/"; done
    done
    want=4; script="Install All.bat"
    if [ $os = mac ]; then want=8; script="Install All.command"; fi
    n=$(ls "$w/$top/Plugins" | wc -l)
    if [ "$n" != $want ]; then echo "FEL: $n plugins i $os, skulle vara $want"; exit 1; fi
    cp "$here/$script" "$w/$top/"
    sed "s/@VERSIONS@/$versions/" "$here/README-$os.txt" > "$w/$top/READ ME FIRST.txt"
    if [ $os = windows ]; then sed -i 's/$/\r/' "$w/$top/READ ME FIRST.txt"; fi
    (cd "$w" && zip -qry -9 "$out/falk-instruments-$os.zip" "$top")
done
ls -l "$out"
