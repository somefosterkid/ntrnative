#include "global.h"

#include "bg_window.h"
#include "obj_char_transfer.h"
#include "obj_pltt_transfer.h"
#include "pm_string.h"
#include "text.h"
#include "unk_02013534.h"
#include "overlay_96_panel.h"
#include "overlay_96_ov96_sprite_mgr.h"

s32 sub_02013880(TextOBJ *, s32);
void ov96_021F9134(Ov96Panel *panel, Ov96TextWindow *textWindow, String *arg2, u32 arg3, s32 arg4, s32 arg5, Sprite *arg6, Ov96PlateText *arg7);

void ov96_021F9134(Ov96Panel *panel, Ov96TextWindow *textWindow, String *arg2, u32 arg3, s32 arg4, s32 arg5, Sprite *arg6, Ov96PlateText *arg7) {
    TextOBJTemplate sp28;
    UnkStruct_02021AC8 sp1C;
    TextOBJ *temp;

    FillWindowPixelBufferText_AssumeTileSize32(&textWindow->window, 0U);
    AddTextPrinterParameterizedWithColorAndSpacing(&textWindow->window, 0, arg2, arg3, 0U, 0xFFU, 0x10200U, 0U, 0U, NULL);
    sub_02021AC8(textWindow->vramOffset, 1, NNS_G2D_VRAM_TYPE_2DSUB, &sp1C);
    sp28.fontSystem = panel->fontSystem;
    sp28.window = &textWindow->window;
    sp28.spriteList = ov96_021EB5E8(panel->spriteMgr);
    sp28.plttResourceProxy = ObjPlttTransfer_GetPlttProxyByID(0x68);
    sp28.sprite = arg6;
    sp28.offset = sp1C.offset;
    sp28.x = arg4;
    sp28.y = arg5;
    sp28.unk_20 = 0;
    sp28.unk_24 = 0;
    sp28.vram = 2;
    sp28.heapID = panel->heapID;
    temp = sub_020135D8(&sp28);
    sub_02013880(temp, 4);
    arg7->textObj = temp;
    arg7->res = sp1C;
}
