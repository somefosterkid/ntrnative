#include "global.h"

#include "sprite.h"
#include "sprite_system.h"
#include "pokeathlon/pokeathlon.h"
#include "heap.h"
#include "overlay_96_ov96_digit_work.h"
#include "overlay_96_rd_runner.h"


void ov96_02219F20(Ov96DigitWork *work, u32 param_2, s16 param_3, s16 param_4);

void ov96_02219F50(Ov96DigitWork *work, s32 param_2, s32 param_3);

void ov96_0221A00C(Ov96RdRunner *, s32, PokeathlonCourseData *);
Ov96RdRunnerPool *ov96_02219F7C(PokeathlonCourseData *arg0, enum HeapID arg1);

void ov96_02219F20(Ov96DigitWork *work, u32 param_2, s16 param_3, s16 param_4) {
#if defined(SDK_PORT) || defined(NONMATCHING)
    ManagedSprite_SetPositionXYWithSubscreenOffset(work->sprites[param_2], param_3, param_4, FX32_CONST(480));
    ManagedSprite_SetPositionXYWithSubscreenOffset(work->sprites[param_2 + 2], param_3, param_4 + -0x18, FX32_CONST(480));
#else
    ManagedSprite_SetPositionXYWithSubscreenOffset(*(ManagedSprite **)((u8 *)work + param_2 * 4 + 0x60), param_3, param_4, FX32_CONST(480));
    ManagedSprite_SetPositionXYWithSubscreenOffset(*(ManagedSprite **)((u8 *)work + (param_2 * 4 + 0x68)), param_3, param_4 + -0x18, FX32_CONST(480));
#endif
    return;
}

void ov96_02219F50(Ov96DigitWork *work, s32 param_2, s32 param_3) {
#if defined(SDK_PORT) || defined(NONMATCHING)
    ManagedSprite_SetDrawFlag(work->sprites[param_2 + 2], (u32)(param_3 == 0));
    ManagedSprite_SetDrawFlag(work->sprites[param_2 + 6], param_3);
#else
    ManagedSprite_SetDrawFlag(*(ManagedSprite **)((u8 *)work + (param_2 + 2) * 4 + 0x60), (u32)(param_3 == 0));
    ManagedSprite_SetDrawFlag(*(ManagedSprite **)((u8 *)work + (param_2 + 6) * 4 + 0x60), param_3);
#endif
    return;
}

Ov96RdRunnerPool *ov96_02219F7C(PokeathlonCourseData *data, enum HeapID heapID) {
    PokeathlonCourseData *pokeathlonCourseData;
    s32 v0;
    u32 v1;
    Ov96RdRunnerPool *dest;
    Ov96RdRunner *v2;

    pokeathlonCourseData = data;
    v1 = PokeathlonCourse_GetParticipantCount(data);
    dest = Heap_Alloc(heapID, sizeof(Ov96RdRunnerPool));
    MI_CpuFill8(dest, 0U, sizeof(Ov96RdRunnerPool));
    dest->heapId = heapID;
    v0 = 0;
    dest->course = data;
    dest->count = (u8)(4 - v1);
    if ((s32)dest->count > 0) {
        v2 = &dest->runners[0];
        do {
            ov96_0221A00C(v2, (u8)v1, pokeathlonCourseData);
            v0 += 1;
            v1 += 1;
            v2++;
        } while (v0 < (s32)dest->count);
    }
    return dest;
}
