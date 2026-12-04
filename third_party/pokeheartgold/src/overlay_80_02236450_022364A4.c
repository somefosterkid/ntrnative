#include "global.h"

#include "error_handling.h"
#include "scrcmd_9.h"
#include "unk_0204A3F4.h"
#include "overlay_80_02236450.h"
#include "overlay_80_battle_tower.h"

void _s32_div_f(u16, u16);

void ov80_02229EF4(FrontierPokemonBase *, u32, u32);

u32 ov80_02236734(BattleTower *, FrontierPokemon *, u16, u32, u32, u8, u8, BOOL, u32);



BOOL ov80_022364A4(BattleTower *param_1, u16 *param_2, u8 param_3, FrontierPokemon *param_4, u8 param_5, u16 *param_6, u16 *param_7, BattleTowerPartnerData *param_8, u32 param_9);

BOOL ov80_022364A4(BattleTower *param_1, u16 *param_2, u8 param_3, FrontierPokemon *param_4, u8 param_5, u16 *param_6, u16 *param_7, BattleTowerPartnerData *param_8, u32 param_9) {
    u32 ids[4];
    u32 results[4];
    FrontierPokemonBase b;
    FrontierPokemonBase a;
    s32 i;
    u8 ivs;
    u32 seed;
    u32 id;
    s32 retries;
    BOOL flag;
    u32 n;
    u32 count;
    u16 r;
    u16 r1, r2;

    flag = FALSE;
    if (param_5 > 4) {
        GF_AssertFail();
    }
    n = param_5;
    count = 0;
    retries = 0;
    if (n != 0) {
        do {
            r = FrontierFieldSystem_0204B510(param_1);
            id = param_2[((u8)(r % param_2[1])) + 2];
            ov80_02229EF4(&a, id, ov80_02236AF0(param_1->challengeMode));
            for (i = 0; i < (s32)count; i++) {
                ov80_02229EF4(&b, ids[i], ov80_02236AF0(param_1->challengeMode));
                if (b.species == a.species) {
                    break;
                }
            }
            if (i != count) {
                continue;
            }
            if (param_6 != NULL) {
                for (i = 0; i < (s32)n; i++) {
                    if (a.species == param_6[i]) {
                        break;
                    }
                }
                if (i != n) {
                    continue;
                }
            }
            if (retries < 50) {
                for (i = 0; i < (s32)count; i++) {
                    ov80_02229EF4(&b, ids[i], ov80_02236AF0(param_1->challengeMode));
                    if (b.item != 0 && b.item == a.item) {
                        break;
                    }
                }
                if (i != count) {
                    retries++;
                    continue;
                }
                if (param_7 != NULL) {
                    for (i = 0; i < (s32)n; i++) {
                        if (a.item == param_7[i] && param_7[i] != 0) {
                            break;
                        }
                    }
                    if (i != n) {
                        retries++;
                        continue;
                    }
                }
            }
            ids[count] = id;
            count++;
        } while (count != n);
    }
    ivs = GetFrontierTrainerIVs(param_3);
    r1 = FrontierFieldSystem_0204B510(param_1);
    r2 = FrontierFieldSystem_0204B510(param_1);
    seed = r1 | (r2 << 16);
    if (retries >= 50) {
        flag = TRUE;
    }
    for (i = 0; i < (s32)count; i++) {
        results[i] = ov80_02236734(param_1, &param_4[i], (u16)ids[i], seed, 0, ivs, (u8)i, flag, param_9);
    }
    if (param_8 == NULL) {
        return flag;
    }
    param_8->otID = seed;
    for (i = 0; i < 2; i++) {
        param_8->monSetIDs[i] = ids[i];
        param_8->personalities[i] = results[i];
    }
    return flag;
}
