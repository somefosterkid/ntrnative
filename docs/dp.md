# Pokemon Diamond and Pearl in the app (docs/dp.md)

Diamond (ADAE) and Pearl (APAE) are one module, `dp.o`, two games in one exe, as HeartGold and SoulSilver are (docs/hgss.md): the
version is a value the game reads, the ROMs give the overlay addresses and fill the data. The code is the Diamond/Pearl decompilation
(pret's pokediamond plus our changes), vendored in `third_party/pokediamond`; most of its C files are functions of the later games
cut into pieces, so many port patches are Platinum's or HeartGold's carried over (`tools/dp_patchmap.py`).

## Build
- Meson option `dp` (port/meson.options): on by default on Linux, Windows, Android, macOS and iOS (ld64: `tools/port_relink.py --macho`
  joins the raw and underscored link names, `tools/pokedp_cc.py` gives pragma names Apple's underscore). `-Ddp=false` leaves the module out (the launcher then has no D/P rows). `-Dgames=black` etc. narrows it too.
- Without `orig/baserom_d_us.nds` and `orig/baserom_p_us.nds` the exe is built the same (no data fill, one configure line says so);
  the two games start only when their ROMs are there. With both ROMs the build fills dp.o's data from them (`tools/port_romfill.py`).
- `tools/port_run.py` keeps D/P in its own build dir (`build/port/linux-dp`, `BWPORT_DP_BUILD` names another) and says `-Ddp=` every time.
  `BWPORT_GAME=ADAE` / `APAE` (or `port_run.py --game diamond|pearl`) starts a game.
- Android: `tools/android_package.sh` (`BWPORT_ANDROID_DP=false` leaves D/P out). Windows: `tools/port_win64.sh` (all games).
- Release gate: `tools/release_games.py` wants all nine games' launcher rows in each package (`--no-dp` / `RELEASE_GAMES_NO_DP=1` for a
  package built with `-Ddp=false`).
- macOS / iOS: `tools/mac_package.sh`, `tools/ios_package.sh`; a build dir made before D/P was on there keeps `dp=false`:
  `meson configure DIR -Ddp=true`.

## Tree
- `third_party/pokediamond`: the decomp's sources (PIN = the commit); no game text, graphics or SDK sources (`tools/dp_vendor.py`).
  `tools/dp_repin.py PACKAGE` takes a new handover package in; `tools/dp_package.py` reads its tables.
- `build/pokediamond`: the working copy with `port/subprojects/pokediamond-*.patch` applied (pointer widths, host layout, the port's
  hooks, the speed patches).
- `port/dp_*.tsv|txt`: the port's tables (symbols, statics, records, args, the units left out `dp_exclude.txt`, the undefined names
  that are known to be dead `dp_undefined_allow.txt`); `port/game/dp_online.c`, `port/game/dp_store`, `port/include_dp`.
- The meson module: port/meson.build "Diamond and Pearl": one static library per compiler flag set (`tools/pokedp_cc.py --meson`), the
  assembly-only data (`tools/pokedp_asm.py`), then the relink into `dp.o` whose only globals are `dp_bwgame` and `pe_bwgame`.

## Patch tool
Port fixes are patches over the vendored tree, never edits to it: `port/subprojects/pokediamond-*.patch`. `tools/dp_patchmap.py` maps a
Platinum or HeartGold patch onto D/P's pieces of the same function; `tools/dp_version_diffs.py` lists every difference between Diamond and
Pearl (from the two ROMs) so each is a run-time choice.

## Checks
- Tests with no ROM: `tools/dp_*_tests.py`, `tools/pokedp_*_tests.py`.
- `meson test --suite dp -C build/port/linux-dp`: `dp_dsoffsets` (no struct read at a DS offset that is another field on 64 bits),
  `dp_args` (no unit reads an argument its callee cuts), `dp_calls` (every call goes where the ROM's goes; needs the ROM),
  `dp_data` (no table of another game in dp.o: `tools/dp_data_check.py`; needs the ROMs; seconds: run it after each change that brings a
  Platinum or HeartGold file in, `meson test dp_data`).
- The link step fails on a new undefined name of dp.o that `port/dp_undefined_allow.txt` does not list.
- Play: the route files `tools/routes/dp.txt` and `pe.txt` (with `tools/route.py dp|pe`).

## Sweeps
Crash and interaction sweeps (maps, every person/sign/trigger, apps, every move and species): `tools/dp_sweep.py`, `dp_int_sweep.py`,
`dp_app_sweep.py`, `battle_sweep.py run --adapter dp`. What is known and expected (verdicts that are not faults, known crashes):
docs/dp-sweeps.md.

## Links
docs/hgss.md (the same module shape), docs/platinum.md (where most of the pieces come from), docs/dp-sweeps.md, docs/port-build.md.
