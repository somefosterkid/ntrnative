#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "filesystem_files_def.h"
#include "font.h"
#include "msgdata.h"
#include "obj_char_transfer.h"
#include "pm_string.h"
#include "text.h"
#include "unk_02009D48.h"
#include "unk_02013534.h"
#include "overlay_102_app_021e937c.h"

void ov102_021E91C4(Ov102App_021E937C *view);

void ov102_021E91C4(Ov102App_021E937C *view) {
    UnkStruct_02013534 *pUVar1;
    UnkStruct_02013910 *pUVar2;
    s32 iStack_4c;
    u32 size;
    String *dest;
    String *dest_00;
    u32 x;
    TextOBJ *pTVar4;
    u32 y;
    u32 n;
    MsgData *msgData;
    TextOBJTemplate TStack_48;

    pUVar1 = FontSystem_NewInit(2, HEAP_ID_35);
    view->unk_1FC = pUVar1;
    InitWindow(&view->unk_204);
    AddTextWindowTopLeftCorner(view->unk_20, &view->unk_204, 9, 4, 0, 0);
    FillWindowPixelBufferText_AssumeTileSize32(&view->unk_204, 0);
    pUVar2 = sub_02013910(&view->unk_204, HEAP_ID_35);
    view->unk_200 = pUVar2;
    size = sub_02013948(view->unk_200, NNS_G2D_VRAM_TYPE_2DMAIN);
    TStack_48.fontSystem = view->unk_1FC;
    TStack_48.window = &view->unk_204;
    TStack_48.spriteList = view->unk_24;
    TStack_48.plttResourceProxy = &view->unk_198[0];
    TStack_48.unk_20 = 3;
    TStack_48.unk_24 = 0;
    TStack_48.vram = 1;
    TStack_48.x = 0;
    TStack_48.y = 0;
    TStack_48.heapID = HEAP_ID_35;
    msgData = NewMsgDataFromNarc(MSGDATA_LOAD_DIRECT, NARC_msgdata_msg, 0x11b, HEAP_ID_35);
    dest = String_New(0x15, HEAP_ID_35);
    dest_00 = String_New(0x15, HEAP_ID_35);
    iStack_4c = 0;
    do {
        u32 uVar3;
        sub_02021AC8(size, 1, NNS_G2D_VRAM_TYPE_2DMAIN, &view->unk_214[iStack_4c].unk_4);
        TStack_48.offset = view->unk_214[iStack_4c].unk_4.offset;
        TStack_48.sprite = NULL;
        ReadMsgDataIntoString(msgData, iStack_4c + 0xb, dest);
        uVar3 = String_CountLines(dest);
        FillWindowPixelBufferText_AssumeTileSize32(&view->unk_204, 0);
        n = 0;
        y = 0x20 - uVar3 * 0x10;
        y >>= 1;
        if (n < uVar3) {
            do {
                String_GetLineN(dest_00, dest, n);
                x = FontID_String_GetCenterAlignmentX(FONT_UNK_4, dest_00, 0, 0x48);
                AddTextPrinterParameterizedWithColor(&view->unk_204, FONT_UNK_4, dest_00, x, y, 0xff, 0xe0f00, (PrinterCallback_t)0x0);
                n = n + 1;
                y = y + 0x10;
            } while (n < uVar3);
        }
        pTVar4 = TextOBJ_Create(&TStack_48, view->unk_200);
        view->unk_214[iStack_4c].unk_0 = pTVar4;
        TextOBJ_SetSpritesDrawFlag(view->unk_214[iStack_4c].unk_0, 1);
        TextOBJ_SetPaletteNum(view->unk_214[iStack_4c].unk_0, 0);
        sub_020136B4(view->unk_214[iStack_4c].unk_0, iStack_4c * 0x88 + 0x18, 6);
        iStack_4c = iStack_4c + 1;
    } while (iStack_4c < 2);
    String_Delete(dest_00);
    String_Delete(dest);
    DestroyMsgData(msgData);
    return;
}
