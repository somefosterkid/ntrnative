/* CapsuleManager_LoadThrownMonAnim: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "generated/pokemon_data_params.h"
#include "pokemon.h"
#include "struct_defs/pokemon.h"

#include "../notwin/ov62_0223021C.h"

u8 GetMonNature(Pokemon *mon);

s32 sub_02007314(s32, s32);
s32 sub_02069038(s32, s32, u16, s32, s32, s32, s32);

void CapsuleManager_LoadThrownMonAnim(UnkStruct_ov62_0223021C *arg0) {
    u32 temp_r4;
    u8 temp_r6;

    temp_r4 = Pokemon_GetValue(arg0->unk_428, MON_DATA_SPECIES, NULL);
    temp_r6 = GetMonNature(arg0->unk_428);
    sub_02007314(arg0->unk_1A8, 1);
    sub_02069038(arg0->unk_25C, arg0->unk_1A8, (u16) temp_r4, 2, (s32) temp_r6, 0, 0);
}
