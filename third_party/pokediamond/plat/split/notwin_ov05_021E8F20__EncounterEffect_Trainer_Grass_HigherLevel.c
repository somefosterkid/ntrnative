/* EncounterEffect_Trainer_Grass_HigherLevel, EncounterEffect_Trainer_Water_LowerLevel: no Platinum/HGSS twin; hand-written from the D/P asm (Platinum's source as the guide) */
#include <nitro.h>
#include <string.h>

#include "constants/heap.h"

#include "field/field_system.h"
#include "overlay005/encounter_effect.h"

#include "../notwin/ov05_021E8F20.h"

#include "camera.h"
#include "gx_layers.h"
#include "heap.h"
#include "screen_fade.h"
#include "sprite.h"
#include "sys_task.h"
#include "sys_task_manager.h"

void EncounterEffect_Trainer_Grass_HigherLevel(SysTask *task, void *param)
{
    EncounterEffect *encEffect = param;
    TrainerGrassHigherEncounterEffect *v1 = encEffect->param;
    BOOL v2;
    fx32 v3;

    switch (encEffect->state) {
    case 0:
        encEffect->param = Heap_Alloc(HEAP_ID_FIELD1, sizeof(TrainerGrassHigherEncounterEffect));
        memset(encEffect->param, 0, sizeof(TrainerGrassHigherEncounterEffect));
        v1 = encEffect->param;

        v1->camera = encEffect->fieldSystem->camera;

        v1->unk_28 = ScreenSplitEffect_New();

        EncounterEffect_InitSpriteCollection(&v1->unk_2C, 2, 1);

        ov05_021E3E64(&v1->unk_2C, &v1->unk_168, 0, 1, 2, 4, 3, 600000);

        {
            int v4;

            for (v4 = 0; v4 < 2; v4++) {
                v1->unk_19C[v4] = ov5_021DE62C(&v1->unk_2C, &v1->unk_168, 128 * FX32_ONE, 0, 0, 0);
                Sprite_SetDrawFlag(v1->unk_19C[v4], FALSE);
                Sprite_SetAffineOverwriteMode(v1->unk_19C[v4], 2);
            }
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
        LinearInterpolationTaskFX32_Init(&v1->unk_00, -192 * FX32_ONE, 192 * FX32_ONE, 8);
        Sprite_SetDrawFlag(v1->unk_19C[0], 1);
        Sprite_SetDrawFlag(v1->unk_19C[1], 1);

        {
            VecFx32 v5 = VecFx32_FromXYZ((128 * FX32_ONE) - v1->unk_00.currentValue, 64 * FX32_ONE, 0);
            VecFx32 v6 = VecFx32_FromXYZ((128 * FX32_ONE) + v1->unk_00.currentValue, 128 * FX32_ONE, 0);

            Sprite_SetPosition(v1->unk_19C[0], &v5);
            Sprite_SetPosition(v1->unk_19C[1], &v6);
        }

        LinearInterpolationTaskS32_Init(&v1->unk_14, 0, 0xffff * 2, 8);

        encEffect->state++;
        break;

    case 4:
        v2 = LinearInterpolationTaskFX32_Update(&v1->unk_00);

        {
            VecFx32 v7 = VecFx32_FromXYZ((128 * FX32_ONE) - v1->unk_00.currentValue, 64 * FX32_ONE, 0);
            VecFx32 v8 = VecFx32_FromXYZ((128 * FX32_ONE) + v1->unk_00.currentValue, 128 * FX32_ONE, 0);

            Sprite_SetPosition(v1->unk_19C[0], &v7);
            Sprite_SetPosition(v1->unk_19C[1], &v8);
        }

        LinearInterpolationTaskS32_Update(&v1->unk_14);
        Sprite_SetAffineZRotation(v1->unk_19C[0], v1->unk_14.currentValue);
        Sprite_SetAffineZRotation(v1->unk_19C[1], -v1->unk_14.currentValue);

        if (v2 == 1) {
            encEffect->state++;
        }

        break;

    case 5:
        EncounterEffect_ScreenSplit(encEffect, v1->unk_28, 8, FX32_ONE * 1, FX32_ONE * 1);

        v3 = Camera_GetDistance(v1->camera);
        QuadraticInterpolationTaskFX32_Init(&v1->unk_1A8, v3, v3 + (-FX32_CONST(500)), -FX32_CONST(10), 8);

        encEffect->state++;
        break;

    case 6:
        QuadraticInterpolationTaskFX32_Update(&v1->unk_1A8);
        Camera_SetDistance(v1->unk_1A8.currentValue, v1->camera);

        if (EncounterEffect_GetHBlankFlag(encEffect) == 1) {
            encEffect->state++;
        }

        break;

    case 7:
        SetScreenColorBrightness(DS_SCREEN_MAIN, COLOR_BLACK);
        SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_BLACK);

        if (encEffect->done != NULL) {
            *(encEffect->done) = 1;
        }

        {
            int v9;

            for (v9 = 0; v9 < 2; v9++) {
                Sprite_Delete(v1->unk_19C[v9]);
            }
        }
        ov5_021DE5A4(&v1->unk_2C, &v1->unk_168);
        ov5_021DE4AC(&v1->unk_2C);
        ScreenSplitEffect_Delete(v1->unk_28);
        Heap_FreeExplicit(HEAP_ID_FIELD1, encEffect->param);
        SysTask_FinishAndFreeParam(task);
        break;
    }

    if (encEffect->state != 7) {
        SpriteList_Update(v1->unk_2C.unk_00);
    }
}

void EncounterEffect_Trainer_Water_LowerLevel(SysTask *task, void *param)
{
    EncounterEffect *v0 = param;
    TrainerWaterLowerEncounterEffect *v1 = v0->param;
    BOOL v2;
    BOOL v3;
    fx32 v4;
    int v5;
    u16 v6;

    switch (v0->state) {
    case 0:
        v0->param = Heap_Alloc(HEAP_ID_FIELD1, sizeof(TrainerWaterLowerEncounterEffect));
        memset(v0->param, 0, sizeof(TrainerWaterLowerEncounterEffect));
        v1 = v0->param;

        v1->camera = v0->fieldSystem->camera;

        ScreenShakeEffect_Init(&v1->unk_40, HEAP_ID_FIELD1);
        v1->unk_1E4 = 12;

        EncounterEffect_InitSpriteCollection(&v1->unk_50, 2, 1);

        ov05_021E3E64(&v1->unk_50, &v1->unk_18C, 0, 1, 5, 7, 6, 600000);

        for (v5 = 0; v5 < 2; v5++) {
            v1->unk_1C0[v5] = ov5_021DE62C(&v1->unk_50, &v1->unk_18C, 128 * FX32_ONE, 96 * FX32_ONE, 0, 0);
            Sprite_SetDrawFlag(v1->unk_1C0[v5], FALSE);
            Sprite_SetPriority(v1->unk_1C0[v5], v5);
        }

        GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);

        v0->state++;
        break;

    case 1:
        EncounterEffect_Flash(1, -16, -16, &v0->effectComplete, 2);
        v0->state++;
        break;

    case 2:
        v1->unk_1E4--;

        if (v1->unk_1E4 == 0) {
            ScreenShakeEffect_Start(&v1->unk_40, 0, 191, (0xffff / 192) * 2, FX32_CONST(12), 800, REG_BG0HOFS_ADDR, 0, 5 - 1);
            v1->unk_4C = 1;
        }

        if (v0->effectComplete) {
            v0->state++;
        }

        break;

    case 3:
        LinearInterpolationTaskS32_Init(&v1->unk_18, 0, 16, 8);
        G2_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3, v1->unk_18.currentValue, 16 - v1->unk_18.currentValue);

        for (v5 = 0; v5 < 2; v5++) {
            Sprite_SetDrawFlag(v1->unk_1C0[v5], 1);
            Sprite_SetAffineOverwriteMode(v1->unk_1C0[v5], 2);
            Sprite_SetExplicitOAMMode(v1->unk_1C0[v5], GX_OAM_MODE_XLU);
        }

        LinearInterpolationTaskS32_Init(&v1->unk_2C, 0, 0xffff, 8);

        v0->state++;
        break;

    case 4:
        v2 = LinearInterpolationTaskS32_Update(&v1->unk_18);
        G2_ChangeBlendAlpha(v1->unk_18.currentValue, 16 - v1->unk_18.currentValue);

        v6 = v1->unk_2C.currentValue;
        v3 = LinearInterpolationTaskS32_Update(&v1->unk_2C);

        if (v3 == 0) {
            Sprite_SetAffineZRotation(v1->unk_1C0[0], 0xffff & v1->unk_2C.currentValue);
            Sprite_SetAffineZRotation(v1->unk_1C0[1], 0xffff & v6);
        } else {
            Sprite_SetAffineZRotation(v1->unk_1C0[0], 0);
            Sprite_SetAffineZRotation(v1->unk_1C0[1], 0);
        }

        if (v2 == 1) {
            G2_BlendNone();

            for (v5 = 0; v5 < 2; v5++) {
                Sprite_SetExplicitOAMMode(v1->unk_1C0[v5], GX_OAM_MODE_NORMAL);
            }

            v0->state++;
        }

        break;

    case 5:
        QuadraticInterpolationTaskFX32_Init(&v1->unk_00, FX32_CONST(1.0f), FX32_CONST(0.01f), FX32_CONST(0.1f), 8);

        {
            VecFx32 v7 = VecFx32_FromXYZ(v1->unk_00.currentValue, v1->unk_00.currentValue, v1->unk_00.currentValue);

            for (v5 = 0; v5 < 2; v5++) {
                Sprite_SetAffineScale(v1->unk_1C0[v5], &v7);
            }
        }

        v4 = Camera_GetDistance(v1->camera);
        QuadraticInterpolationTaskFX32_Init(&v1->unk_1CC, v4, v4 + (-FX32_CONST(500)), -FX32_CONST(10), 8);

        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_UNK_24, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 8, 1, HEAP_ID_FIELD1);
        v0->state++;
        break;

    case 6:
        v2 = QuadraticInterpolationTaskFX32_Update(&v1->unk_00);
        {
            VecFx32 v8 = VecFx32_FromXYZ(v1->unk_00.currentValue, v1->unk_00.currentValue, v1->unk_00.currentValue);

            for (v5 = 0; v5 < 2; v5++) {
                Sprite_SetAffineScale(v1->unk_1C0[v5], &v8);
            }
        }

        QuadraticInterpolationTaskFX32_Update(&v1->unk_1CC);
        Camera_SetDistance(v1->unk_1CC.currentValue, v1->camera);

        if ((v2 == 1) && (IsScreenFadeDone() == TRUE)) {
            v0->state++;
        }

        break;

    case 7:
        SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_BLACK);

        if (v0->done != NULL) {
            *(v0->done) = 1;
        }

        ScreenShakeEffect_Finish(&v1->unk_40);
        v1->unk_4C = 0;

        for (v5 = 0; v5 < 2; v5++) {
            Sprite_Delete(v1->unk_1C0[v5]);
        }

        ov5_021DE5A4(&v1->unk_50, &v1->unk_18C);
        ov5_021DE4AC(&v1->unk_50);
        Heap_FreeExplicit(HEAP_ID_FIELD1, v0->param);
        SysTask_FinishAndFreeParam(task);
        return;
    }

    if (v1->unk_4C == 1) {
        ScreenShakeEffect_InvertBuffer(&v1->unk_40, 2);
    }

    if (v0->state != 7) {
        SpriteList_Update(v1->unk_50.unk_00);
    }
}
