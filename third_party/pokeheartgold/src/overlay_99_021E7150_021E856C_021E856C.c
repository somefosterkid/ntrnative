#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "filesystem.h"
#include "options.h"
#include "palette.h"
#include "pm_string.h"
#include "save.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "system.h"
#include "overlay_99.h"
#include "overlay_99_pokeathlon_event_record.h"

void ov99_021E856C(PokeathlonEventRecord *work);

void ov99_021E856C(PokeathlonEventRecord *work) {
    SpriteSystem_TransferOam();
    DoScheduledBgGpuUpdates(work->bgConfig);
    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
}
