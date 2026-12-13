/* BattleSystem_GetPokemonSpriteDataByIndex: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

s32 BattleSystem_GetPokemonSpriteDataByIndex(s32 arg0, s32 arg1) {
    return arg0 + 0x1CC + (arg1 * 0x10);
}
