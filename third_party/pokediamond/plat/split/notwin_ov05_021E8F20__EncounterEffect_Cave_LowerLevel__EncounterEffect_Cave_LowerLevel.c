/* EncounterEffect_Cave_LowerLevel, EncounterEffect_Cave_HigherLevel: no Platinum/HGSS twin; hand-written from the D/P asm (Platinum's source as the guide) */
#include <nitro.h>
#include <string.h>

#include "constants/heap.h"

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/encounter_effect.h"
#include "overlay005/hblank_system.h"

#include "../notwin/ov05_021E8F20.h"

#include "camera.h"
#include "heap.h"
#include "screen_fade.h"
#include "sys_task.h"
#include "sys_task_manager.h"

void EncounterEffect_Cave_LowerLevel(SysTask *task, void *param)
{
    EncounterEffect *encEffect = param;
    CaveEncounterEffect *cave = encEffect->param;

    switch (encEffect->state) {
    case 0:
        encEffect->param = Heap_Alloc(HEAP_ID_FIELD1, sizeof(CaveEncounterEffect));
        memset(encEffect->param, 0, sizeof(CaveEncounterEffect));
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
        HBlankSystem_Stop(encEffect->fieldSystem->unk_04->hBlankSystem);
        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_CIRCLE_OUT, FADE_TYPE_CIRCLE_OUT, COLOR_BLACK, 12, 1, HEAP_ID_FIELD1);

        cave->camera = encEffect->fieldSystem->camera;

        {
            fx32 distance = Camera_GetDistance(cave->camera);

            QuadraticInterpolationTaskFX32_Init(&cave->camInterpolation, distance, distance + (-FX32_CONST(400)), -FX32_CONST(2), 12);
        }

        encEffect->state++;
        break;

    case 4:
        QuadraticInterpolationTaskFX32_Update(&cave->camInterpolation);
        Camera_SetDistance(cave->camInterpolation.currentValue, cave->camera);

        if (IsScreenFadeDone()) {
            encEffect->state++;
        }

        break;

    case 5:
        HBlankSystem_Start(encEffect->fieldSystem->unk_04->hBlankSystem);

        if (encEffect->done != NULL) {
            *(encEffect->done) = 1;
        }

        Heap_FreeExplicit(HEAP_ID_FIELD1, encEffect->param);
        SysTask_FinishAndFreeParam(task);
        SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_BLACK);
        break;
    }
}

void EncounterEffect_Cave_HigherLevel(SysTask *task, void *param)
{
    EncounterEffect *encEffect = param;
    CaveEncounterEffect *cave = encEffect->param;

    switch (encEffect->state) {
    case 0:
        encEffect->param = Heap_Alloc(HEAP_ID_FIELD1, sizeof(CaveEncounterEffect));
        memset(encEffect->param, 0, sizeof(CaveEncounterEffect));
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
        HBlankSystem_Stop(encEffect->fieldSystem->unk_04->hBlankSystem);
        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_CIRCLE_OUT, FADE_TYPE_CIRCLE_OUT, COLOR_BLACK, 12, 1, HEAP_ID_FIELD1);

        cave->camera = encEffect->fieldSystem->camera;

        {
            fx32 distance = Camera_GetDistance(cave->camera);

            QuadraticInterpolationTaskFX32_Init(&cave->camInterpolation, distance, distance + (-FX32_CONST(800)), -FX32_CONST(5), 12);
        }

        encEffect->state++;
        break;

    case 4:
        QuadraticInterpolationTaskFX32_Update(&cave->camInterpolation);
        Camera_SetDistance(cave->camInterpolation.currentValue, cave->camera);

        if (IsScreenFadeDone()) {
            encEffect->state++;
        }

        break;

    case 5:
        HBlankSystem_Start(encEffect->fieldSystem->unk_04->hBlankSystem);

        if (encEffect->done != NULL) {
            *(encEffect->done) = 1;
        }

        Heap_FreeExplicit(HEAP_ID_FIELD1, encEffect->param);
        SysTask_FinishAndFreeParam(task);
        SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_BLACK);
        break;
    }
}
