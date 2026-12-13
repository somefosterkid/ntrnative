/* ov62_0222DE00: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/capsule_menu/defs.h"
#include "bg_window.h"
#include "char_transfer.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "font.h"
#include "generated/text_banks.h"
#include "inlines.h"
#include "message.h"
#include "nnsys/g2d/g2d_Image.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "struct_defs/struct_020127E8.h"
#include "text.h"
#include "unk_02012744.h"

void ov62_0222DE00(CapsuleAppManager *appMan, int entryID, int param2, int param3, int animIdx)
{
    UnkStruct_020127E8 fontOAMManager;
    String *text;
    int resID;
    int v3;
    MessageLoader *messageLoader;
    Window window;

    messageLoader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, TEXT_BANK_UNK_0008, HEAP_ID_53);
    text = MessageLoader_GetNewString(messageLoader, 5 + entryID);

    Window_Init(&window);
    Window_AddToTopLeftCorner(appMan->graphicsMan.bgConfig, &window, 10, 2, 0, 0);
    Text_AddPrinterWithParamsAndColor(&window, FONT_SUBSCREEN, text, 0, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 13, 2), NULL);

    resID = 30000;
    v3 = sub_02012898(&window, NNS_G2D_VRAM_TYPE_2DSUB, HEAP_ID_53);
    CharTransfer_AllocRange(v3, 1, NNS_G2D_VRAM_TYPE_2DSUB, &appMan->graphicsMan.charTransfer[entryID]);

    fontOAMManager.unk_00 = appMan->graphicsMan.fontOAMManager;
    fontOAMManager.unk_04 = &window;
    fontOAMManager.unk_08 = SpriteManager_GetSpriteList(appMan->graphicsMan.spriteManager);
    fontOAMManager.unk_0C = SpriteManager_FindPlttResourceProxy(appMan->graphicsMan.spriteManager, resID);
    fontOAMManager.unk_10 = NULL;
    fontOAMManager.unk_14 = appMan->graphicsMan.charTransfer[entryID].offset;
    fontOAMManager.unk_18 = param2;
    fontOAMManager.unk_1C = param3 + 192;
    fontOAMManager.unk_20 = 1;
    fontOAMManager.unk_24 = 40;
    fontOAMManager.unk_28 = NNS_G2D_VRAM_TYPE_2DSUB;
    fontOAMManager.heapID = HEAP_ID_53;
    appMan->graphicsMan.fontOAM[entryID] = sub_020127E8(&fontOAMManager);

    sub_02012AC0(appMan->graphicsMan.fontOAM[entryID], animIdx);
    String_Free(text);
    MessageLoader_Free(messageLoader);
    Window_Remove(&window);
}
