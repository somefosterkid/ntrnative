/* EncounterEffect_GalacticGrunt: no Platinum/HGSS twin; hand-written from the D/P asm (Platinum source as the guide) */
#include <nitro.h>
#include <string.h>

#include "constants/heap.h"

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/encounter_effect.h"
#include "overlay005/hblank_system.h"

#include "../notwin/ov05_021E8F20.h"

#include "gx_layers.h"
#include "heap.h"
#include "screen_fade.h"
#include "sprite.h"
#include "sys_task.h"
#include "sys_task_manager.h"

void EncounterEffect_GalacticGrunt(SysTask *task, void *param)
{
    EncounterEffect *encEffect = param;
    GalacticGruntEncounterEffect *v1 = encEffect->param;
    BOOL v2;
    int v3;
    VecFx32 v4;
    VecFx32 v5;

    switch (encEffect->state) {
    case 0:
        encEffect->param = Heap_Alloc(HEAP_ID_FIELD1, sizeof(GalacticGruntEncounterEffect));
        memset(encEffect->param, 0, sizeof(GalacticGruntEncounterEffect));
        v1 = encEffect->param;

        EncounterEffect_InitSpriteCollection(&v1->unk_00, 6, 1);

        ov05_021E3E64(&v1->unk_00, &v1->unk_13C, 0, 1, 2, 4, 3, 600000);

        for (v3 = 0; v3 < 6; v3++) {
            v1->unk_170[v3] = ov5_021DE62C(&v1->unk_00, &v1->unk_13C, 0, 0, 0, 0);
            Sprite_SetDrawFlag(v1->unk_170[v3], FALSE);
        }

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
            v1->unk_3C8 = 0;
            v1->unk_3CC = ov05_021F7A38[v1->unk_3C8][6];
        }

        break;

    case 3:
        v1->unk_3CC--;

        if (v1->unk_3CC < 0) {
            QuadraticInterpolationTaskFX32_Init(&v1->unk_218[v1->unk_3C8], ov05_021F7A38[v1->unk_3C8][0], ov05_021F7A38[v1->unk_3C8][1], ov05_021F7A38[v1->unk_3C8][2], 8);

            QuadraticInterpolationTaskFX32_Init(&v1->unk_2A8[v1->unk_3C8], ov05_021F7A38[v1->unk_3C8][3], ov05_021F7A38[v1->unk_3C8][4], ov05_021F7A38[v1->unk_3C8][5], 8);

            QuadraticInterpolationTaskFX32_Init(&v1->unk_188[v1->unk_3C8], FX32_CONST(2.0f), FX32_CONST(0.01f), -FX32_CONST(0.40f), 8);

            LinearInterpolationTaskS32_Init(&v1->unk_338[v1->unk_3C8], 0, ov05_021F7A38[v1->unk_3C8][7], 8);

            Sprite_SetDrawFlag(v1->unk_170[v1->unk_3C8], TRUE);
            v4 = VecFx32_FromXYZ(ov05_021F7A38[v1->unk_3C8][0], ov05_021F7A38[v1->unk_3C8][3], 0);
            Sprite_SetPosition(v1->unk_170[v1->unk_3C8], &v4);
            v5 = VecFx32_FromXYZ(FX32_CONST(2.0f), FX32_CONST(2.0f), 0);
            Sprite_SetAffineScaleEx(v1->unk_170[v1->unk_3C8], &v5, 2);

            v1->unk_3B0[v1->unk_3C8] = 1;

            v1->unk_3C8++;

            if (v1->unk_3C8 >= 6) {
                encEffect->state++;
            } else {
                v1->unk_3CC = ov05_021F7A38[v1->unk_3C8][6];
            }
        }

        break;

    case 4:
        if (v1->unk_3B0[6 - 1] == 0) {
            encEffect->state++;
        }

        break;

    case 5:
        HBlankSystem_Stop(encEffect->fieldSystem->unk_04->hBlankSystem);

        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_UNK_34, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 12, 1, HEAP_ID_FIELD1);
        encEffect->state++;
        break;

    case 6:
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

        for (v3 = 0; v3 < 6; v3++) {
            Sprite_Delete(v1->unk_170[v3]);
        }

        ov5_021DE5A4(&v1->unk_00, &v1->unk_13C);
        ov5_021DE4AC(&v1->unk_00);

        Heap_FreeExplicit(HEAP_ID_FIELD1, encEffect->param);
        SysTask_FinishAndFreeParam(task);
        break;
    }

    for (v3 = 0; v3 < 6; v3++) {
        if (v1->unk_3B0[v3] == 1) {
            v2 = QuadraticInterpolationTaskFX32_Update(&v1->unk_218[v3]);
            QuadraticInterpolationTaskFX32_Update(&v1->unk_2A8[v3]);
            QuadraticInterpolationTaskFX32_Update(&v1->unk_188[v3]);
            LinearInterpolationTaskS32_Update(&v1->unk_338[v3]);

            if (v2) {
                v1->unk_3B0[v3] = 0;
                Sprite_SetDrawFlag(v1->unk_170[v3], FALSE);
            }

            v4 = VecFx32_FromXYZ(v1->unk_218[v3].currentValue, v1->unk_2A8[v3].currentValue, 0);
            Sprite_SetPosition(v1->unk_170[v3], &v4);
            v5 = VecFx32_FromXYZ(v1->unk_188[v3].currentValue, v1->unk_188[v3].currentValue, 0);
            Sprite_SetAffineScale(v1->unk_170[v3], &v5);
            Sprite_SetAffineZRotation(v1->unk_170[v3], v1->unk_338[v3].currentValue);
        }
    }

    if (encEffect->state != 7) {
        SpriteList_Update(v1->unk_00.unk_00);
    }
}
