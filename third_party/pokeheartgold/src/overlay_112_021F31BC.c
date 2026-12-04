#include "global.h"
#include "overlay_112_sprite_app.h"
#include "math_util.h"
#include "party.h"
#include "player_data.h"
#include "pokemon_types_def.h"
#include "save.h"
#include "save_trainer_house.h"

s32 ov112_021F31BC(Ov112Record *arg0);

void ov112_021F336C(TrainerHouseTrainer *param_1, SaveData *param_2);
void ov112_021F33D8(TrainerHouseMon *param_1, Party *param_2);
void ov112_021F3244(SaveData *param_1, TrainerHouseSet *param_2);

s32 ov112_021F31BC(Ov112Record *arg0) {
    s32 i;

    for (i = 0; i < 24; i++) {
        if (arg0[i].kind == 0x1D) {
            return 1;
        }
    }
    return 0;
}

s32 ov112_021F31D8(Ov112Record *arg0);

s32 ov112_021F31D8(Ov112Record *arg0) {
    s32 i;

    for (i = 0; i < 24; i++) {
        Ov112Record *rec = &arg0[i];
        u8 kind = rec->kind;

        if (kind != 0) {
            if (kind >= 0x1E) {
                return 1;
            }
            if (rec->speciesA == 0) {
                return 1;
            }
            if ((u16)(rec->unk_8 + 0xFFF9) <= 1 && (rec->speciesA > 0x1ED || rec->speciesB > 0x1ED)) {
                return 1;
            }
            if (rec->page >= 8) {
                return 1;
            }
        }
    }
    return 0;
}

void ov112_021F3244(SaveData *param_1, TrainerHouseSet *param_2) {
    u16 uVar1;
    Party *pPVar2;

    Save_PlayerData_GetProfile(param_1);
    pPVar2 = SaveArray_Party_Get(param_1);
    MIi_CpuClearFast(0, param_2, 500);
    TrainerHouseSet_SetZero(param_2);
    ov112_021F336C(&param_2->trainer, param_1);
    ov112_021F33D8(param_2->party, pPVar2);
    uVar1 = GF_CalcCRC16(param_2, 0x1f2);
    param_2[1].party[1].moves[3] = uVar1;
    return;
}
