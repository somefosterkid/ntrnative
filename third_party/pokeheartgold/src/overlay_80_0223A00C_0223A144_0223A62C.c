#include "global.h"
#include "constants/heap.h"
#include "bg_window.h"
#include "filesystem.h"
#include "linear_interpolation_task.h"
#include "obj_char_transfer.h"
#include "palette.h"
#include "pm_string.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "unk_02013534.h"
#include "unk_02013534_font_system.h"
#include "font.h"
#include "text.h"
#include "overlay_80_frontier_brain_encounter.h"


void ov80_0223A75C(const String *string, int font, int *resultWidth, int *resultWidthTiles);

void ov80_0223A62C(FrontierBrainEncounterEffect *encEffect, FrontierBrainNameObject *brainName, String *nameString, enum Font font, TextColor textColor, int plttOffset, int plttResourceID, int x, int y, int center, FrontierBrainEncounterEffectTextWindow *textWindow);

void ov80_0223A62C(FrontierBrainEncounterEffect *encEffect, FrontierBrainNameObject *brainName, String *nameString, enum Font font, TextColor textColor, int plttOffset, int plttResourceID, int x, int y, int center, FrontierBrainEncounterEffectTextWindow *textWindow) {
    TextOBJTemplate v0;

    ((brainName->fontOAM == 0L) ? (void)0 : GF_AssertFail());

    BgConfig *bgConfig = encEffect->bgConfig;
    SpriteManager *spriteMan = encEffect->spriteMan;

    int width, widthTiles;
    if (textWindow == 0L) {
        ov80_0223A75C(nameString, font, &width, &widthTiles);
    } else {
        width = textWindow->width;
        widthTiles = textWindow->widthTiles;
    }

    Window window;
    if (textWindow == 0L) {
        InitWindow(&window);
        AddTextWindowTopLeftCorner(bgConfig, &window, widthTiles, 16 / 8, 0, 0);
        AddTextPrinterParameterizedWithColorAndSpacing(&window, font, nameString, 0, 0, 0xFF, textColor, 0, 0, 0L);
    } else {
        window = textWindow->window;
    }

    UnkStruct_02021AC8 charTransferAllocation;
    int size = sub_02013688(&window, NNS_G2D_VRAM_TYPE_2DMAIN, HEAP_ID_101);
    sub_02021AC8(size, 1, NNS_G2D_VRAM_TYPE_2DMAIN, &charTransferAllocation);

    if (center == 1) {
        x -= width / 2;
    }

    y -= 8;

    v0.fontSystem = encEffect->unk_30;
    v0.window = &window;
    v0.spriteList = SpriteManager_GetSpriteList(spriteMan);
    v0.plttResourceProxy = SpriteManager_FindPlttResourceProxy(spriteMan, plttResourceID);
    v0.sprite = 0L;
    v0.offset = charTransferAllocation.offset;
    v0.x = x;
    v0.y = y;
    v0.unk_20 = 0;
    v0.unk_24 = 11;
    v0.vram = NNS_G2D_VRAM_TYPE_2DMAIN;
    v0.heapID = HEAP_ID_101;

    TextOBJ *fontOAM = sub_020135D8(&v0);

    sub_020138E0(fontOAM, plttOffset);
    sub_020136B4(fontOAM, x, y);

    if (textWindow == 0L) {
        RemoveWindow(&window);
    }

    brainName->fontOAM = fontOAM;
    brainName->charTransferAllocation = charTransferAllocation;
    brainName->width = width;
}
