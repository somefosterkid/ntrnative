/* sub_0207890C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "charcode_util.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "graphics.h"
#include "overlay_manager.h"
#include "string_gf.h"
#include "struct_defs/species.h"

#include "../notwin/sub_0207890C.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

void sub_0207916C(u16 *arg0);
void sub_0207974C(Window *window, int arg1, int arg2, int arg3, int arg4);
void sub_02078E7C(Window *window, u16 *arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7);
void *OverlayManager_GetField18(ApplicationManager *appMan);
void sub_02078894(Window *window, int unused, String *str);
void sub_020788C4(Window *window, int param1, String *str);

void sub_0207890C(UnkStruct_sub_0207890C *arg0, ApplicationManager *arg1) {
    int i;
    int n;

    Window_Add(arg0->unk_160, &arg0->unk_3B8[0], 0, 2, 1, 0x1A, 0xC, 1, 0x100);
    Window_Add(arg0->unk_160, &arg0->unk_3B8[1], 1, 2, 1, 0x1A, 0xC, 1, 0x238);
    if (arg0->unk_00 == 4) {
        GfGfxLoader_LoadScrnData(NARC_INDEX_DATA__NAMEIN, 9, arg0->unk_160, 1, 0, 0x380, 1, HEAP_ID_18);
        arg0->unk_460 = 4;
        sub_0207916C(&arg0->unk_3A[0]);
        sub_0207974C(&arg0->unk_3B8[1], 0xA0A, 4, 0xE0F00, arg0->unk_4B0->unk_14);
    } else {
        arg0->unk_460 = 0;
        sub_0207916C(&arg0->unk_3A[0]);
        sub_0207974C(&arg0->unk_3B8[1], 0x404, 0, 0xE0F00, arg0->unk_4B0->unk_14);
    }
    Window_Add(arg0->unk_160, &arg0->unk_3B8[2], 2, 7, 2, 0x16, 2, 0, 0x370);
    n = arg0->unk_0C * 12 / 8 + 1;
    Window_Add(arg0->unk_160, &arg0->unk_3B8[3], 2, 0xA, 3, n, 2, 0, 0x39C);
    Window_FillTilemap(&arg0->unk_3B8[3], 1);
    Window_Add(arg0->unk_160, &arg0->unk_3B8[8], 2, n + 9, 3, 7, 2, 0, 0x3C0);
    Window_FillTilemap(&arg0->unk_3B8[8], 1);
    if (arg0->unk_00 == 5) {
        sub_020788C4(&arg0->unk_3B8[8], arg0->unk_00, arg0->unk_184);
        Window_CopyToVRAM(&arg0->unk_3B8[8]);
    }
    Window_Add(arg0->unk_160, &arg0->unk_3B8[9], 4, 2, 0x13, 0x1B, 4, 0xC, 0x84);
    Window_FillTilemap(&arg0->unk_3B8[9], 0xF);
    sub_02078894(&arg0->unk_3B8[9], arg0->unk_00, arg0->unk_178);
    OverlayManager_GetField18(arg1);
    if (arg0->unk_118[0] != 0xFFFF) {
        CharCode_Copy(arg0->unk_D8, arg0->unk_118);
        sub_02078E7C(&arg0->unk_3B8[3], arg0->unk_D8, 0, 0, 0xC, 0, 0xE0F01, 0);
    }
    for (i = 0; i < 3; i++) {
        Window_Add(arg0->unk_160, &arg0->unk_3B8[i + 4], 2, 0, 0, 2, 2, 0, 0x78);
        Window_FillTilemap(&arg0->unk_3B8[i + 4], 0);
    }
    Window_Add(arg0->unk_160, &arg0->unk_3B8[7], 2, 0, 0, 0x10, 2, 0, 0x84);
    Window_FillTilemap(&arg0->unk_3B8[7], 0);
}
