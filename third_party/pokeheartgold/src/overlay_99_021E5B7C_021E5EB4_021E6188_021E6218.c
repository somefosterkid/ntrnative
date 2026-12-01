#include "global.h"

#include "overlay_99_pokeathlon_course_record.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "filesystem.h"
#include "options.h"
#include "palette.h"
#include "pm_string.h"
#include "save.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "overlay_98_ov98text_sys.h"
#include "overlay_99.h"
#include "system.h"

void ov99_021E6218(PokeathlonCourseRecord *work);

void ov99_021E6218(PokeathlonCourseRecord *work) {
    s32 iVar1;
    Ov98TextSys *iVar2;

    iVar2 = work->textContext;
    iVar1 = ov99_021E5BB4(work->args, work->selection.page);
    if (iVar1 != 0) {
        ov98_0221EBD8(work->textContext, 0xd, 1, 0);
        return;
    }
    FillWindowPixelBuffer(&iVar2->windows[13], 0);
    ScheduleWindowCopyToVram(&iVar2->windows[13]);
    return;
}

void ov99_021E6250(PokeathlonCourseRecord *work);

void ov99_021E6250(PokeathlonCourseRecord *work) {
    SpriteSystem_TransferOam();
    DoScheduledBgGpuUpdates(work->bgConfig);
    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
}
