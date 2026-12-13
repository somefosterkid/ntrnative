/* sub_0204ACA8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/fieldmap.h"
#include "field/field_system_decl.h"
#include "field_bgm.h"
#include "player_avatar.h"

s32 sub_0204AC54(FieldSystem *, u16, s32);
u16 sub_0204AD44(enum MapHeaderID mapHeaderID);
void Sound_SetFieldBGM(u16 bgmID);

void sub_0204ACA8(FieldSystem *arg0, enum MapHeaderID arg1, s32 arg2) {
    u16 temp_r7;

    temp_r7 = FieldBGM_GetEffective(arg0, arg1);
    Sound_SetFieldBGM(sub_0204AD44(arg1));
    sub_0204AC54(arg0, temp_r7, arg2);
}
