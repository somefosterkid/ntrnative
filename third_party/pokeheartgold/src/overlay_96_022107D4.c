#include "global.h"

#include "sprite.h"
#include "sprite_system.h"
#include "pokeathlon/pokeathlon.h"
#include "heap.h"

#include "overlay_96_unk_struct_ov96_022107f0.h"

#include "overlay_96_app_0221040c.h"

s32 ov96_022108BC(Ov96JumpRow *, s32, PokeathlonCourseData *);
void *ov96_022107F0(PokeathlonCourseData *arg0, enum HeapID arg1);

void ov96_022107D4(Ov96App_0221040C *param_1) {
    s32 iVar1;

    iVar1 = 0;
    do {
        ManagedSprite_SetAnimateFlag(param_1->sprites[iVar1], 0);
        iVar1 = iVar1 + 1;
    } while (iVar1 < 0x1f);
    return;
}

void *ov96_022107F0(PokeathlonCourseData *data, enum HeapID heapID) {
    PokeathlonCourseData *pokeathlonCourseData;
    s32 v0;
    u32 v1;
    Ov96JumpState *dest;
    Ov96JumpRow *v2;

    pokeathlonCourseData = data;
    v1 = PokeathlonCourse_GetParticipantCount(data);
    dest = Heap_Alloc(heapID, sizeof(Ov96JumpState));
    MI_CpuFill8(dest, 0U, sizeof(Ov96JumpState));
    dest->heapId = heapID;
    v0 = 0;
    dest->course = data;
    dest->count = (u8)(4 - v1);
    if ((s32) dest->count > 0) {
        v2 = &dest->rows[0];
        do {
            ov96_022108BC(v2, (u8)v1, pokeathlonCourseData);
            v0 += 1;
            v1 += 1;
            v2 += 1;
        } while (v0 < (s32) dest->count);
    }
    return dest;
}
