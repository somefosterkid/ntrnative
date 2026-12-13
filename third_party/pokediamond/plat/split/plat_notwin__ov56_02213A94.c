/* ov56_02213A94: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "graphics.h"
#include "list_menu.h"
#include "message.h"
#include "render_window.h"
#include "sprite.h"
#include "string_gf.h"
#include "string_list.h"
#include "text.h"

#include "../notwin/ov56_02213A94.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

void ListMenuItems_Delete(StringList *list);

s32 NintendoWFC_SetVoiceChatEnabled(void);
s32 ov56_02212EFC(void *);
s32 ov56_022138A4(void *, s32);
s32 ov56_02213990(void *);
s32 ov56_02213A40(void *);
s32 ov56_02216120(void *);
s32 ov56_0221617C(void *, s32);
s32 ov56_02216248(void);
s32 ov56_02216274(void *);

s32 ov56_02213A94(UnkStruct_ov56_02213A94 *arg0, s32 arg1) {
    ov56_02216248();
    ov56_02216274(arg0);
    Bg_ClearTilemap(arg0->unk_C0, 3U);
    GfGfxLoader_LoadScrnData(NARC_INDEX_DATA__WIFIP2PMATCH, 5U, arg0->unk_C0, 0U, 0U, 0U, 0, HEAP_ID_54);
    if (Window_IsInUse(&arg0->unk_35C) != 0) {
        Window_EraseStandardFrame(&arg0->unk_35C, 0U);
        Window_Remove(&arg0->unk_35C);
    }
    if (arg0->unk_B0 != NULL) {
        Window_Remove(&arg0->unk_37C);
        ListMenu_Free(arg0->unk_B4, NULL, NULL);
        arg0->unk_B4 = NULL;
        ListMenuItems_Delete(arg0->unk_B0);
        arg0->unk_B0 = NULL;
    }
    Window_Add(arg0->unk_C0, &arg0->unk_35C, 3U, 4U, 1U, 0x15U, 2U, 0xDU, 0x1CAU);
    Window_FillTilemap(&arg0->unk_35C, 0U);
    MessageLoader_GetString(arg0->unk_CC, 0x12U, arg0->unk_160);
    Text_AddPrinterWithParamsAndColor(&arg0->unk_35C, 1U, arg0->unk_160, 0U, 0U, 0xFFU, 0xF0E00U, NULL);
    Window_CopyToVRAM(&arg0->unk_35C);
    ov56_02216120(arg0);
    ov56_02212EFC(arg0);
    ov56_02213990(arg0);
    ov56_02213A40(arg0);
    ov56_022138A4(arg0, 0);
    ov56_0221617C(arg0, 0x10);
    arg0->unk_3D8 = -1;
    NintendoWFC_SetVoiceChatEnabled();
    Sprite_SetDrawFlag(arg0->unk_330, 1);
    arg0->unk_3B0 = 0x13;
    return arg1;
}
