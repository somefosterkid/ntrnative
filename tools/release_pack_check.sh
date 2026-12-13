#!/bin/bash
# release_pack_check.sh KIND ARCHIVE ROMDIR [WORKDIR]   (KIND linux|windows)
# The checks a release package must pass, run on the PACKED file (a zip or tar.gz), so the exe that ships is the one tested:
#   linux:  the highest GLIBC_ and GLIBCXX_ version the exe needs is <= 2.39 / 3.4.32 (Ubuntu 24.04's libraries; an exe built on a newer
#           host needs glibc 2.43 and does not start on 24.04: v0.2.3 to v0.2.5)
#   both:   each of the 9 games started by its code (BWPORT_GAME) from the unpacked package, hidden, to its first SCREEN line, which must
#           name that game (the Windows exe of v0.2.6 and v0.2.7 said "this build has no game IPGE" for SoulSilver and ran Black)
# ROMDIR holds baserom_{b,w,b2,w2,plat,hg,ss,d,p}_us.nds. Prints one CHECK line per check, exits 0 when all passed. WORKDIR (default: a new
# temporary directory) must not exist; it is removed at the end. Windows: the exe runs through WSL interop and ends by BWPORT_EXIT_FRAME.
# Source it with RELEASE_PACK_CHECK_LIB=1 for the version compare alone (tools/release_pack_check_tests.py).
vle() { [ "$(printf '%s\n%s\n' "$1" "$2" | sort -V | tail -n 1)" = "$2" ]; }   # $1 <= $2 as dotted versions
[ -n "${RELEASE_PACK_CHECK_LIB:-}" ] && return 0 2> /dev/null
set -u
KIND=${1:?kind}; ARC=$(readlink -f "${2:?archive}"); ROMS=${3:?romdir}; W=${4:-$(mktemp -u "${TMPDIR:-/tmp}/packcheck.XXXXXX")}
[ -e "$W" ] && { echo "release_pack_check: $W exists"; exit 2; }
mkdir -p "$W"; fail=0
chk() { if [ "$2" = 0 ]; then echo "CHECK $1 PASS${3:+ ($3)}"; else echo "CHECK $1 FAIL${3:+ ($3)}"; fail=$((fail + 1)); fi; }
case $KIND in
 linux) tar -xzf "$ARC" -C "$W"; EXE=$(ls "$W"/*/bwport 2> /dev/null | head -n 1);;
 windows) unzip -q -o "$ARC" -d "$W"; EXE=$(find "$W" -name bwport.exe | head -n 1);;
 *) echo "release_pack_check: kind $KIND"; rm -rf "$W"; exit 2;;
esac
[ -n "$EXE" ] || { chk $KIND-pack-has-exe 1; rm -rf "$W"; exit 1; }
D=$(dirname "$EXE")
if [ $KIND = linux ]; then
    gl=$(objdump -T "$EXE" 2> /dev/null | grep -o 'GLIBC_[0-9.]*' | sed 's/GLIBC_//' | sort -V | tail -n 1)
    cx=$(objdump -T "$EXE" 2> /dev/null | grep -o 'GLIBCXX_[0-9.]*' | sed 's/GLIBCXX_//' | sort -V | tail -n 1)
    ok=1; [ -n "$gl" ] && vle "$gl" 2.39 && ok=0; chk linux-glibc-max $ok "needs GLIBC_${gl:--}, limit 2.39"
    ok=1; { [ -z "$cx" ] || vle "$cx" 3.4.32; } && ok=0; chk linux-glibcxx-max $ok "needs GLIBCXX_${cx:--}, limit 3.4.32"
fi
for row in IRBO:b:b IRAO:w:w IREO:b2:b2 IRDO:w2:w2 CPUE:plat:pt IPKE:hg:hg IPGE:ss:ss ADAE:d:dp APAE:p:pe; do   # code:ROM tag:SCREEN game name
    IFS=: read -r code tag gname <<< "$row"; rom=$ROMS/baserom_${tag}_us.nds
    [ -f "$rom" ] || { chk $KIND-start-$tag 1 "no ROM $rom"; continue; }
    log=$W/run_$tag.log; rm -f "$log"; cp "$rom" "$D/baserom_${tag}_us.nds"
    for try in 1 2; do   # (a second try: the WSL interop sometimes drops a start)
        if [ $KIND = linux ]; then
            ( cd "$D" && BWPORT_GAME=$code BWPORT_ROM=$D/baserom_${tag}_us.nds BWPORT_HIDDEN=1 BWPORT_EXIT_FRAME=400 BWPORT_VOLUME=0 \
                SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=${PACKCHECK_VIDEO:-dummy} timeout 100 ./bwport > /dev/null 2> "$log" ) &
        else
            ( cd "$D" && export BWPORT_EXIT_FRAME=400 BWPORT_GAME=$code BWPORT_ROM=$(wslpath -w "$D/baserom_${tag}_us.nds") BWPORT_HIDDEN=1 \
                BWPORT_VOLUME=0 SDL_AUDIODRIVER=dummy WSLENV=BWPORT_EXIT_FRAME:BWPORT_GAME:BWPORT_ROM:BWPORT_HIDDEN:BWPORT_VOLUME:SDL_AUDIODRIVER \
                && timeout 100 ./bwport.exe > /dev/null 2> "$log" ) &
        fi
        wait $!; grep -q "^SCREEN .*game=\|has no game\|not found" "$log" 2> /dev/null && break
    done
    rm -f "$D/baserom_${tag}_us.nds"
    got=$(grep -m1 "^SCREEN .*game=" "$log" 2> /dev/null); g=$(echo "$got" | grep -o 'game=[a-z0-9]*' | head -n 1); [ "$g" = "game=$gname" ]
    chk $KIND-start-$tag $? "$code: ${g:-no SCREEN line}; $(grep -m1 'has no game\|not found\|no extracted' "$log" 2> /dev/null | cut -c1-70)"
done
rm -rf "$W"; [ $fail = 0 ]
