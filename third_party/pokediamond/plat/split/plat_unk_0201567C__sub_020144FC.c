#include "unk_0201567C.h"

#include <nitro.h>
#include <string.h>

#include "constants/graphics.h"

#include "bg_window.h"
#include "hardware_palette.h"
#include "palette.h"
#include "sys_task_extensions.h"
#include "sys_task_manager.h"

static void sub_0201576C(SysTask *param0, void *param1);
static u8 sub_020157E4(PaletteAnimator *param0);
static void sub_02015840(PaletteAnimator *param0, u16 *param1);
static void sub_02015858(PaletteAnimator *param0, u16 *param1);
static void sub_02015870(PaletteAnimator *param0, u16 *param1);
void sub_0201588C(PaletteAnimator *param0, u16 *param1);

PaletteAnimator *sub_0201567C(PaletteData *param0, u16 param1, u16 param2, enum HeapID heapID);

void sub_02015738(PaletteAnimator *param0, u8 param1);

void sub_02015760(PaletteAnimator *param0);

void sub_0201576C(SysTask *param0, void *param1);

u8 sub_020157E4(PaletteAnimator *param0);

void sub_02015840(PaletteAnimator *param0, u16 *param1);

void sub_02015858(PaletteAnimator *param0, u16 *param1);

void sub_02015870(PaletteAnimator *param0, u16 *param1);

void sub_0201588C(PaletteAnimator *param0, u16 *param1)
{
    PaletteData_LoadBuffer(param0->unk_08, param1, PLTTBUF_SUB_BG, PLTT_DEST(param0->unk_4D), PALETTE_SIZE_BYTES);
}
