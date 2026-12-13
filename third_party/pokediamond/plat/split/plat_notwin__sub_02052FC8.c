/* sub_02052FC8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (ld6), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field/field_system.h"
#include "field_task.h"
#include "struct_decls/map_object_manager.h"

#include "../notwin/sub_02052FC8.h"

s32 sub_0205312C(void *, s32, MapObjectManager *, s32);
s32 sub_020531E4(void *, MapObjectManager *);

void sub_02052FC8(void *arg0, UnkStruct_sub_02052FC8 *arg1) {
    s32 temp_r4 = arg1->unk_00;

    if (FieldSystem_IsRunningTask(arg1->unk_4D4) == 0) {
        sub_0205312C(arg1, temp_r4, arg1->unk_4D4->mapObjMan, arg1->unk_4D8);
        sub_020531E4(arg1, arg1->unk_4D4->mapObjMan);
    }
}
