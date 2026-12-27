#!/usr/bin/env bash
# ctrQuake.elf -> ctrQuake.cia with the HOME menu banner and icon in this folder.
# Needs smdhtool (devkitPro 3dstools) and makerom (github.com/3DSGuy/Project_CTR); MAKEROM=<path> if it is not on the PATH.
set -euo pipefail
cd "$(dirname "$0")/.."
smdh=$(mktemp); trap 'rm -f "$smdh"' EXIT
smdhtool --create "ctrQuake" "Quake" "MasterFeizz" cia/icon.png "$smdh"
"${MAKEROM:-makerom}" -f cia -o ctrQuake.cia -elf ctrQuake.elf -rsf cia/ctrquake.rsf -icon "$smdh" -banner cia/banner.bnr -exefslogo -target t
perl cia/check.pl ctrQuake.cia cia/banner.bnr "$smdh" 000400000F7E0400
