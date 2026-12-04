#include "global.h"

#include "bg_window.h"
#include "filesystem.h"
#include "constants/heap.h"
#include "msgdata.h"
#include "obj_char_transfer.h"
#include "palette.h"
#include "pm_string.h"
#include "screen_fade.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "unk_02013534.h"
#include "linear_interpolation_task.h"
#include "font.h"
#include "brightness.h"
#include "unk_02013534_font_system.h"
#include "overlay_80_frontier_brain_encounter.h"

BOOL UpdateVsSprites(FrontierBrainVsSpriteAnimation *vsSpriteAnimation);

void ov80_0223AA80(FrontierBrainEncounterEffect *encEffect, BOOL isClosing);

BOOL ov80_0223AB94(FrontierBrainEncounterEffect *encEffect, FrontierBrainEncounterEffectAnimations *anims, FrontierBrainMugshotSlideInManager *mugshotSlideIn);

extern const ManagedSpriteTemplate ov80_0223DB30;

BOOL ov80_0223A174(FrontierBrainEncounterEffect *encEffect, enum HeapID heapID, const FrontierBrainEncounterParams *encounterParams);

void ov80_0223A62C(FrontierBrainEncounterEffect *encEffect, FrontierBrainNameObject *brainName, String *nameString, enum Font font, TextColor textColor, int plttOffset, int plttResourceID, int x, int y, int center, FrontierBrainEncounterEffectTextWindow *textWindow);

void ov80_0223A78C(FrontierBrainEncounterEffect *encEffect, FrontierBrainVsSpriteAnimation *vsSpriteAnimation, fx32 x, fx32 y, enum HeapID heapID);

BOOL ov80_0223A834(FrontierBrainVsSpriteAnimation *vsSpriteAnimation);

void ov80_0223A748(FrontierBrainNameObject *brainName);

void ov80_0223A81C(FrontierBrainVsSpriteAnimation *vsSpriteAnimation);

BOOL ov80_0223A174(FrontierBrainEncounterEffect *encEffect, enum HeapID heapID, const FrontierBrainEncounterParams *encounterParams) {
    FrontierBrainEncounterEffectAnimations *anims = encEffect->anims;

    switch (encEffect->state) {
    case 0:
        encEffect->anims = Heap_Alloc(heapID, sizeof(FrontierBrainEncounterEffectAnimations));
        memset(encEffect->anims, 0, sizeof(FrontierBrainEncounterEffectAnimations));

        anims = encEffect->anims;
        int plttOffset = SpriteSystem_LoadPaletteBufferFromOpenNarc(encEffect->currentBannerPalette, PLTTBUF_MAIN_OBJ, encEffect->spriteSys, encEffect->spriteMan, encEffect->narc, 16, 0, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 2004);

        encEffect->plttOffsets |= 1 << plttOffset;
        encEffect->unk_30 = FontSystem_NewInit(4, HEAP_ID_101);

        struct MsgData *msgLoader = NewMsgDataFromNarc(MSGDATA_LOAD_LAZY, (NarcId)27, 729, heapID);
        String *nameStr = NewString_ReadMsgData(msgLoader, encounterParams->name);

        ov80_0223A62C(encEffect, &anims->brainName, nameStr, FONT_SYSTEM, ((TextColor)(((1 & 0xFF) << 16) | ((2 & 0xFF) << 8) | ((0 & 0xFF) << 0))), 0, 2004, 208 + -92 + encEffect->xAnchor, 11 * 8 + encEffect->yAnchor, 0, 0L);

        TextOBJ_SetSpritesDrawFlag(anims->brainName.fontOAM, 0);
        String_Delete(nameStr);
        DestroyMsgData(msgLoader);

        encEffect->mugshotPlttOffset = SpriteSystem_LoadPaletteBufferFromOpenNarc(encEffect->currentBannerPalette, PLTTBUF_MAIN_OBJ, encEffect->spriteSys, encEffect->spriteMan, encEffect->narc, encounterParams->mugshotPalette, 0, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 2002);
        encEffect->plttOffsets |= 1 << encEffect->mugshotPlttOffset;

        SpriteSystem_LoadCharResObjFromOpenNarc(encEffect->spriteSys, encEffect->spriteMan, encEffect->narc, encounterParams->mugshotTiles, 0, NNS_G2D_VRAM_TYPE_2DMAIN, 2010);
        SpriteSystem_LoadCellResObjFromOpenNarc(encEffect->spriteSys, encEffect->spriteMan, encEffect->narc, encounterParams->mugshotCells, 0, 2002);
        SpriteSystem_LoadAnimResObjFromOpenNarc(encEffect->spriteSys, encEffect->spriteMan, encEffect->narc, encounterParams->mugshotAnims, 0, 2002);
        PaletteData_BlendPalette(encEffect->currentBannerPalette, PLTTBUF_MAIN_OBJ, encEffect->mugshotPlttOffset * 16, 16, 14, ((GXRgb)(((0) << (0)) | ((0) << (5)) | ((0) << (10)))));

        plttOffset = SpriteSystem_LoadPaletteBufferFromOpenNarc(encEffect->currentBannerPalette, PLTTBUF_MAIN_OBJ, encEffect->spriteSys, encEffect->spriteMan, encEffect->narc, 59, 0, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 2003);
        encEffect->plttOffsets |= 1 << plttOffset;

        SpriteSystem_LoadCharResObjFromOpenNarc(encEffect->spriteSys, encEffect->spriteMan, encEffect->narc, 204, 0, NNS_G2D_VRAM_TYPE_2DMAIN, 2011);
        SpriteSystem_LoadCellResObjFromOpenNarc(encEffect->spriteSys, encEffect->spriteMan, encEffect->narc, 205, 0, 2003);
        SpriteSystem_LoadAnimResObjFromOpenNarc(encEffect->spriteSys, encEffect->spriteMan, encEffect->narc, 206, 0, 2003);

        anims->mugshotSprite = SpriteSystem_NewSprite(encEffect->spriteSys, encEffect->spriteMan, &ov80_0223DB30);

        ManagedSprite_SetDrawFlag(anims->mugshotSprite, 0);
        Sprite_TickFrame(anims->mugshotSprite->sprite);
        ov80_0223A78C(encEffect, &anims->vsSpriteAnimation, ((fx32)(((72) > 0) ? ((72) * (1 << 12) + 0.5f) : ((72) * (1 << 12) - 0.5f))) + ((fx32)(((encEffect->xAnchor) > 0) ? ((encEffect->xAnchor) * (1 << 12) + 0.5f) : ((encEffect->xAnchor) * (1 << 12) - 0.5f))), ((fx32)(((82) > 0) ? ((82) * (1 << 12) + 0.5f) : ((82) * (1 << 12) - 0.5f))) + ((fx32)(((encEffect->yAnchor) > 0) ? ((encEffect->yAnchor) * (1 << 12) + 0.5f) : ((encEffect->yAnchor) * (1 << 12) - 0.5f))), heapID);
        encEffect->state++;
        break;
    case 1:
        BeginNormalPaletteFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, (((31) << 10) | ((31) << 5) | (31)), 3, 1, heapID);
        encEffect->state++;
        break;
    case 2:
        if (IsPaletteFadeFinished()) {
            encEffect->state++;
        }
        break;
    case 3:
        BeginNormalPaletteFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, (((31) << 10) | ((31) << 5) | (31)), 3, 1, heapID);
        encEffect->state++;
        break;
    case 4:
        if (IsPaletteFadeFinished()) {
            encEffect->state++;
        }
        break;
    case 5:
        ov80_0223AA80(encEffect, 0);
        encEffect->state++;
        break;
    case 6:
        if (encEffect->bannerAnim.isFinished == 1) {
            encEffect->state++;
            anims->stateDelay = 10;
        }
        break;
    case 7:
        anims->stateDelay--;

        if (anims->stateDelay >= 0) {
            break;
        }

        if (ov80_0223A834(&anims->vsSpriteAnimation) == 1) {
            encEffect->state++;
        }
        break;
    case 8:
        encEffect->state++;
        break;
    case 9:
        if (ov80_0223AB94(encEffect, anims, &encEffect->mugshotSlideIn) == 1) {
            encEffect->state++;
        }
        break;
    case 10:
        anims->stateDelay = 10;
        encEffect->state++;
        break;
    case 11:
        anims->stateDelay--;

        if (anims->stateDelay >= 0) {
            break;
        }

        BeginNormalPaletteFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, (((31) << 10) | ((31) << 5) | (31)), 3, 1, heapID);
        encEffect->state++;
        break;
    case 12:
        if (IsPaletteFadeFinished()) {
            PaletteData_BlendPalettes(encEffect->currentBannerPalette, PLTTBUF_MAIN_OBJ, encEffect->plttOffsets ^ 0x3fff, 14, 0);
            PaletteData_BlendPalette(encEffect->currentBannerPalette, PLTTBUF_MAIN_OBJ, encEffect->mugshotPlttOffset * 16, 16, 0, ((GXRgb)(((0) << (0)) | ((0) << (5)) | ((0) << (10)))));
            SetBlendBrightness((s16)-14, (GXBlendPlaneMask)(GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), (1 << PM_LCD_TOP));
            TextOBJ_SetSpritesDrawFlag(anims->brainName.fontOAM, 1);
            encEffect->state++;
        }
        break;
    case 13:
        BeginNormalPaletteFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, (((31) << 10) | ((31) << 5) | (31)), 3, 1, heapID);
        encEffect->state++;
        break;
    case 14:
        if (IsPaletteFadeFinished()) {
            anims->stateDelay = 26;
            encEffect->state++;
        }
        break;
    case 15:
        anims->stateDelay--;

        if (anims->stateDelay < 0) {
            encEffect->state++;
        }
        break;
    case 16:
        BeginNormalPaletteFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, (((31) << 10) | ((31) << 5) | (31)), 15, 1, HEAP_ID_101);
        encEffect->state++;
        break;
    case 17:
        if (IsPaletteFadeFinished()) {
            encEffect->state++;
        }
        break;
    case 18:
        sub_0200FBF4(PM_LCD_BOTTOM, (((31) << 10) | ((31) << 5) | (31)));

        if (encEffect->effectIsFinished != 0L) {
            *encEffect->effectIsFinished = 1;
        }

        ov80_0223A748(&anims->brainName);

        sub_020135AC(encEffect->unk_30);
        Sprite_DeleteAndFreeResources(anims->mugshotSprite);

        ov80_0223A81C(&anims->vsSpriteAnimation);
        return 1;
    }

    return 0;
}
