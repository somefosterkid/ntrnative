/* sub_0203800C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "game_options.h"
#include "game_records.h"
#include "heap.h"
#include "party.h"
#include "save_player.h"
#include "savedata.h"
#include "struct_defs/dress_up_photo.h"
#include "struct_defs/fashion_case.h"
#include "struct_defs/image_clips.h"
#include "struct_defs/pokemon.h"
#include "trainer_info.h"
#include "unk_020298BC.h"

#include "../notwin/sub_0203800C.h"

struct Options *Save_PlayerData_GetOptionsAddr(SaveData *saveData);
Party *SaveArray_Party_Get(SaveData *saveData);

void *sub_0203800C(u32 arg0, SaveData *arg1, s32 arg2, s32 arg3, s32 arg4) {
    ImageClips *sp0;
    DressUpPhoto *temp_r7;
    FashionCase *temp_r0_3;
    ImageClips *temp_r0_2;
    UnkStruct_sub_0203800C *temp_r0;

    temp_r0 = Heap_Alloc(arg0, 0x20U);
    memset(temp_r0, 0, 0x20U);
    temp_r0->unk_00 = Party_GetPokemonBySlotIndex(SaveArray_Party_Get(arg1), arg2);
    temp_r0_2 = SaveData_GetImageClips(arg1);
    sp0 = temp_r0_2;
    temp_r7 = ImageClips_GetDressUpPhoto(temp_r0_2, 0);
    temp_r0_3 = ImageClips_GetFashionCase(temp_r0_2);
    temp_r0->unk_04 = temp_r7;
    temp_r0->unk_08 = temp_r0_3;
    temp_r0->unk_0C = Save_PlayerData_GetOptionsAddr(arg1);
    temp_r0->unk_10 = SaveData_GetGameRecords(arg1);
    temp_r0->unk_14 = SaveData_GetTrainerInfo(arg1);
    temp_r0->unk_18 = arg3;
    temp_r0->unk_1C = arg4;
    return temp_r0;
}
