#!/bin/bash
# Installs all four Falk Instruments plugins (VST3 + AU) for the current user. No admin rights needed.
cd "$(dirname "$0")" || exit 1
VST3="${HOME:?}/Library/Audio/Plug-Ins/VST3"
AU="${HOME:?}/Library/Audio/Plug-Ins/Components"
mkdir -p "$VST3" "$AU"
echo "Falk Instruments - installing all four plugins"
echo ""
failed=0
for n in AD-6 SH-812 mdl4 LS-40; do
    if [ ! -d "Plugins/$n.vst3" ] || [ ! -d "Plugins/$n.component" ]; then
        echo "  $n: NOT FOUND. Unzip the whole archive first."; failed=1; continue
    fi
    rm -rf "${VST3:?}/${n:?}.vst3" "${AU:?}/${n:?}.component"
    if cp -R "Plugins/$n.vst3" "$VST3/" && cp -R "Plugins/$n.component" "$AU/"; then
        xattr -dr com.apple.quarantine "$VST3/$n.vst3" "$AU/$n.component" 2>/dev/null
        echo "  $n: installed"
    else
        echo "  $n: FAILED"; failed=1
    fi
done
killall -9 AudioComponentRegistrar 2>/dev/null
echo ""
if [ $failed = 0 ]; then
    echo "Done! Restart your DAW."
    echo "Ableton Live: Browser > Plug-Ins > VST3 > Falk Instruments."
    echo "Missing? Settings > Plug-Ins, hold Option and click Rescan."
else
    echo "Something went wrong, see above."
fi
echo ""
read -n 1 -s -r -p "Press any key to close."
