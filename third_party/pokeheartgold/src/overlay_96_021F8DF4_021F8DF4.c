#include "global.h"

#include "bg_window.h"
#include "obj_char_transfer.h"
#include "sprite_transfer.h"
#include "text.h"
#include "unk_02013534.h"
#include "overlay_96_scene.h"

void ov96_021F8DF4(Ov96Scene *scene, Ov96TextWindow *textWindow, String *arg2, u32 arg3, s32 arg4, s32 arg5, Sprite *arg6, Ov96PlateText *arg7);

void ov96_021F8DF4(Ov96Scene *scene, Ov96TextWindow *textWindow, String *arg2, u32 arg3, s32 arg4, s32 arg5, Sprite *arg6, Ov96PlateText *arg7) {
    TextOBJTemplate sp28;
    UnkStruct_02021AC8 sp1C;
    u32 sp18;
    TextOBJ *temp_r0;

    sp18 = arg3;
    FillWindowPixelBufferText_AssumeTileSize32(&textWindow->window, 0U);
    AddTextPrinterParameterizedWithColorAndSpacing(&textWindow->window, 0, arg2, sp18, 0U, 0xFFU, 0x10200U, 0U, 0U, NULL);
    sub_02021AC8(textWindow->vramOffset, 1, NNS_G2D_VRAM_TYPE_2DMAIN, &sp1C);
    sp28.fontSystem = scene->fontSystem;
    sp28.window = &textWindow->window;
    sp28.spriteList = scene->spriteList;
    sp28.plttResourceProxy = SpriteTransfer_GetPaletteProxy(scene->plttRes, NULL);
    sp28.sprite = arg6;
    sp28.offset = sp1C.offset;
    sp28.x = arg4;
    sp28.y = arg5;
    sp28.unk_20 = 0;
    sp28.unk_24 = 3;
    sp28.vram = 1;
    sp28.heapID = scene->heapID;
    temp_r0 = sub_020135D8(&sp28);
    TextOBJ_SetPaletteNum(temp_r0, 0);
    arg7->textObj = temp_r0;
    arg7->res = sp1C;
}
