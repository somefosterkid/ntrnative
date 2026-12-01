#include "global.h"
#include "overlay_14_box_funcs.h"

void ov14_021F5C84(void *arg0, s32 arg1);

void ov14_021F5C84(void *arg0, s32 arg1) {
    ov14_021F5950(arg0, 0x18, 0x3C, arg1);
}

#if defined(SDK_PORT) || defined(NONMATCHING)
#include "bg_window.h"
#include "filesystem.h"
#include "font.h"
#include "gf_gfx_loader.h"
#include "heap.h"
#include "msgdata.h"
#include "pm_string.h"
#include "text.h"
#include "overlay_14_unk_struct_ov14_boxapp.h"
#include "overlay_14_unk_struct_ov14_boxsys.h"

u8 ov14_021F4F24(Window *param_1, String *param_2, u32 param_3, u32 param_4, enum Font param_5, u32 param_6, s32 param_7);

void ov14_021F5950(UnkStruct_ov14_boxapp *work, int winIdx, int msgId, int flag) {
    Window *window = &work->sys->windows[winIdx];
    int width;
    NNSG2dCharacterData *charData;
    int height;
    u8 *pixels;
    int off;
    u32 color;
    String *str;
    u8 i;
    void *data;

    GetWindowBgId(window);
    GetWindowX(window);
    GetWindowY(window);
    width = GetWindowWidth(window);
    height = GetWindowHeight(window);
    if (flag == 1) {
        FillWindowPixelBuffer(window, 11);
        color = MAKE_TEXT_COLOR(14, 15, 0);
        off = 0x180;
    } else {
        FillWindowPixelBuffer(window, 4);
        color = MAKE_TEXT_COLOR(14, 15, 0);
        off = 0;
    }
    data = GfGfxLoader_GetCharData(NARC_a_0_1_9, 0x40, TRUE, &charData, HEAP_ID_10);
    pixels = charData->pRawData;
    BlitBitmapRect(window, pixels + off, 0, 0, 8, 8, 0, 0, 8, 8, 0xFF);
    BlitBitmapRect(window, pixels + off + 0x40, 0, 0, 8, 8, (width - 1) * 8, 0, 8, 8, 0xFF);
    BlitBitmapRect(window, pixels + off + 0x120, 0, 0, 8, 8, 0, (height - 1) * 8, 8, 8, 0xFF);
    BlitBitmapRect(window, pixels + off + 0x160, 0, 0, 8, 8, (width - 1) * 8, (height - 1) * 8, 8, 8, 0xFF);
    for (i = 1; i < height - 1; i++) {
        BlitBitmapRect(window, pixels + off + 0x60, 0, 0, 8, 8, 0, i * 8, 8, 8, 0xFF);
        BlitBitmapRect(window, pixels + off + 0xA0, 0, 0, 8, 8, (width - 1) * 8, i * 8, 8, 8, 0xFF);
    }
    for (i = 1; i < width - 1; i++) {
        BlitBitmapRect(window, pixels + off + 0x20, 0, 0, 8, 8, i * 8, 0, 8, 8, 0xFF);
        BlitBitmapRect(window, pixels + off + 0x140, 0, 0, 8, 8, i * 8, (height - 1) * 8, 8, 8, 0xFF);
    }
    Heap_Free(data);
    str = NewString_ReadMsgData(work->sys->unk_20, msgId);
    ov14_021F4F24(window, str, width * 8 / 2, 4, FONT_SYSTEM, color, 2);
    String_Delete(str);
    CopyWindowPixelsToVram_TextMode(window);
}
#endif
