/* ov09_02217750: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "list_menu.h"
#include "string_list.h"

#include "../notwin/ov09_02217750.h"

s32 ov11_0225D3EC(s32, s32, s32, s32, s32, s32, s32);

void ov09_02217750(UnkStruct_ov09_02217750 *arg0) {
    s32 temp_r0;

    temp_r0 = BattleSystem_GetSpriteSystem(arg0->unk_00->unk_08);
    ov11_0225D3EC(temp_r0, arg0->unk_1FB4, arg0->unk_1E8, 0xB018, 0xB00C, 0xB00C, 0xB00C);
    SetBattleSubMenuCursorSprites(arg0->unk_2088, CursorRenderer_New(temp_r0, arg0->unk_1FB4, arg0->unk_00->unk_0C, 0xB018, 0xB00C, 0xB00C, 0xB00C, 0, 1));
}
