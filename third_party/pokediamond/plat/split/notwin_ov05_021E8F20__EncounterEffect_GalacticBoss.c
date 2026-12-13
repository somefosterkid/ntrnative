/* EncounterEffect_Trainer_Cave_LowerLevel, Frontier, Double, GalacticBoss: no Platinum/HGSS twin; hand-written from the D/P asm (Platinum source as the guide) */
#include <nitro.h>
#include <string.h>

#include "constants/heap.h"

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/encounter_effect.h"
#include "overlay005/hblank_system.h"

#include "../notwin/ov05_021E8F20.h"

#include "bg_window.h"
#include "camera.h"
#include "gx_layers.h"
#include "heap.h"
#include "screen_fade.h"
#include "sprite.h"
#include "sys_task.h"
#include "sys_task_manager.h"

void EncounterEffect_Frontier(SysTask *task, void *param);

void EncounterEffect_Double(SysTask *task, void *param);

void EncounterEffect_Trainer_Cave_LowerLevel(SysTask *task, void *param);

void EncounterEffect_GalacticBoss(SysTask *task, void *param)
{
    EncounterEffect *encEffect = param;
    GalacticBossEncounterEffect *v1 = encEffect->param;
    BOOL v2;

    switch (encEffect->state) {
    case 0:
        encEffect->param = Heap_Alloc(HEAP_ID_FIELD1, sizeof(GalacticBossEncounterEffect));
        memset(encEffect->param, 0, sizeof(GalacticBossEncounterEffect));
        v1 = encEffect->param;

        EncounterEffect_InitSpriteCollection(&v1->unk_08, 1, 1);

        ov05_021E3E64(&v1->unk_08, &v1->unk_144, 1, 1, 8, 10, 9, 600000);

        v1->unk_178 = ov5_021DE62C(&v1->unk_08, &v1->unk_144, 128 * FX32_ONE, 96 * FX32_ONE, 0, 0);
        Sprite_SetDrawFlag(v1->unk_178, FALSE);
        Sprite_SetExplicitOAMMode(v1->unk_178, GX_OAM_MODE_XLU);
        Sprite_SetExplicitPriority(v1->unk_178, 1);
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);

        v1->unk_04 = ov5_021DEBEC(HEAP_ID_FIELD1);

        v1->unk_00 = Window_New(HEAP_ID_FIELD1, 1);
        Window_Add(encEffect->fieldSystem->bgConfig, v1->unk_00, 3, 0, 0, 32, 32, 0, 0);

        {
            GXRgb v3 = 0;

            Bg_LoadPalette(BG_LAYER_MAIN_3, &v3, sizeof(short), 2 * 15);
        }

        Window_FillTilemap(v1->unk_00, 0);
        Window_ScheduleCopyToVRAM(v1->unk_00);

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
        LinearInterpolationTaskS32_Init(&v1->unk_190, 0, 16, 15);
        Sprite_SetDrawFlag(v1->unk_178, TRUE);
        G2_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3, v1->unk_190.currentValue, 16 - v1->unk_190.currentValue);
        encEffect->state++;
        break;

    case 4:
        v2 = LinearInterpolationTaskS32_Update(&v1->unk_190);
        G2_ChangeBlendAlpha(v1->unk_190.currentValue, 16 - v1->unk_190.currentValue);

        if (v2 == 1) {
            G2_BlendNone();
            Sprite_SetExplicitOAMMode(v1->unk_178, GX_OAM_MODE_NORMAL);
            encEffect->state++;
            v1->unk_1B8 = 16;
        }

        break;

    case 5:
        v1->unk_1B8--;

        if (v1->unk_1B8 > 0) {
            break;
        }

        LinearInterpolationTaskS32_Init(&v1->unk_17C, 0, 14, 16);
        ov5_021DEC38(v1->unk_04, 16, v1->unk_00, 15);
        encEffect->state++;
        break;

    case 6:
        LinearInterpolationTaskS32_Update(&v1->unk_17C);
        G2_SetOBJMosaicSize(v1->unk_17C.currentValue, v1->unk_17C.currentValue);

        if (ov5_021DECB8(v1->unk_04)) {
            encEffect->state++;
        }

        Window_ScheduleCopyToVRAM(v1->unk_00);
        break;

    case 7:
        SetScreenColorBrightness(DS_SCREEN_MAIN, COLOR_BLACK);
        SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_BLACK);

        ov5_021DEC18(v1->unk_04);

        if (encEffect->done != NULL) {
            *(encEffect->done) = 1;
        }

        Sprite_Delete(v1->unk_178);
        ov5_021DE5A4(&v1->unk_08, &v1->unk_144);
        ov5_021DE4AC(&v1->unk_08);

        Window_ClearAndCopyToVRAM(v1->unk_00);
        Window_Remove(v1->unk_00);
        Windows_Delete(v1->unk_00, 1);

        Bg_ClearTilesRange(BG_LAYER_MAIN_3, 32, 0, HEAP_ID_FIELD1);
        Bg_ClearTilemap(encEffect->fieldSystem->bgConfig, 3);

        G2_SetOBJMosaicSize(0, 0);

        Heap_FreeExplicit(HEAP_ID_FIELD1, encEffect->param);
        SysTask_FinishAndFreeParam(task);
        break;
    }

    if (encEffect->state != 7) {
        SpriteList_Update(v1->unk_08.unk_00);
    }
}
