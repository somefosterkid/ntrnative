#include "global.h"

#include "constants/heap.h"

#include "field_system.h"
#include "bg_window.h"
#include "gf_gfx_loader.h"
#include "gf_gfx_planes.h"
#include "heap.h"
#include "pm_string.h"
#include "screen_fade.h"
#include "text.h"
#include "unk_02026E30.h"
#include "overlay_01_021EFB38.h"
#include "overlay_01_encounter_effect.h"
#include "overlay_115.h"
#include "overlay_120.h"
#include "sprite.h"

#ifndef SDK_PORT
typedef char Ov115TrainerEffect_size_check[(sizeof(Ov115TrainerEffect) == 0x314) ? 1 : -1];
typedef char Ov115TrainerEffect_renderer_check[(offsetof(Ov115TrainerEffect, renderer) == 0x5C) ? 1 : -1];
typedef char Ov115TrainerEffect_resources_check[(offsetof(Ov115TrainerEffect, resources) == 0x198) ? 1 : -1];
typedef char Ov115TrainerEffect_sprites_check[(offsetof(Ov115TrainerEffect, sprites) == 0x268) ? 1 : -1];
typedef char Ov115TrainerEffect_scale_check[(offsetof(Ov115TrainerEffect, scaleSprites) == 0x290) ? 1 : -1];
typedef char Ov115TrainerEffect_window_check[(offsetof(Ov115TrainerEffect, nameWindow) == 0x2F4) ? 1 : -1];
typedef char Ov115TrainerEffect_pal_check[(offsetof(Ov115TrainerEffect, palFileID) == 0x308) ? 1 : -1];
#endif

// ov115_0225F978 (asm-only on DS): PC form only. The trainer cut-in: one state per call, returns TRUE when finished.
#if defined(SDK_PORT) || defined(NONMATCHING)
static void ov115_SetSpriteMatrices(Ov115TrainerEffect *work, VecFx32 *vec, int left, int right) {
    Sprite_SetMatrix(work->sprites[left], vec);
    vec->y += 0x4000;
    vec->x += (right == 3) ? -0x10000 : 0x10000;
    Sprite_SetMatrix(work->sprites[right], vec);
}

s32 ov115_0225F978(EncounterEffect *encEffect, enum HeapID heapID, const Ov115TrainerEffectParam *param) {
    Ov115TrainerEffect *work = encEffect->param;
    VecFx32 vec;
    BOOL moved;
    int i;

    switch (encEffect->state) {
    case 0:
        work = Heap_Alloc(heapID, sizeof(Ov115TrainerEffect));
        encEffect->param = work;
        memset(work, 0, sizeof(Ov115TrainerEffect));
        ov01_021F05C4(&work->renderer, 10, 4);
        if (ov115_0225F968(encEffect->fieldSystem) == 0) {
            ov01_021F0614(encEffect->narc, &work->renderer, &work->resources[0], 0xCF, 1, 0xD0, 0xD1, 0xD2, 0x927C0);
            work->isFemale = FALSE;
            work->palFileID = 0xCF;
        } else {
            ov01_021F0614(encEffect->narc, &work->renderer, &work->resources[0], 0xD3, 1, 0xD4, 0xD5, 0xD6, 0x927C0);
            work->isFemale = TRUE;
            work->palFileID = 0xD3;
        }
        ov01_021F0614(encEffect->narc, &work->renderer, &work->resources[1], param->unk_0, 1, param->unk_0 + 1, param->unk_0 + 2, param->unk_0 + 3, 0x927C1);
        ov01_021F0614(encEffect->narc, &work->renderer, &work->resources[2], param->unk_2, 0xC, 0x30, 0x31, 0x32, 0x927C2);
        ov01_021F0614(encEffect->narc, &work->renderer, &work->resources[3], 0x3B, 1, 0x3C, 0x3D, 0x3E, 0x927C3);
        encEffect->state++;
        break;
    case 1:
        vec = ov01_021F074C(0x2000, 0x2000, 0);
        for (i = 0; i < 4; i++) {
            int resIdx = (i < 3) ? i : i - 1;
            work->sprites[i] = ov01_021F0718(&work->renderer, &work->resources[resIdx], 0, 0, 0, 0);
            Sprite_SetDrawFlag(work->sprites[i], FALSE);
            Sprite_SetAnimCtrlSeq(work->sprites[i], (i < 3) ? 0 : 1);
            Sprite_SetPriority(work->sprites[i], 1);
        }
        ov115_02260254(work->sprites[0], heapID, work->palFileID, 0xE, 0);
        ov115_02260254(work->sprites[1], heapID, param->unk_0, 0xE, 0);
        GfGfx_EngineATogglePlanes(GX_PLANEMASK_OBJ, 1);
        ov115_0225F020(&work->scaleSprites, &work->renderer, &work->resources[3], 0x80000, 0x60000, heapID);
        ov01_021F0DDC(encEffect->fieldSystem);
        encEffect->state++;
        break;
    case 2:
        ov01_021EFCF8(1, 0x10, 0x10, &encEffect->effectComplete, 1);
        encEffect->unk_08 = 0;
        encEffect->state++;
        break;
    case 3:
        encEffect->unk_08++;
        if (encEffect->unk_08 == 8) {
            ov01_021F0E74();
        }
        if (encEffect->effectComplete != 0) {
            encEffect->state++;
        }
        break;
    case 4:
        if (ov01_021F0E90() == 1) {
            ov01_021F0F08(encEffect->narc, 0x97);
            G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG0, 0x1E, 0, 8);
            encEffect->state++;
        }
        break;
    case 5:
        ov01_021EFEC8(&work->posX, -0x80000, 0x38000, 0x50000, 6);
        vec = ov01_021F074C(work->posX.currentValue, 0x5C000, 0);
        ov115_SetSpriteMatrices(work, &vec, 0, 2);
        Sprite_SetDrawFlag(work->sprites[0], TRUE);
        Sprite_SetDrawFlag(work->sprites[2], TRUE);
        ov01_021EFEC8(&work->posX2, 0x180000, 0xC8000, -0x50000, 6);
        vec = ov01_021F074C(work->posX2.currentValue, 0x5C000, 0);
        ov115_SetSpriteMatrices(work, &vec, 1, 3);
        Sprite_SetDrawFlag(work->sprites[1], TRUE);
        Sprite_SetDrawFlag(work->sprites[3], TRUE);
        GfGfxLoader_GXLoadPalFromOpenNarc(encEffect->narc, 0x10, GF_PAL_LOCATION_MAIN_BG, 0x40, 0x20, heapID);
        GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG2, 0);
        AddWindowParameterized(FieldSystem_GetBgConfigPtr(encEffect->fieldSystem), &work->nameWindow, 2, 0x15, 0xD, 0xB, 2, 2, 1);
        FillWindowPixelBuffer(&work->nameWindow, 0);
        {
            String *name = ov115_0225F158(param->unk_6, heapID);
            AddTextPrinterParameterizedWithColor(&work->nameWindow, 0, name, 0, 0, 0, 0x10200, NULL);
            String_Delete(name);
        }
        encEffect->effectComplete = 3;
        encEffect->state++;
        break;
    case 6:
        if (encEffect->effectComplete > 0) {
            encEffect->effectComplete--;
            if (encEffect->effectComplete == 0) {
                ov01_021F0FB8(3);
                GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG0, 1);
                GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG2, 1);
            }
        } else {
            ov115_0225F0B4(&work->scaleSprites);
        }
        ov01_021EFF28(&work->posX);
        work->basePos[0] = ov01_021F074C(work->posX.currentValue, 0x5C000, 0);
        vec = work->basePos[0];
        ov115_SetSpriteMatrices(work, &vec, 0, 2);
        moved = ov01_021EFF28(&work->posX2);
        work->basePos[1] = ov01_021F074C(work->posX2.currentValue, 0x5C000, 0);
        vec = work->basePos[1];
        ov115_SetSpriteMatrices(work, &vec, 1, 3);
        if (moved == TRUE) {
            encEffect->state++;
        }
        break;
    case 7: {
        u32 scaleDone = ov115_0225F0B4(&work->scaleSprites);
        s32 other = ov01_021F1044();
        if (scaleDone != 0 && other != 0) {
            ov01_021EFE34(&work->brightness, 0, 0x10, 3);
            ov01_021F1060();
            encEffect->state++;
        }
        break;
    }
    case 8:
        moved = ov01_021EFE44(&work->brightness);
        ov01_021F0DC8(&work->brightness.currentValue);
        if (moved == TRUE) {
            ov115_02260254(work->sprites[0], heapID, work->palFileID, 0, 0);
            ov115_02260254(work->sprites[1], heapID, param->unk_0, 0, 0);
            Sprite_SetAnimActiveFlag(work->sprites[2], TRUE);
            Sprite_SetAnimSpeed(work->sprites[2], 0x2000);
            Sprite_SetAnimActiveFlag(work->sprites[3], TRUE);
            Sprite_SetAnimSpeed(work->sprites[3], 0x2000);
            ov01_021F0F08(encEffect->narc, 0x98);
            encEffect->state++;
        }
        break;
    case 9:
        ov01_021EFE34(&work->brightness, 0x10, 0, 6);
        ov01_021F0FB8(4);
        SetBgPriority(0, 1);
        encEffect->state++;
        break;
    case 10:
        moved = ov01_021EFE44(&work->brightness);
        ov01_021F0DC8(&work->brightness.currentValue);
        if (moved == TRUE) {
            encEffect->state++;
            encEffect->effectComplete = 8;
        }
        break;
    case 11:
        if (encEffect->effectComplete > 0) {
            encEffect->effectComplete--;
        } else {
            ov01_021EFEC8(&work->posX, 0, -0x2000, 0, param->unk_3);
            ov01_021EFEC8(&work->posY, 0, -0x2000, 0, param->unk_3);
            encEffect->effectComplete = 0;
            encEffect->state++;
        }
        break;
    case 12: {
        BOOL step;
        encEffect->effectComplete++;
        step = ov01_021EFF28(&work->posX);
        ov01_021EFF28(&work->posY);
        if ((encEffect->effectComplete / 2) % 2 == 0) {
            vec = ov01_021F074C(work->basePos[0].x + work->posX.currentValue, work->basePos[0].y + work->posY.currentValue, 0);
        } else {
            vec = ov01_021F074C(work->basePos[0].x - work->posX.currentValue, work->basePos[0].y - work->posY.currentValue, 0);
        }
        if (step) {
            work->basePos[0] = vec;
        }
        ov115_SetSpriteMatrices(work, &vec, 0, 2);
        if ((encEffect->effectComplete / 2) % 2 == 0) {
            vec = ov01_021F074C(work->basePos[1].x - work->posX.currentValue, work->basePos[1].y - work->posY.currentValue, 0);
        } else {
            vec = ov01_021F074C(work->basePos[1].x + work->posX.currentValue, work->basePos[1].y + work->posY.currentValue, 0);
        }
        if (step) {
            work->basePos[1] = vec;
        }
        ov115_SetSpriteMatrices(work, &vec, 1, 3);
        if (step) {
            encEffect->state++;
            GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG2, 0);
            ov01_021EFEC8(&work->posX, 0, 0xC0000, 0x18000, 0x10);
            ov01_021EFEC8(&work->posY, 0, 0xC0000, 0x18000, 0x10);
            BeginNormalPaletteFade(3, 0, 0, 0x7FFF, 8, 1, HEAP_ID_FIELD1);
        }
        break;
    }
    case 13:
        ov01_021EFF28(&work->posX);
        ov01_021EFF28(&work->posY);
        vec = ov01_021F074C(work->basePos[0].x - work->posX.currentValue, work->basePos[0].y - work->posY.currentValue, 0);
        ov115_SetSpriteMatrices(work, &vec, 0, 2);
        vec = ov01_021F074C(work->basePos[1].x + work->posX.currentValue, work->basePos[1].y + work->posY.currentValue, 0);
        ov115_SetSpriteMatrices(work, &vec, 1, 3);
        if (IsPaletteFadeFinished()) {
            encEffect->state++;
        }
        break;
    case 14:
        sub_0200FBF4(1, 0x7FFF);
        if (encEffect->done != NULL) {
            *encEffect->done = TRUE;
        }
        ov115_0225F09C(&work->scaleSprites);
        RemoveWindow(&work->nameWindow);
        for (i = 0; i < 4; i++) {
            Sprite_Delete(work->sprites[i]);
        }
        for (i = 0; i < 4; i++) {
            ov01_021F06EC(&work->renderer, &work->resources[i]);
        }
        ov01_021F05F4(&work->renderer);
        ov01_021F1060();
        ov01_021F0EC0();
        reg_G2_BLDCNT = 0;
        return TRUE;
    }

    SpriteList_RenderAndAnimateSprites(work->renderer.unk_00);
    if (encEffect->state > 4) {
        Thunk_G3X_Reset();
        ov01_021F1008();
        ov01_021F0EAC();
        RequestSwap3DBuffers(0, 0);
    }
    return FALSE;
}
#endif
