/* EncounterEffect_Trainer_Cave_LowerLevel, Frontier, Double: no Platinum/HGSS twin; hand-written from the D/P asm (Platinum source as the guide) */
#include <nitro.h>
#include <string.h>

#include "constants/heap.h"

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/encounter_effect.h"
#include "overlay005/hblank_system.h"

#include "../notwin/ov05_021E8F20.h"

#include "camera.h"
#include "gx_layers.h"
#include "heap.h"
#include "screen_fade.h"
#include "sprite.h"
#include "sys_task.h"
#include "sys_task_manager.h"

void EncounterEffect_Frontier(SysTask *task, void *param)
{
    EncounterEffect *encEffect = param;
    FrontierEncounterEffect *v1 = encEffect->param;
    BOOL v2;

    switch (encEffect->state) {
    case 0:
        encEffect->param = Heap_Alloc(HEAP_ID_FIELD1, sizeof(FrontierEncounterEffect));
        memset(encEffect->param, 0, sizeof(FrontierEncounterEffect));
        v1 = encEffect->param;

        EncounterEffect_InitSpriteCollection(&v1->unk_2C, 1, 1);

        ov05_021E3E64(&v1->unk_2C, &v1->unk_168, 0, 1, 5, 7, 6, 600000);

        v1->unk_19C = ov5_021DE62C(&v1->unk_2C, &v1->unk_168, 128 * FX32_ONE, 96 * FX32_ONE, 0, 0);
        Sprite_SetDrawFlag(v1->unk_19C, FALSE);
        Sprite_SetExplicitOAMMode(v1->unk_19C, GX_OAM_MODE_XLU);
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);

        encEffect->state++;
        break;

    case 1:
        EncounterEffect_Flash(1, 16, -16, &encEffect->effectComplete, 2);
        encEffect->state++;
        break;

    case 2:
        if (encEffect->effectComplete) {
            encEffect->state++;
        }

        break;

    case 3:
        LinearInterpolationTaskS32_Init(&v1->unk_00, 0, 16, 12);
        G2_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3, v1->unk_00.currentValue, 16 - v1->unk_00.currentValue);

        Sprite_SetDrawFlag(v1->unk_19C, 1);
        encEffect->state++;
        break;

    case 4:
        v2 = LinearInterpolationTaskS32_Update(&v1->unk_00);
        G2_ChangeBlendAlpha(v1->unk_00.currentValue, 16 - v1->unk_00.currentValue);

        if (v2 == 1) {
            G2_BlendNone();
            Sprite_SetExplicitOAMMode(v1->unk_19C, GX_OAM_MODE_NORMAL);
            encEffect->state++;
        }

        break;

    case 5:
        QuadraticInterpolationTaskFX32_Init(&v1->unk_14, FX32_CONST(1.0f), FX32_CONST(0.1f), 1, 6);

        Sprite_SetAffineOverwriteMode(v1->unk_19C, 2);
        {
            VecFx32 v3 = VecFx32_FromXYZ(v1->unk_14.currentValue, v1->unk_14.currentValue, v1->unk_14.currentValue);

            Sprite_SetAffineScale(v1->unk_19C, &v3);
        }

        HBlankSystem_Stop(encEffect->fieldSystem->unk_04->hBlankSystem);
        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_CIRCLE_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 6, 1, HEAP_ID_FIELD1);
        encEffect->state++;
        break;

    case 6:
        v2 = QuadraticInterpolationTaskFX32_Update(&v1->unk_14);
        {
            VecFx32 v4 = VecFx32_FromXYZ(v1->unk_14.currentValue, v1->unk_14.currentValue, v1->unk_14.currentValue);

            Sprite_SetAffineScale(v1->unk_19C, &v4);
        }

        if ((v2 == 1) && (IsScreenFadeDone() == TRUE)) {
            encEffect->state++;
        }

        break;

    case 7:
        SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_BLACK);

        HBlankSystem_Start(encEffect->fieldSystem->unk_04->hBlankSystem);

        if (encEffect->done != NULL) {
            *(encEffect->done) = 1;
        }

        Sprite_Delete(v1->unk_19C);
        ov5_021DE5A4(&v1->unk_2C, &v1->unk_168);
        ov5_021DE4AC(&v1->unk_2C);
        Heap_FreeExplicit(HEAP_ID_FIELD1, encEffect->param);
        SysTask_FinishAndFreeParam(task);
        break;
    }

    if (encEffect->state != 7) {
        SpriteList_Update(v1->unk_2C.unk_00);
    }
}

void EncounterEffect_Double(SysTask *task, void *param)
{
    EncounterEffect *encEffect = param;
    DoubleEncounterEffect *v1 = encEffect->param;
    BOOL v2;
    int v3;
    VecFx32 v4;

    switch (encEffect->state) {
    case 0:
        encEffect->param = Heap_Alloc(HEAP_ID_FIELD1, sizeof(DoubleEncounterEffect));
        memset(encEffect->param, 0, sizeof(DoubleEncounterEffect));
        v1 = encEffect->param;

        EncounterEffect_InitSpriteCollection(&v1->unk_00, 4, 1);

        ov05_021E3E64(&v1->unk_00, &v1->unk_13C, 0, 1, 2, 4, 3, 600000);

        for (v3 = 0; v3 < 4; v3++) {
            v1->unk_170[v3] = ov5_021DE62C(&v1->unk_00, &v1->unk_13C, 128 * FX32_ONE, 96 * FX32_ONE, 0, 0);
            Sprite_SetDrawFlag(v1->unk_170[v3], FALSE);
        }

        GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);

        encEffect->state++;
        break;

    case 1:
        EncounterEffect_Flash(1, 16, -16, &encEffect->effectComplete, 2);
        encEffect->state++;
        break;

    case 2:
        if (encEffect->effectComplete) {
            encEffect->state++;
        }

        break;

    case 3:
        QuadraticInterpolationTaskFX32_Init(&v1->unk_180[0], 0, 128 * FX32_ONE, FX32_CONST(0.1f), 4);
        QuadraticInterpolationTaskFX32_Init(&v1->unk_180[1], 0, 160 * FX32_ONE, FX32_CONST(0.1f), 4);

        for (v3 = 0; v3 < 4; v3++) {
            Sprite_SetDrawFlag(v1->unk_170[v3], TRUE);
        }

        encEffect->state++;
        break;

    case 4:
        for (v3 = 0; v3 < 2; v3++) {
            v2 = QuadraticInterpolationTaskFX32_Update(&v1->unk_180[v3]);
        }

        v4 = VecFx32_FromXYZ(128 * FX32_ONE, (96 * FX32_ONE) - v1->unk_180[0].currentValue, 0);
        Sprite_SetPosition(v1->unk_170[0], &v4);

        v4 = VecFx32_FromXYZ(128 * FX32_ONE, (96 * FX32_ONE) + v1->unk_180[0].currentValue, 0);
        Sprite_SetPosition(v1->unk_170[1], &v4);

        v4 = VecFx32_FromXYZ((128 * FX32_ONE) - v1->unk_180[1].currentValue, 96 * FX32_ONE, 0);
        Sprite_SetPosition(v1->unk_170[2], &v4);

        v4 = VecFx32_FromXYZ((128 * FX32_ONE) + v1->unk_180[1].currentValue, 96 * FX32_ONE, 0);
        Sprite_SetPosition(v1->unk_170[3], &v4);

        if (v2 == 1) {
            encEffect->state++;
        }

        break;

    case 5:
        HBlankSystem_Stop(encEffect->fieldSystem->unk_04->hBlankSystem);
        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_UNK_34, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 8, 1, HEAP_ID_FIELD1);
        encEffect->state++;
        break;

    case 6:
        if (IsScreenFadeDone() == TRUE) {
            encEffect->state++;
        }

        break;

    case 7:
        SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_BLACK);

        HBlankSystem_Start(encEffect->fieldSystem->unk_04->hBlankSystem);

        if (encEffect->done != NULL) {
            *(encEffect->done) = 1;
        }

        for (v3 = 0; v3 < 4; v3++) {
            Sprite_Delete(v1->unk_170[v3]);
        }

        ov5_021DE5A4(&v1->unk_00, &v1->unk_13C);
        ov5_021DE4AC(&v1->unk_00);
        Heap_FreeExplicit(HEAP_ID_FIELD1, encEffect->param);
        SysTask_FinishAndFreeParam(task);
        break;
    }

    if (encEffect->state != 7) {
        SpriteList_Update(v1->unk_00.unk_00);
    }
}

void EncounterEffect_Trainer_Cave_LowerLevel(SysTask *task, void *param);
