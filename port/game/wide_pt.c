/* Platinum's widescreen hooks (docs/widescreen.md "Platinum"): pokeplatinum-widescreen.patch calls these where the game decides. */
void SIM_SetWideSideBg(unsigned m); /* libntr (sim_main.cpp): the BGs of the top screen the wide sides continue from the edge columns */

/* the battle's background is BG3 of engine A (battle_main.c, a 512 x 256 tilemap showing 256 columns): its streaks go on past the
 * DS's columns into Widescreen's sides while the battle's BGs are up */
void PortWide_BattleBg(int on) { SIM_SetWideSideBg(on ? 8u : 0u); }
