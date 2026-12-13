#include <nitro.h>

#include "overworld_anim_manager.h"

typedef struct UnkStruct_ov05_021E4DB4 {
    u8 unk_00[0x24];
    OverworldAnimManagerList *animManList;
} UnkStruct_ov05_021E4DB4;

void ov05_021E4DB4(UnkStruct_ov05_021E4DB4 *param0)
{
    if (param0->animManList != NULL) {
        OverworldAnimManagerList_Render(param0->animManList);
    }
}
