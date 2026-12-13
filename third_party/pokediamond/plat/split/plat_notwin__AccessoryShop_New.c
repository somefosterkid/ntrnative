/* AccessoryShop_New: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bag.h"
#include "constants/narc.h"
#include "heap.h"
#include "message.h"
#include "savedata.h"
#include "struct_defs/fashion_case.h"
#include "unk_020298BC.h"

#include "../notwin/ov06_0224D70C.h"

s32 AccessoryShop_InitSpriteList(void *);
s32 AccessoryShop_LoadGraphics(void *);
s32 AccessoryShop_LoadOptions(void *);
Bag *Save_Bag_Get(SaveData *saveData);

void *AccessoryShop_New(u32 arg0, SaveData *arg1, s32 arg2) {
    UnkStruct_AccessoryShop_New *temp_r0;

    temp_r0 = Heap_Alloc(arg0, 0x304U);
    memset(temp_r0, 0, 0x304U);
    temp_r0->unk_18 = arg0;
    temp_r0->unk_14 = arg2;
    temp_r0->unk_08 = arg1;
    temp_r0->unk_0C = ImageClips_GetFashionCase(SaveData_GetImageClips(arg1));
    temp_r0->unk_10 = Save_Bag_Get(arg1);
    temp_r0->unk_148 = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0x204U, temp_r0->unk_18);
    AccessoryShop_LoadOptions(temp_r0);
    AccessoryShop_LoadGraphics(temp_r0);
    AccessoryShop_InitSpriteList(temp_r0);
    return temp_r0;
}
