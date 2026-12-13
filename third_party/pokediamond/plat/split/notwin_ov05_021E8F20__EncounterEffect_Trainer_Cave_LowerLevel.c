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

void EncounterEffect_Frontier(SysTask *task, void *param);

void EncounterEffect_Double(SysTask *task, void *param);

void EncounterEffect_Trainer_Cave_LowerLevel(SysTask *task, void *param)
{
    EncounterEffect *encEffect = param;
    CaveLowerEncounterEffect *v1 = encEffect->param;
    BOOL v2;
    fx32 v3;
    VecFx32 v4;

    switch (encEffect->state) {
    case 0:
        encEffect->param = Heap_Alloc(HEAP_ID_FIELD1, sizeof(CaveLowerEncounterEffect));
        memset(encEffect->param, 0, sizeof(CaveLowerEncounterEffect));
        v1 = encEffect->param;

        v1->camera = encEffect->fieldSystem->camera;

        EncounterEffect_InitSpriteCollection(&v1->unk_5C, 1, 1);

        ov05_021E3E64(&v1->unk_5C, &v1->unk_198, 0, 1, 2, 4, 3, 600000);

        v1->unk_1CC = ov5_021DE62C(&v1->unk_5C, &v1->unk_198, 128 * FX32_ONE, -32 * FX32_ONE, 0, 0);
        Sprite_SetDrawFlag(v1->unk_1CC, FALSE);
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);

        encEffect->state++;
        break;

    case 1:
        EncounterEffect_Flash(1, -16, -16, &encEffect->effectComplete, 2);
        encEffect->state++;
        break;

    case 2:
        if (encEffect->effectComplete) {
            encEffect->state++;
        }

        break;

    case 3:
        QuadraticInterpolationTaskFX32_Init(&v1->unk_00, 0, 256 * FX32_ONE, 2 * FX32_ONE, 12);
        Sprite_SetDrawFlag(v1->unk_1CC, 1);

        QuadraticInterpolationTaskFX32_Init(&v1->unk_18, FX32_CONST(0.10f), FX32_CONST(2.0f), FX32_CONST(0.0f), 12);

        QuadraticInterpolationTaskFX32_Init(&v1->unk_30, FX32_CONST(0.10f), FX32_CONST(2.0f), FX32_CONST(0.0f), 12);

        v4 = VecFx32_FromXYZ(v1->unk_18.currentValue, v1->unk_30.currentValue, 0);
        Sprite_SetAffineScaleEx(v1->unk_1CC, &v4, 2);

        LinearInterpolationTaskS32_Init(&v1->unk_48, 0, 0xffff * 1, 12);
        encEffect->state++;
        break;

    case 4:
        v2 = QuadraticInterpolationTaskFX32_Update(&v1->unk_00);
        {
            VecFx32 v5 = VecFx32_FromXYZ(128 * FX32_ONE, (-32 * FX32_ONE) + (v1->unk_00.currentValue), 0);

            Sprite_SetPosition(v1->unk_1CC, &v5);
        }
        QuadraticInterpolationTaskFX32_Update(&v1->unk_18);
        QuadraticInterpolationTaskFX32_Update(&v1->unk_30);
        v4 = VecFx32_FromXYZ(v1->unk_18.currentValue, v1->unk_30.currentValue, 0);
        Sprite_SetAffineScale(v1->unk_1CC, &v4);

        LinearInterpolationTaskS32_Update(&v1->unk_48);
        Sprite_SetAffineZRotation(v1->unk_1CC, v1->unk_48.currentValue);

        if (v2 == 1) {
            Sprite_SetDrawFlag(v1->unk_1CC, 0);
            encEffect->state++;
        }

        break;

    case 5:
        HBlankSystem_Stop(encEffect->fieldSystem->unk_04->hBlankSystem);

        v3 = Camera_GetDistance(v1->camera);
        QuadraticInterpolationTaskFX32_Init(&v1->unk_1D4, v3, v3 + (-FX32_CONST(1000)), FX32_CONST(10), 8);

        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_TOP_HALF_CIRCLE_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 8, 1, HEAP_ID_FIELD1);
        encEffect->state++;
        break;

    case 6:
        QuadraticInterpolationTaskFX32_Update(&v1->unk_1D4);
        Camera_SetDistance(v1->unk_1D4.currentValue, v1->camera);

        if (IsScreenFadeDone()) {
            encEffect->state++;
        }

        break;

    case 7:
        SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_BLACK);

        HBlankSystem_Start(encEffect->fieldSystem->unk_04->hBlankSystem);

        if (encEffect->done != NULL) {
            *(encEffect->done) = 1;
        }

        Sprite_Delete(v1->unk_1CC);
        ov5_021DE5A4(&v1->unk_5C, &v1->unk_198);
        ov5_021DE4AC(&v1->unk_5C);
        Heap_FreeExplicit(HEAP_ID_FIELD1, encEffect->param);
        SysTask_FinishAndFreeParam(task);
        break;
    }

    if (encEffect->state != 7) {
        SpriteList_Update(v1->unk_5C.unk_00);
    }
}
