/* BtlCmd_CheckBlackOut: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#define BattleSystem_GetBattleType BattleSystem_GetBattleType__hdr
#define BattleSystem_GetBattlerData BattleSystem_GetBattlerData__hdr
#define BattleSystem_GetParty BattleSystem_GetParty__hdr
#include "battle/battle_system.h"
#include "party.h"
#include "struct_defs/pokemon.h"
#include "dp_mon_data.h"
#undef BattleSystem_GetBattleType
#undef BattleSystem_GetBattlerData
#undef BattleSystem_GetParty

u32 BattleSystem_GetBattleType(void *);
Party *BattleSystem_GetParty(void *, s32);
s32 ov11_022302BC(void *, s32);
Pokemon *Party_GetMonByIndex(Party *, s32);
s32 Party_GetCount(Party *);
s32 BattleScript_Battler(void *, void *, s32);
void *BattleSystem_GetBattlerData(void *, s32);
s32 ov11_0223A404(void *);
s32 ov11_0223A424(void *, s32);
u32 GetMonData(Pokemon *mon, enum PokemonDataParam param, void *dest);

s32 BtlCmd_CheckBlackOut(void *battleSys, void *battleCtx) {
    s32 inBattler;
    s32 jumpIfWhiteOut;
    s32 battler;
    s32 i;
    s32 aliveMons = 0;
    u32 battleType;
    Pokemon *mon;
    void *battlerData;

    ov11_0223A424(battleCtx, 1);

    inBattler = ov11_0223A404(battleCtx);
    jumpIfWhiteOut = ov11_0223A404(battleCtx);
    battleType = BattleSystem_GetBattleType(battleSys);
    battler = BattleScript_Battler(battleSys, battleCtx, inBattler);

    if ((battleType & 8) || ((battleType & 0x10) && BattleSystem_GetBattlerSide(battleSys, battler))) {
        Party *party1 = BattleSystem_GetParty(battleSys, battler);
        Party *party2 = BattleSystem_GetParty(battleSys, ov11_022302BC(battleSys, battler));
        battlerData = BattleSystem_GetBattlerData(battleSys, battler);

        for (i = 0; i < Party_GetCount(party1); i++) {
            mon = Party_GetMonByIndex(party1, i);

            if (GetMonData(mon, MON_DATA_SPECIES_OR_EGG, NULL) != 0
                && GetMonData(mon, MON_DATA_SPECIES_OR_EGG, NULL) != 0x1EE) {
                aliveMons += GetMonData(mon, MON_DATA_HP, NULL);
            }
        }

        if (!(battleType == 0x4B || battleType == 0xCB || battleType == 0x4A) || BattleSystem_GetBattlerSide(battleSys, battler) != 0) {
            for (i = 0; i < Party_GetCount(party2); i++) {
                mon = Party_GetMonByIndex(party2, i);

                if (GetMonData(mon, MON_DATA_SPECIES_OR_EGG, NULL) != 0
                    && GetMonData(mon, MON_DATA_SPECIES_OR_EGG, NULL) != 0x1EE) {
                    aliveMons += GetMonData(mon, MON_DATA_HP, NULL);
                }
            }
        }

        if (aliveMons == 0) {
            ov11_0223A424(battleCtx, jumpIfWhiteOut);
        }
    } else {
        Party *party = BattleSystem_GetParty(battleSys, battler);
        battlerData = BattleSystem_GetBattlerData(battleSys, battler);

        for (i = 0; i < Party_GetCount(party); i++) {
            mon = Party_GetMonByIndex(party, i);

            if (GetMonData(mon, MON_DATA_SPECIES_OR_EGG, NULL) != 0
                && GetMonData(mon, MON_DATA_SPECIES_OR_EGG, NULL) != 0x1EE) {
                aliveMons += GetMonData(mon, MON_DATA_HP, NULL);
            }
        }

        if (aliveMons == 0) {
            ov11_0223A424(battleCtx, jumpIfWhiteOut);
        }
    }
    return 0;
}
