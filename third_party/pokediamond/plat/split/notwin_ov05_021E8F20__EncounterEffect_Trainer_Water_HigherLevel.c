/* EncounterEffect_Trainer_Water_HigherLevel: no Platinum/HGSS twin; hand-written from the D/P asm (Platinum source as the guide) */
#include <nitro.h>
#include <string.h>

#include "constants/heap.h"

#include "field/field_system.h"
#include "overlay005/encounter_effect.h"

#include "../notwin/ov05_021E8F20.h"

#include "bg_window.h"
#include "camera.h"
#include "gx_layers.h"
#include "heap.h"
#include "screen_fade.h"
#include "sprite.h"
#include "sys_task.h"
#include "sys_task_manager.h"

void EncounterEffect_Trainer_Water_HigherLevel(SysTask *task, void *param)
{
    EncounterEffect *encEffect = param;
    TrainerWaterHigherEncounterEffect *v1 = encEffect->param;
    BOOL v2;
    int v3;
    VecFx32 v4;
    fx32 v5;

    switch (encEffect->state) {
    case 0:
        encEffect->param = Heap_Alloc(HEAP_ID_FIELD1, sizeof(TrainerWaterHigherEncounterEffect));
        memset(encEffect->param, 0, sizeof(TrainerWaterHigherEncounterEffect));
        v1 = encEffect->param;

        v1->camera = encEffect->fieldSystem->camera;

        ScreenShakeEffect_Init(&v1->unk_210, HEAP_ID_FIELD1);
        v1->unk_23C = 14;

        EncounterEffect_InitSpriteCollection(&v1->unk_00, 3, 1);

        ov05_021E3E64(&v1->unk_00, &v1->unk_13C, 0, 1, 2, 4, 3, 600000);

        for (v3 = 0; v3 < 3; v3++) {
            v1->unk_170[v3] = ov5_021DE62C(&v1->unk_00, &v1->unk_13C, 0, 0, 0, 0);
            Sprite_SetDrawFlag(v1->unk_170[v3], FALSE);
            Sprite_SetAffineOverwriteMode(v1->unk_170[v3], 2);

            v1->unk_1F4[v3] = ov5_021DE6A4(HEAP_ID_FIELD1);
        }

        GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);

        v1->unk_20C = Window_New(HEAP_ID_FIELD1, 1);
        Window_Add(encEffect->fieldSystem->bgConfig, v1->unk_20C, 3, 0, 0, 32, 32, 0, 0);

        {
            GXRgb v6 = 0;

            Bg_LoadPalette(BG_LAYER_MAIN_3, &v6, sizeof(short), 2 * 15);
        }

        Window_FillTilemap(v1->unk_20C, 0);
        Window_ScheduleCopyToVRAM(v1->unk_20C);

        encEffect->state++;
        break;

    case 1:
        EncounterEffect_Flash(1, 16, -16, &encEffect->effectComplete, 2);
        encEffect->state++;
        break;

    case 2:
        v1->unk_23C--;

        if (v1->unk_23C == 0) {
            ScreenShakeEffect_Start(&v1->unk_210, 0, 191, (0xffff / 192) * 2, FX32_CONST(12), 800, REG_BG0HOFS_ADDR, 0, 5 - 1);
            v1->unk_21C = 1;
        }

        if (encEffect->effectComplete) {
            v1->unk_23C = 6;
            encEffect->state++;
        }

        break;

    case 3:
        v1->unk_23C--;

        if (v1->unk_23C >= 0) {
            break;
        }

        v5 = Camera_GetDistance(v1->camera);
        QuadraticInterpolationTaskFX32_Init(&v1->unk_224, v5, v5 + (-FX32_CONST(500)), -FX32_CONST(10), 16);

        LinearInterpolationTaskS32_Init(&v1->unk_1B8[0], 0, 0xffff * 1, 6);

        LinearInterpolationTaskS32_Init(&v1->unk_17C[0], 231, -32, 6);

        ov5_021DE6C4(v1->unk_1F4[0], 43, 43, 312, 0, 6, v1->unk_20C, 86, 64, 15);

        v4 = VecFx32_FromXYZ(43 * FX32_ONE, 231 * FX32_ONE, 0);
        Sprite_SetPosition(v1->unk_170[0], &v4);
        Sprite_SetDrawFlag(v1->unk_170[0], TRUE);
        v1->unk_200[0] = 1;
        encEffect->state++;
        v1->unk_23C = 4;
        break;

    case 4:
        v1->unk_23C--;

        if (v1->unk_23C >= 0) {
            break;
        }

        LinearInterpolationTaskS32_Init(&v1->unk_17C[1], 231, -32, 6);

        LinearInterpolationTaskS32_Init(&v1->unk_1B8[1], 0, 0xffff * -1, 6);

        ov5_021DE6C4(v1->unk_1F4[1], 215, 215, 312, 0, 6, v1->unk_20C, 86, 64, 15);
        v4 = VecFx32_FromXYZ(215 * FX32_ONE, 231 * FX32_ONE, 1);
        Sprite_SetPosition(v1->unk_170[1], &v4);
        Sprite_SetDrawFlag(v1->unk_170[1], TRUE);
        v1->unk_200[1] = 1;
        encEffect->state++;
        v1->unk_23C = 2;
        break;

    case 5:
        v1->unk_23C--;

        if (v1->unk_23C >= 0) {
            break;
        }

        LinearInterpolationTaskS32_Init(&v1->unk_17C[2], 231, -32, 6);

        LinearInterpolationTaskS32_Init(&v1->unk_1B8[2], 0, 0xffff * 1, 6);

        ov5_021DE6C4(v1->unk_1F4[2], 129, 129, 312, 0, 6, v1->unk_20C, 86, 64, 15);
        v4 = VecFx32_FromXYZ(129 * FX32_ONE, 231 * FX32_ONE, 2);
        Sprite_SetPosition(v1->unk_170[2], &v4);
        Sprite_SetDrawFlag(v1->unk_170[2], TRUE);
        v1->unk_200[2] = 1;

        encEffect->state++;
        break;

    case 6:
        QuadraticInterpolationTaskFX32_Update(&v1->unk_224);
        Camera_SetDistance(v1->unk_224.currentValue, v1->camera);

        if ((v1->unk_200[0] == 0) && (v1->unk_200[1] == 0) && (v1->unk_200[2] == 0)) {
            encEffect->state++;
        }

        break;

    case 7:
        SetScreenColorBrightness(DS_SCREEN_MAIN, COLOR_BLACK);
        SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_BLACK);

        if (encEffect->done != NULL) {
            *(encEffect->done) = 1;
        }

        ScreenShakeEffect_Finish(&v1->unk_210);
        v1->unk_21C = 0;

        for (v3 = 0; v3 < 3; v3++) {
            Sprite_Delete(v1->unk_170[v3]);
            ov5_021DE6BC(v1->unk_1F4[v3]);
        }

        ov5_021DE5A4(&v1->unk_00, &v1->unk_13C);
        ov5_021DE4AC(&v1->unk_00);

        Window_ClearAndCopyToVRAM(v1->unk_20C);
        Window_Remove(v1->unk_20C);
        Windows_Delete(v1->unk_20C, 1);

        Bg_ClearTilesRange(BG_LAYER_MAIN_3, 32, 0, HEAP_ID_FIELD1);
        Bg_ClearTilemap(encEffect->fieldSystem->bgConfig, 3);

        Heap_FreeExplicit(HEAP_ID_FIELD1, encEffect->param);
        SysTask_FinishAndFreeParam(task);
        return;
    }

    if (v1->unk_21C == 1) {
        ScreenShakeEffect_InvertBuffer(&v1->unk_210, 2);
    }

    for (v3 = 0; v3 < 3; v3++) {
        if (v1->unk_200[v3] == 1) {
            const VecFx32 *v7;
            VecFx32 v8;

            v2 = ov5_021DE71C(v1->unk_1F4[v3]);

            if (v2) {
                v1->unk_200[v3] = 0;
            }

            LinearInterpolationTaskS32_Update(&v1->unk_17C[v3]);
            LinearInterpolationTaskS32_Update(&v1->unk_1B8[v3]);

            Sprite_SetAffineZRotation(v1->unk_170[v3], v1->unk_1B8[v3].currentValue);

            v7 = Sprite_GetPosition(v1->unk_170[v3]);
            v8 = *v7;
            v8.y = v1->unk_17C[v3].currentValue * FX32_ONE;
            Sprite_SetPosition(v1->unk_170[v3], &v8);
        }
    }

    Window_ScheduleCopyToVRAM(v1->unk_20C);

    if (encEffect->state != 7) {
        SpriteList_Update(v1->unk_00.unk_00);
    }
}
