/* EncounterEffect_Trainer_Cave_HigherLevel: no Platinum/HGSS twin; hand-written from the D/P asm (Platinum source as the guide) */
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

void EncounterEffect_Trainer_Cave_HigherLevel(SysTask *task, void *param)
{
    EncounterEffect *encEffect = param;
    TrainerCaveHigherEncounterEffect *v1 = encEffect->param;
    VecFx32 v2;
    BOOL v3;
    int v4;
    fx32 v5;

    switch (encEffect->state) {
    case 0:
        encEffect->param = Heap_Alloc(HEAP_ID_FIELD1, sizeof(TrainerCaveHigherEncounterEffect));
        memset(encEffect->param, 0, sizeof(TrainerCaveHigherEncounterEffect));
        v1 = encEffect->param;

        v1->camera = encEffect->fieldSystem->camera;

        EncounterEffect_InitSpriteCollection(&v1->unk_00, 3, 1);

        ov05_021E3E64(&v1->unk_00, &v1->unk_13C, 0, 1, 2, 4, 3, 600000);

        for (v4 = 0; v4 < 3; v4++) {
            v1->unk_170[v4] = ov5_021DE62C(&v1->unk_00, &v1->unk_13C, 0, -32, 0, 0);
            Sprite_SetDrawFlag(v1->unk_170[v4], FALSE);
        }

        GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);

        v1->unk_200 = Window_New(HEAP_ID_FIELD1, 1);
        Window_Add(encEffect->fieldSystem->bgConfig, v1->unk_200, 3, 0, 0, 32, 32, 0, 0);

        {
            GXRgb v6 = 0;

            Bg_LoadPalette(BG_LAYER_MAIN_3, &v6, sizeof(short), 2 * 15);
        }

        Window_FillTilemap(v1->unk_200, 0);
        Window_ScheduleCopyToVRAM(v1->unk_200);

        v1->unk_204 = ov5_021DE8F8(HEAP_ID_FIELD1);

        encEffect->state++;
        break;

    case 1:
        EncounterEffect_Flash(1, 16, -16, &encEffect->effectComplete, 2);
        encEffect->state++;
        break;

    case 2:
        if (encEffect->effectComplete) {
            encEffect->state++;
            v1->unk_224 = 0;
        }

        break;

    case 3:
        v1->unk_224--;

        if (v1->unk_224 > 0) {
            break;
        }

        LinearInterpolationTaskS32_Init(&v1->unk_17C[0], -32, 224, 5);
        v2 = VecFx32_FromXYZ(128 * FX32_ONE, -32 * FX32_ONE, 0);
        Sprite_SetPosition(v1->unk_170[0], &v2);
        Sprite_SetDrawFlag(v1->unk_170[0], 1);

        LinearInterpolationTaskS32_Init(&v1->unk_1B8[0], 0, 0xffff * 1, 5);
        Sprite_SetAffineOverwriteMode(v1->unk_170[0], 2);

        v1->unk_1F4[0] = 1;
        encEffect->state++;
        v1->unk_224 = 1;
        break;

    case 4:
        v1->unk_224--;

        if (v1->unk_224 > 0) {
            break;
        }

        LinearInterpolationTaskS32_Init(&v1->unk_17C[1], -32, 224, 5);
        v2 = VecFx32_FromXYZ(208 * FX32_ONE, -32 * FX32_ONE, 0);
        Sprite_SetPosition(v1->unk_170[1], &v2);
        Sprite_SetDrawFlag(v1->unk_170[1], 1);

        LinearInterpolationTaskS32_Init(&v1->unk_1B8[1], 0, 0xffff * -1, 5);

        Sprite_SetAffineOverwriteMode(v1->unk_170[1], 2);
        v1->unk_1F4[1] = 1;
        encEffect->state++;
        v1->unk_224 = 3;
        break;

    case 5:
        v1->unk_224--;

        if (v1->unk_224 > 0) {
            break;
        }

        LinearInterpolationTaskS32_Init(&v1->unk_17C[2], -32, 224, 5);
        v2 = VecFx32_FromXYZ(48 * FX32_ONE, -32 * FX32_ONE, 0);
        Sprite_SetPosition(v1->unk_170[2], &v2);
        Sprite_SetDrawFlag(v1->unk_170[2], 1);

        LinearInterpolationTaskS32_Init(&v1->unk_1B8[2], 0, 0xffff * 1, 5);
        Sprite_SetAffineOverwriteMode(v1->unk_170[2], 2);

        v1->unk_1F4[2] = 1;
        encEffect->state++;
        break;

    case 6:
        if ((v1->unk_1F4[0] == 0) && (v1->unk_1F4[1] == 0) && (v1->unk_1F4[2] == 0)) {
            for (v4 = 0; v4 < 3; v4++) {
                Sprite_SetDrawFlag(v1->unk_170[v4], 0);
            }

            encEffect->state++;
        }

        break;

    case 7:
        ov5_021DE948(v1->unk_204, 1, 1, v1->unk_200, 15);

        v5 = Camera_GetDistance(v1->camera);
        QuadraticInterpolationTaskFX32_Init(&v1->unk_20C, v5, v5 + (-FX32_CONST(1000)), FX32_CONST(10), 64);

        encEffect->state++;
        break;

    case 8:
        v3 = ov5_021DE988(v1->unk_204);
        Window_ScheduleCopyToVRAM(v1->unk_200);

        QuadraticInterpolationTaskFX32_Update(&v1->unk_20C);
        Camera_SetDistance(v1->unk_20C.currentValue, v1->camera);

        if (v3 == 1) {
            encEffect->state++;
        }

        break;

    case 9:
        SetScreenColorBrightness(DS_SCREEN_MAIN, COLOR_BLACK);
        SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_BLACK);

        if (encEffect->done != NULL) {
            *(encEffect->done) = 1;
        }

        for (v4 = 0; v4 < 3; v4++) {
            Sprite_Delete(v1->unk_170[v4]);
        }

        ov5_021DE5A4(&v1->unk_00, &v1->unk_13C);
        ov5_021DE4AC(&v1->unk_00);

        ov5_021DE928(v1->unk_204);

        Window_ClearAndCopyToVRAM(v1->unk_200);
        Window_Remove(v1->unk_200);
        Windows_Delete(v1->unk_200, 1);

        Bg_ClearTilesRange(BG_LAYER_MAIN_3, 32, 0, HEAP_ID_FIELD1);
        Bg_ClearTilemap(encEffect->fieldSystem->bgConfig, 3);

        Heap_FreeExplicit(HEAP_ID_FIELD1, encEffect->param);
        SysTask_FinishAndFreeParam(task);
        break;
    }

    for (v4 = 0; v4 < 3; v4++) {
        if (v1->unk_1F4[v4] == 1) {
            const VecFx32 *v7;
            VecFx32 v8;

            v3 = LinearInterpolationTaskS32_Update(&v1->unk_17C[v4]);
            LinearInterpolationTaskS32_Update(&v1->unk_1B8[v4]);

            if (v3) {
                v1->unk_1F4[v4] = 0;
            }

            v7 = Sprite_GetPosition(v1->unk_170[v4]);
            v8 = *v7;
            v8.y = v1->unk_17C[v4].currentValue * FX32_ONE;
            Sprite_SetPosition(v1->unk_170[v4], &v8);
            Sprite_SetAffineZRotation(v1->unk_170[v4], 0xffff & v1->unk_1B8[v4].currentValue);
        }
    }

    if (encEffect->state != 9) {
        SpriteList_Update(v1->unk_00.unk_00);
    }
}
