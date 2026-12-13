#include "overlay005/encounter_effect_core.h"

#include <nitro.h>
#include <string.h>

#include "constants/heap.h"
#include "generated/trainer_classes.h"
#include "generated/trainers.h"

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/encounter_effect.h"
#include "overlay005/field_motion_blur.h"
#include "overlay005/hblank_system.h"
#include "overlay005/linear_interpolation_task_fx32.h"
#include "overlay005/linear_interpolation_task_s32.h"
#include "overlay005/quadratic_interpolation_task_fx32.h"
#include "overlay005/struct_ov5_021DE47C.h"
#include "overlay005/struct_ov5_021DE5A4.h"
#include "overlay005/struct_ov5_021E52A8_sub1.h"
#include "overlay005/struct_ov5_021E52A8_sub2.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "camera.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "save_player.h"
#include "screen_fade.h"
#include "screen_scroll_manager.h"
#include "sprite.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "text.h"
#include "trainer_info.h"
#include "unk_0202419C.h"

#include "res/trainers/classes/field_encounteffect.naix"

#include "camera.h"

/* D/P EncounterEffect_EliteFourChampion: 20 states (Platinum: 15). D/P pans the camera and zooms out (Camera_* + a
   palette fade) where Platinum shows the trainer name window and the screen-split mugshot banner. */
typedef struct EliteFourChampionEncounterParam {
    s32 cameraAngleDelta;
    u8 cameraPanFrames;
    u8 trainerClass;
    u8 bannerPlttIdx;
    u8 padding_07;
} EliteFourChampionEncounterParam;

typedef struct EliteFourChampionEncounter {
    QuadraticInterpolationTaskFX32 xTask;
    QuadraticInterpolationTaskFX32 yTask;
    LinearInterpolationTaskS32 blendTask;
    UnkStruct_ov5_021DE47C spriteCollection;
    UnkStruct_ov5_021DE5A4 spriteResources[3];
    Sprite *sprites[4];
    Camera *camera;
    QuadraticInterpolationTaskFX32 cameraDistanceTask;
    CameraAngle cameraAngle;
    LinearInterpolationTaskS32 cameraAngleTask;
    u32 playerGender;
    u32 unk_268;
} EliteFourChampionEncounter;

void ov05_021E3E64(UnkStruct_ov5_021DE47C *spriteCollection, UnkStruct_ov5_021DE5A4 *resources, u32 charIdx, u32 plttCount, u32 plttIdx, u32 cellIdx, u32 animIdx, u32 resourceID);
void ov05_021E4014(Sprite *mugshotSprite, enum HeapID heapID, u32 trainerClass, u32 fraction, u16 target, u32 unk5);

BOOL EncounterEffect_EliteFourChampion(EncounterEffect *encEffect, enum HeapID heapID, const EliteFourChampionEncounterParam *param)
{
    EliteFourChampionEncounter *e4Encounter = encEffect->param;
    BOOL done;
    VecFx32 pos;
    VecFx32 scale;
    int i;
    UnkStruct_ov5_021DE5A4 *resources;
    int anim;
    fx32 distance;

    switch (encEffect->state) {
    case 0:
        encEffect->param = Heap_Alloc(heapID, sizeof(EliteFourChampionEncounter));
        memset(encEffect->param, 0, sizeof(EliteFourChampionEncounter));
        e4Encounter = encEffect->param;

        EncounterEffect_InitSpriteCollection(&e4Encounter->spriteCollection, 4, 3);

        ov05_021E3E64(&e4Encounter->spriteCollection, &e4Encounter->spriteResources[0], 22, 1, 23, 24, 25, 600000);
        ov05_021E3E64(&e4Encounter->spriteCollection, &e4Encounter->spriteResources[1], 22, 1, 23, 24, 25, 600000 + 1);
        ov05_021E3E64(&e4Encounter->spriteCollection, &e4Encounter->spriteResources[2], param->bannerPlttIdx, 0xC, 15, 16, 17, 600000 + 2);

        scale = VecFx32_FromXYZ(FX32_CONST(2.0f), FX32_CONST(2.0f), 0);

        for (i = 0; i < 4; i++) {
            if (i < (4 - 1)) {
                resources = &e4Encounter->spriteResources[i];
                anim = 0;
            } else {
                resources = &e4Encounter->spriteResources[i - 1];
                anim = 1;
            }

            e4Encounter->sprites[i] = ov5_021DE62C(&e4Encounter->spriteCollection, resources, 0, 0, 0, 0);
            Sprite_SetDrawFlag(e4Encounter->sprites[i], FALSE);
            Sprite_SetAnim(e4Encounter->sprites[i], anim);
        }

        if (FieldSystem_GetTrainerGender(encEffect->fieldSystem) == 0) {
            ov05_021E4014(e4Encounter->sprites[0], heapID, 0, 10, 0, 1);
            e4Encounter->playerGender = 0;
        } else {
            ov05_021E4014(e4Encounter->sprites[0], heapID, 1, 10, 0, 1);
            e4Encounter->playerGender = 1;
        }

        Sprite_SetAffineOverwriteMode(e4Encounter->sprites[0], AFFINE_OVERWRITE_MODE_DOUBLE);
        Sprite_SetAffineScale(e4Encounter->sprites[0], &scale);
        ov05_021E4014(e4Encounter->sprites[1], heapID, param->trainerClass, 10, 0, 1);
        Sprite_SetAffineOverwriteMode(e4Encounter->sprites[1], AFFINE_OVERWRITE_MODE_DOUBLE);
        Sprite_SetAffineScale(e4Encounter->sprites[1], &scale);
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);
        encEffect->state++;
        break;
    case 1:
        EncounterEffect_Flash(1, 16, 16, &encEffect->effectComplete, 1);
        encEffect->state++;
        break;
    case 2:
        if (encEffect->effectComplete) {
            encEffect->state++;
        }
        break;
    case 3:
        QuadraticInterpolationTaskFX32_Init(&e4Encounter->xTask, -80 * FX32_ONE, 46 * FX32_ONE, 64 * FX32_ONE, 6);
        pos = VecFx32_FromXYZ(e4Encounter->xTask.currentValue, 114 * FX32_ONE, 0);
        Sprite_SetPosition(e4Encounter->sprites[0], &pos);
        pos.y += (36 * FX32_ONE);
        pos.x += (16 * FX32_ONE);
        Sprite_SetPosition(e4Encounter->sprites[2], &pos);
        Sprite_SetDrawFlag(e4Encounter->sprites[0], TRUE);
        Sprite_SetDrawFlag(e4Encounter->sprites[2], TRUE);
        Sprite_SetAnimateFlag(e4Encounter->sprites[2], 1);
        Sprite_SetAnimSpeed(e4Encounter->sprites[2], FX32_ONE);
        encEffect->state++;
        break;
    case 4:
        done = QuadraticInterpolationTaskFX32_Update(&e4Encounter->xTask);
        pos = VecFx32_FromXYZ(e4Encounter->xTask.currentValue, 114 * FX32_ONE, 0);
        Sprite_SetPosition(e4Encounter->sprites[0], &pos);
        pos.y += (36 * FX32_ONE);
        pos.x += (16 * FX32_ONE);
        Sprite_SetPosition(e4Encounter->sprites[2], &pos);

        if (done == TRUE) {
            encEffect->state++;
        }
        break;
    case 5:
        LinearInterpolationTaskS32_Init(&e4Encounter->blendTask, 0, 16, 3);
        encEffect->state++;
        break;
    case 6:
        done = LinearInterpolationTaskS32_Update(&e4Encounter->blendTask);
        ov5_021DEF8C(&e4Encounter->blendTask.currentValue);

        if (done == TRUE) {
            EncounterEffect_BlendTrainerSpritePltt(e4Encounter->sprites[0], heapID, e4Encounter->playerGender, 0, GX_RGB(0, 0, 0));
            encEffect->state++;
        }
        break;
    case 7:
        LinearInterpolationTaskS32_Init(&e4Encounter->blendTask, 16, 0, 3);
        encEffect->state++;
        break;
    case 8:
        done = LinearInterpolationTaskS32_Update(&e4Encounter->blendTask);
        ov5_021DEF8C(&e4Encounter->blendTask.currentValue);

        if (done == TRUE) {
            encEffect->state++;
        }
        break;
    case 9:
        QuadraticInterpolationTaskFX32_Init(&e4Encounter->xTask, 336 * FX32_ONE, 208 * FX32_ONE, -64 * FX32_ONE, 6);
        pos = VecFx32_FromXYZ(e4Encounter->xTask.currentValue, 68 * FX32_ONE, 0);
        Sprite_SetPosition(e4Encounter->sprites[1], &pos);
        pos.y += (36 * FX32_ONE);
        pos.x -= (16 * FX32_ONE);
        Sprite_SetPosition(e4Encounter->sprites[3], &pos);
        Sprite_SetDrawFlag(e4Encounter->sprites[1], TRUE);
        Sprite_SetDrawFlag(e4Encounter->sprites[3], TRUE);
        Sprite_SetAnimateFlag(e4Encounter->sprites[3], 1);
        Sprite_SetAnimSpeed(e4Encounter->sprites[3], FX32_ONE);
        encEffect->state++;
        break;
    case 10:
        done = QuadraticInterpolationTaskFX32_Update(&e4Encounter->xTask);
        pos = VecFx32_FromXYZ(e4Encounter->xTask.currentValue, 68 * FX32_ONE, 0);
        Sprite_SetPosition(e4Encounter->sprites[1], &pos);
        pos.y += (36 * FX32_ONE);
        pos.x -= (16 * FX32_ONE);
        Sprite_SetPosition(e4Encounter->sprites[3], &pos);

        if (done == TRUE) {
            encEffect->state++;
        }
        break;
    case 11:
        LinearInterpolationTaskS32_Init(&e4Encounter->blendTask, 0, 16, 3);
        encEffect->state++;
        break;
    case 12:
        done = LinearInterpolationTaskS32_Update(&e4Encounter->blendTask);
        ov5_021DEF8C(&e4Encounter->blendTask.currentValue);

        if (done == TRUE) {
            EncounterEffect_BlendTrainerSpritePltt(e4Encounter->sprites[1], heapID, param->trainerClass, 0, GX_RGB(0, 0, 0));
            encEffect->state++;
        }
        break;
    case 13:
        LinearInterpolationTaskS32_Init(&e4Encounter->blendTask, 16, 0, 3);
        encEffect->state++;
        break;
    case 14:
        done = LinearInterpolationTaskS32_Update(&e4Encounter->blendTask);
        ov5_021DEF8C(&e4Encounter->blendTask.currentValue);

        if (done == TRUE) {
            encEffect->state++;
        }
        break;
    case 15:
        e4Encounter->camera = encEffect->fieldSystem->camera;
        e4Encounter->cameraAngle = Camera_GetAngle(e4Encounter->camera);
        LinearInterpolationTaskS32_Init(&e4Encounter->cameraAngleTask, e4Encounter->cameraAngle.x, e4Encounter->cameraAngle.x + param->cameraAngleDelta, param->cameraPanFrames);
        encEffect->state++;
        break;
    case 16:
        done = LinearInterpolationTaskS32_Update(&e4Encounter->cameraAngleTask);
        e4Encounter->cameraAngle.x = e4Encounter->cameraAngleTask.currentValue;
        Camera_SetAngleAroundTarget(&e4Encounter->cameraAngle, e4Encounter->camera);

        if (done == TRUE) {
            encEffect->state++;
        }
        break;
    case 17:
        distance = Camera_GetDistance(e4Encounter->camera);
        QuadraticInterpolationTaskFX32_Init(&e4Encounter->cameraDistanceTask, distance, distance - FX32_CONST(250), 0, 30);
        QuadraticInterpolationTaskFX32_Init(&e4Encounter->xTask, 0, FX32_CONST(96), 0, 30);
        QuadraticInterpolationTaskFX32_Init(&e4Encounter->yTask, 0, FX32_CONST(96), 0, 30);
        StartScreenFade(FADE_MAIN_ONLY, 0, 0, COLOR_WHITE, 30, 1, HEAP_ID_FIELD1);
        encEffect->state++;
        break;
    case 18:
        QuadraticInterpolationTaskFX32_Update(&e4Encounter->cameraDistanceTask);
        QuadraticInterpolationTaskFX32_Update(&e4Encounter->xTask);
        QuadraticInterpolationTaskFX32_Update(&e4Encounter->yTask);
        Camera_SetDistance(e4Encounter->cameraDistanceTask.currentValue, e4Encounter->camera);

        pos = VecFx32_FromXYZ(46 * FX32_ONE - e4Encounter->xTask.currentValue, e4Encounter->yTask.currentValue + 114 * FX32_ONE, 0);
        Sprite_SetPosition(e4Encounter->sprites[0], &pos);
        pos.y += (36 * FX32_ONE);
        pos.x += (16 * FX32_ONE);
        Sprite_SetPosition(e4Encounter->sprites[2], &pos);

        pos = VecFx32_FromXYZ(e4Encounter->xTask.currentValue + 208 * FX32_ONE, 68 * FX32_ONE - e4Encounter->yTask.currentValue, 0);
        Sprite_SetPosition(e4Encounter->sprites[1], &pos);
        pos.y += (36 * FX32_ONE);
        pos.x -= (16 * FX32_ONE);
        Sprite_SetPosition(e4Encounter->sprites[3], &pos);

        if (IsScreenFadeDone()) {
            encEffect->state++;
        }
        break;
    case 19:
        SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_WHITE);

        if (encEffect->done != NULL) {
            *(encEffect->done) = 1;
        }

        for (i = 0; i < 4; i++) {
            Sprite_Delete(e4Encounter->sprites[i]);
        }

        for (i = 0; i < 3; i++) {
            ov5_021DE5A4(&e4Encounter->spriteCollection, &e4Encounter->spriteResources[i]);
        }

        ov5_021DE4AC(&e4Encounter->spriteCollection);
        Heap_FreeExplicit(HEAP_ID_FIELD1, encEffect->param);
        return 1;
    }

    if (encEffect->state != 19) {
        SpriteList_Update(e4Encounter->spriteCollection.unk_00);
    }

    return 0;
}
