/* ov56_022159B0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "graphics.h"
#include "message.h"
#include "render_window.h"
#include "sprite.h"
#include "string_gf.h"
#include "text.h"

#include "../notwin/ov56_022154BC.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

s32 ov56_022159B0(UnkStruct_ov56_022159B0 *arg0, s32 arg1) {
    Window_EraseStandardFrame(&arg0->unk_39C, 0);
    Window_Remove(&arg0->unk_39C);
    Bg_ClearTilemap(arg0->unk_C0, 1);
    Bg_ClearTilemap(arg0->unk_C0, 3);
    ov56_02216120(arg0);
    GfGfxLoader_LoadScrnData(NARC_INDEX_DATA__WIFIP2PMATCH, 5, arg0->unk_C0, 0, 0, 0, 0, HEAP_ID_54);
    Window_FillTilemap(&arg0->unk_35C, 0);
    MessageLoader_GetString(arg0->unk_CC, 0x12, arg0->unk_160);
    Text_AddPrinterWithParamsAndColor(&arg0->unk_35C, 1, arg0->unk_160, 0, 0, 0xFF, 0xF0E00, NULL);
    Window_CopyToVRAM(&arg0->unk_35C);
    ov56_02212EFC(arg0);
    ov56_02213A40(arg0);
    ov56_022138A4(arg0, 0);
    ov56_0221617C(arg0, arg0->unk_04->unk_1B);
    Sprite_SetDrawFlag(arg0->unk_330, 1);
    arg0->unk_3B0 = 0x13;
    arg0->unk_08 = -1;
    return arg1;
}
