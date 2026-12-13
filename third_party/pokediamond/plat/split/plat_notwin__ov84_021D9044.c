/* ov84_021D9044: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (ld6), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "heap.h"
#include "sprite.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/ov84_021D8D0C.h"

void SysTask_Destroy(void *task);
void *sub_0201B6C8(SysTask *task);


s32 ov84_021D821C(void);

void ov84_021D9044(UnkStruct_ov84_021D9044_1 *arg0) {
    u32 sp0;
    s32 i;

    sp0 = OS_DisableInterrupts();
    for (i = 0; i < 6; i++) {
        if (arg0->unk_48[i] != NULL) {
            Sprite_Delete(arg0->unk_48[i]);
        }
        if (arg0->unk_60[i] != NULL) {
            Sprite_Delete(arg0->unk_60[i]);
        }
        if (arg0->unk_150[i] != NULL) {
            Heap_Free(sub_0201B6C8(arg0->unk_150[i]));
            SysTask_Destroy(arg0->unk_150[i]);
        }
    }
    if (arg0->unk_168 != NULL) {
        SysTask_Destroy(arg0->unk_168);
    }
    if (arg0->unk_08 != 0) {
        ov84_021D821C();
    }
    if (arg0->unk_0C != 0) {
        ov84_021D821C();
    }
    Bg_FreeTilemapBuffer(arg0->unk_04, 2U);
    Bg_FreeTilemapBuffer(arg0->unk_04, 6U);
    OS_RestoreInterrupts(sp0);
}
