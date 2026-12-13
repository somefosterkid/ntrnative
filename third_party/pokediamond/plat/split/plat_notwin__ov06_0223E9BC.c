/* ov06_0223E9BC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/capsule_menu/main.h"
#include "generated/moves.h"
#include "string_template.h"

#include "../notwin/ov06_0223D9E8.h"
#include "dpcall/BufferDecorationName.h"

void ov06_0223E9BC(UnkStruct_ov06_0223E9BC *arg0, u32 arg1, u32 arg2) {
    u8 temp_r0;

    temp_r0 = arg0->unk_241;
    if (temp_r0 == 0) {
        StringTemplate_SetItemName(arg0->unk_8C, arg2, arg1);
        return;
    }
    if (temp_r0 == 1) {
        BufferDecorationName(arg0->unk_8C, arg2, (enum Move) arg1);
        return;
    }
    StringTemplate_SetBallSealName(arg0->unk_8C, arg2, CapsuleMenu_GetSealNameIndex((u8) arg1));
}
