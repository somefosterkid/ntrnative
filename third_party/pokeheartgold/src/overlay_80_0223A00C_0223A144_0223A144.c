#include "global.h"

#include "bg_window.h"
#include "filesystem.h"
#include "obj_char_transfer.h"
#include "overlay_80_0223A00C.h"
#include "palette.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "unk_02013534.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
#include "linear_interpolation_task.h"
#include "unk_02013534_font_system.h"
#include "overlay_80_frontier_brain_encounter.h"

BOOL ov80_0223A174(FrontierBrainEncounterEffect *encEffect, enum HeapID heapID, const FrontierBrainEncounterParams *encounterParams);

void ov80_0223A0C0(void *, SysTask *);

extern const FrontierBrainEncounterParams ov80_0223DB98[];

void ov80_0223A144(SysTask *task, void *data) {
    BOOL BVar1;

    FrontierBrainEncounterEffect *encEffect = data;

    BVar1 = ov80_0223A174(data, HEAP_ID_101, &ov80_0223DB98[encEffect->facility]);
    if (BVar1 == 1) {
        ov80_0223A0C0(data, task);
    }
    return;
}
