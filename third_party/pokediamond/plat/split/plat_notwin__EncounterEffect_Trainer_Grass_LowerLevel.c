/* EncounterEffect_Trainer_Grass_LowerLevel: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov05_021E8F20.h"
#include "camera.h"
#include "constants/colors.h"
#include "constants/graphics.h"
#include "constants/heap.h"
#include "gx_layers.h"
#include "heap.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_const.h"
#include "nitro/gx/gx.h"
#include "overlay005/encounter_effect.h"
#include "screen_fade.h"
#include "sprite.h"
#include "sys_task_extensions.h"
#include "sys_task_manager.h"

void EncounterEffect_Trainer_Grass_LowerLevel(SysTask *task, void *param)
{
    EncounterEffect *encEffect = param;
    TrainerGrassLowerEncounterEffect *trainerEffect = encEffect->param;
    BOOL done;
    fx32 distance;
    int i;
    VecFx32 scale;

    switch (encEffect->state) {
    case 0:
        encEffect->param = Heap_Alloc(HEAP_ID_FIELD1, sizeof(TrainerGrassLowerEncounterEffect));
        memset(encEffect->param, 0, sizeof(TrainerGrassLowerEncounterEffect));
        trainerEffect = encEffect->param;

        trainerEffect->camera = encEffect->fieldSystem->camera;
        trainerEffect->screenSliceEfx = ScreenSliceEffect_New();

        EncounterEffect_InitSpriteCollection(&trainerEffect->unk_48, 2, 1);

        ov05_021E3E64(&trainerEffect->unk_48, &trainerEffect->unk_184, 0, 1, 5, 7, 6, 600000);

        for (i = 0; i < 2; i++) {
            trainerEffect->pokeballSprites[i] = ov5_021DE62C(&trainerEffect->unk_48, &trainerEffect->unk_184, 128 * FX32_ONE, 96 * FX32_ONE, 0, 0);
            Sprite_SetDrawFlag(trainerEffect->pokeballSprites[i], FALSE);
            Sprite_SetPriority(trainerEffect->pokeballSprites[i], i * 2);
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
        }

        break;

    case 3:
        QuadraticInterpolationTaskFX32_Init(&trainerEffect->pokeballScale, 0x29, FX32_ONE, 2, 10);

        scale = VecFx32_FromXYZ(trainerEffect->pokeballScale.currentValue, trainerEffect->pokeballScale.currentValue, trainerEffect->pokeballScale.currentValue);

        for (i = 0; i < 2; i++) {
            Sprite_SetDrawFlag(trainerEffect->pokeballSprites[i], 1);
            Sprite_SetAffineOverwriteMode(trainerEffect->pokeballSprites[i], 2);
            Sprite_SetAffineScale(trainerEffect->pokeballSprites[i], &scale);
        }

        LinearInterpolationTaskS32_Init(&trainerEffect->pokeballRotation, 0, 0xffff, 10);
        encEffect->state++;
        break;

    case 4:
        done = QuadraticInterpolationTaskFX32_Update(&trainerEffect->pokeballScale);
        scale = VecFx32_FromXYZ(trainerEffect->pokeballScale.currentValue, trainerEffect->pokeballScale.currentValue, trainerEffect->pokeballScale.currentValue);

        LinearInterpolationTaskS32_Update(&trainerEffect->pokeballRotation);

        for (i = 0; i < 2; i++) {
            Sprite_SetAffineScale(trainerEffect->pokeballSprites[i], &scale);
        }

        Sprite_SetAffineZRotation(trainerEffect->pokeballSprites[0], 0xffff & trainerEffect->pokeballRotation.currentValue);
        Sprite_SetAffineZRotation(trainerEffect->pokeballSprites[1], 0xffff & (trainerEffect->pokeballRotation.currentValue - 0x100));

        if (done == TRUE) {
            encEffect->state++;
        }

        break;

    case 5:
        EncounterEffect_ScreenSlice(encEffect, trainerEffect->screenSliceEfx, 96, 6, 0, 255 * FX32_ONE, 10 * FX32_ONE);

        Sprite_SetAnim(trainerEffect->pokeballSprites[0], 1);
        Sprite_SetAnim(trainerEffect->pokeballSprites[1], 2);

        QuadraticInterpolationTaskFX32_Init(&trainerEffect->unk_2C, 0, 255 * FX32_ONE, 10 * FX32_ONE, 6);

        distance = Camera_GetDistance(trainerEffect->camera);
        QuadraticInterpolationTaskFX32_Init(&trainerEffect->unk_1C4, distance, distance - 500 * FX32_ONE, -10 * FX32_ONE, 6);

        Sprite_SetAffineZRotation(trainerEffect->pokeballSprites[0], 0);
        Sprite_SetAffineZRotation(trainerEffect->pokeballSprites[1], 0);

        encEffect->state++;
        break;

    case 6: {
        QuadraticInterpolationTaskFX32_Update(&trainerEffect->unk_2C);

        VecFx32 leftPos = VecFx32_FromXYZ(128 * FX32_ONE - trainerEffect->unk_2C.currentValue, 96 * FX32_ONE, 0);
        VecFx32 rightPos = VecFx32_FromXYZ(128 * FX32_ONE + trainerEffect->unk_2C.currentValue, 96 * FX32_ONE, 0);

        Sprite_SetPosition(trainerEffect->pokeballSprites[0], &leftPos);
        Sprite_SetPosition(trainerEffect->pokeballSprites[1], &rightPos);

        QuadraticInterpolationTaskFX32_Update(&trainerEffect->unk_1C4);
        Camera_SetDistance(trainerEffect->unk_1C4.currentValue, trainerEffect->camera);

        if (EncounterEffect_GetHBlankFlag(encEffect)) {
            encEffect->state++;
        }
    } break;

    case 7:
        SetScreenColorBrightness(DS_SCREEN_MAIN, COLOR_BLACK);
        SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_BLACK);

        if (encEffect->done != NULL) {
            *(encEffect->done) = 1;
        }

        for (i = 0; i < 2; i++) {
            Sprite_Delete(trainerEffect->pokeballSprites[i]);
        }

        ov5_021DE5A4(&trainerEffect->unk_48, &trainerEffect->unk_184);
        ov5_021DE4AC(&trainerEffect->unk_48);
        ScreenSliceEffect_Delete(trainerEffect->screenSliceEfx);
        Heap_FreeExplicit(HEAP_ID_FIELD1, encEffect->param);
        SysTask_FinishAndFreeParam(task);
        break;
    }

    if (encEffect->state != 7) {
        SpriteList_Update(trainerEffect->unk_48.unk_00);
    }
}
