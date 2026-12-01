#include "global.h"

// PC form: on the DS ov117_0225F524 is still asm (asm/overlay_117_0225F524.s, same 0x1BC allocation); the C form sizes the
// block with sizeof(ExecutiveEncounterEffect), which holds pointers (a host with 8-byte pointers has a bigger one).
#if defined(SDK_PORT)
#include <nitro/gx/g2.h>
#include <string.h>

#include "bg_window.h"
#include "brightness.h"
#include "field_system.h"
#include "field_types_def.h"
#include "gf_gfx_loader.h"
#include "gf_gfx_planes.h"
#include "heap.h"
#include "overlay_01_021EFB38.h"
#include "overlay_01_encounter_effect.h"
#include "overlay_117.h"
#include "overlay_120.h"
#include "screen_fade.h"
#include "sprite.h"
#include "text.h"

void ov01_021F0454(NARC *narc, u32 param1, u32 param2, u32 param3, u32 param4, u32 param5, BgConfig *bgConfig, u32 param7);
void ov01_021F1310(ScreenShakeEffect *screenShake, u32 interval);

void ov117_0225F524(SysTask *task, EncounterEffect *encEffect, const ExecutiveEncounterParam *param) {
    ExecutiveEncounterEffect *work = encEffect->param;
    BOOL fadeDone;
    String *str;
    int dy;

    switch (encEffect->state) {
    case 0:
        work = Heap_Alloc(HEAP_ID_FIELD1, sizeof(ExecutiveEncounterEffect));
        encEffect->param = work;
        memset(work, 0, sizeof(ExecutiveEncounterEffect));
        ov01_021F05C4(&work->renderer, 1, 1);
        ov01_021F0614(encEffect->narc, &work->renderer, &work->resources, param->mugshotPlttIdx, 1, param->mugshotTileIdx, param->mugshotCellIdx, param->mugshotAnimIdx, 600000);
        work->sprite = ov01_021F0718(&work->renderer, &work->resources, 0x140000, 0x80000, 0, 0);
        Sprite_SetDrawFlag(work->sprite, FALSE);
        Sprite_SetOamMode(work->sprite, GX_OAM_MODE_XLU);
        Sprite_SetPriority(work->sprite, 0);
        GfGfx_EngineATogglePlanes(GX_PLANEMASK_OBJ, 1);
        work->spritePos.x = 0x140000;
        work->spritePos.y = 0x80000;
        work->spritePos.z = 0;
        G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG1, 0x3D, 12, 4);
        SetBgPriority(2, 0);
        SetBgPriority(3, 1);
        SetBgPriority(1, 2);
        SetBgPriority(0, 3);
        ToggleBgLayer(1, 0);
        ToggleBgLayer(2, 0);
        ToggleBgLayer(3, 0);
        ov01_021F0454(encEffect->narc, 0xD9, 0xD8, 0xD7, 0, 2, encEffect->fieldSystem->bgConfig, 1);
        GfGfxLoader_GXLoadPalFromOpenNarc(encEffect->narc, 0x10, 0, 0x40, 0x20, HEAP_ID_FIELD1);
        AddWindowParameterized(encEffect->fieldSystem->bgConfig, &work->nameWindow, 2, 0, 0x14, 0x10, 2, 2, 1);
        FillWindowPixelBuffer(&work->nameWindow, 0);
        str = ov117_0225F470(param->trainerID, HEAP_ID_FIELD1);
        AddTextPrinterParameterizedWithColor(&work->nameWindow, 0, str, 0, 0, 0, 0x10200, NULL);
        String_Delete(str);
        ov01_021F0454(encEffect->narc, 0xDA, 0xD8, 0xD7, 0, 2, encEffect->fieldSystem->bgConfig, 3);
        G2_SetWnd0InsidePlane(GX_WND_PLANEMASK_BG3, TRUE);
        G2_SetWndOutsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_OBJ, TRUE);
        G2_SetWnd0Position(0, 0x60, 255, 0x60);
        ov01_021F12B4(&work->screenShake, HEAP_ID_FIELD1);
        ov01_021EFCF8(1, 0x10, -16, &encEffect->effectComplete, 1);
        encEffect->state++;
        break;
    case 1:
        ToggleBgLayer(1, 1);
        work->timer = 12;
        encEffect->state++;
        // fallthrough
    case 2:
        BgSetPosTextAndCommit(encEffect->fieldSystem->bgConfig, 1, BG_POS_OP_ADD_X, 0x18);
        work->timer--;
        if (work->timer <= 0) {
            encEffect->state++;
        }
        break;
    case 3:
        GX_SetVisibleWnd(GX_WNDMASK_W0);
        ToggleBgLayer(3, 1);
        ov01_021EFEC8(&work->interpTask, 0, 6 << 16, 4 << 12, 4);
        encEffect->state++;
        // fallthrough
    case 4:
        BgSetPosTextAndCommit(encEffect->fieldSystem->bgConfig, 1, BG_POS_OP_ADD_X, 0x18);
        if (!ov01_021EFF28(&work->interpTask)) {
            dy = work->interpTask.currentValue >> 12;
            G2_SetWnd0Position(0, 0x60 - dy, 255, 0x60 + dy);
        } else {
            GX_SetVisibleWnd(GX_WNDMASK_NONE);
            BgSetPosTextAndCommit(encEffect->fieldSystem->bgConfig, 1, BG_POS_OP_SET_X, 0);
            work->timer = 13;
            encEffect->state++;
        }
        break;
    case 5:
        work->timer--;
        if (work->timer <= 0) {
            encEffect->state++;
        }
        break;
    case 6:
        ov117_0225F420(encEffect, 1, 0xDD);
        SetBgPriority(1, 1);
        SetBgPriority(3, 2);
        G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG1, 0x3D, 0, 16);
        Sprite_SetDrawFlag(work->sprite, TRUE);
        work->timer = 0;
        encEffect->state++;
        // fallthrough
    case 7:
        fadeDone = FALSE;
        if (work->timer <= 16) {
            work->timer += 4;
            if (work->timer > 16) {
                work->timer = 16;
                fadeDone = TRUE;
            }
            G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG1, 0x3D, work->timer, 16 - work->timer);
        }
        work->spritePos.x += (2 * (0x80000 - work->spritePos.x)) / 3;
        if ((work->spritePos.x >> 12) <= 0x82) {
            work->spritePos.x = 0x80000;
            if (fadeDone == TRUE) {
                StartBrightnessTransition(8, 0, 16, 0x1E, 1);
                BG_SetMaskColor(0, 0x14A5);
                ToggleBgLayer(0, 0);
                encEffect->state++;
            }
        }
        if (work->timer > 4) {
            ToggleBgLayer(2, 1);
        }
        ScheduleSetBgPosText(encEffect->fieldSystem->bgConfig, 2, BG_POS_OP_SET_X, -((work->spritePos.x >> 12) + 8));
        Sprite_SetMatrix(work->sprite, &work->spritePos);
        break;
    case 8:
        if (IsBrightnessTransitionActive(1)) {
            work->timer = 16;
            encEffect->state++;
        }
        break;
    case 9:
        work->timer--;
        if (work->timer <= 0) {
            ov01_021EFEC8(&work->interpTask, work->spritePos.x, -(6 << 16), 8 << 10, 8);
            work->timer = 8;
            ToggleBgLayer(3, 0);
            encEffect->state++;
        }
        break;
    case 10:
        work->spritePos.x = work->interpTask.currentValue;
        dy = -((work->spritePos.x >> 12) + 8);
        if (dy < 0) {
            ScheduleSetBgPosText(encEffect->fieldSystem->bgConfig, 2, BG_POS_OP_SET_X, dy);
        } else {
            ToggleBgLayer(2, 0);
        }
        Sprite_SetMatrix(work->sprite, &work->spritePos);
        if (ov01_021EFF28(&work->interpTask)) {
            GXS_DispOff();
            BG_SetMaskColor(4, 0);
            BeginNormalPaletteFade(0, 0, 0, 0x7FFF, 4, 1, HEAP_ID_FIELD1);
            encEffect->state++;
        }
        break;
    case 11:
        if (IsPaletteFadeFinished()) {
            encEffect->state++;
        }
        break;
    case 12:
        if (encEffect->done != NULL) {
            *encEffect->done = TRUE;
        }
        ov01_021F12D0(&work->screenShake);
        work->shaking = FALSE;
        Sprite_Delete(work->sprite);
        ov01_021F06EC(&work->renderer, &work->resources);
        ov01_021F05F4(&work->renderer);
        RemoveWindow(&work->nameWindow);
        BG_ClearCharDataRange(3, 0x20, 0, HEAP_ID_FIELD1);
        BG_ClearCharDataRange(1, 0x20, 0, HEAP_ID_FIELD1);
        BgClearTilemapBufferAndCommit(encEffect->fieldSystem->bgConfig, 3);
        BgClearTilemapBufferAndCommit(encEffect->fieldSystem->bgConfig, 1);
        // frees encEffect->param (work); the DS code reads the block after this, the effect is over so nothing is left to do
        ov01_021EFCDC(encEffect, task);
        return;
    }
    if (work->shaking == TRUE) {
        ov01_021F1310(&work->screenShake, 2);
    }
    if (encEffect->state != 12) {
        SpriteList_RenderAndAnimateSprites(work->renderer.unk_00);
    }
}
#endif
