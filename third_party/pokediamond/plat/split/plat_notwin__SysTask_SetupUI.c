/* SysTask_SetupUI: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_display.h"
#include "battle/battle_system.h"
#include "battle_anim/ov12_02237EFC.h"
#include "battle_anim/struct_ov12_02237F38.h"
#include "bg_window.h"
#include "constants/battle.h"
#include "constants/graphics.h"
#include "constants/heap.h"
#include "heap.h"
#include "palette.h"
#include "sound_playback.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "unk_0201567C.h"

void SysTask_SetupUI(SysTask *task, void *data);
extern const u8 sTerrainFlashAnimIDs[];
extern const int sFadeTargets[];

void SysTask_SetupUI(SysTask *task, void *data)
{
    UISetupTaskData *uiSetupTaskData = (UISetupTaskData *)data;
    BgConfig *bgConfig = BattleSystem_GetBgConfig(uiSetupTaskData->battleSys);
    PaletteData *paletteData = BattleSystem_GetPaletteData(uiSetupTaskData->battleSys);
    int terrain = BattleSystem_GetTerrain(uiSetupTaskData->battleSys);
    int fadeTarget = sFadeTargets[BattleSystem_GetBackground(uiSetupTaskData->battleSys)];

    uiSetupTaskData->frameCount++;

    switch (uiSetupTaskData->step) {
    case 0:
        uiSetupTaskData->step++;
        break;
    case 1:
        if (PaletteData_GetSelectedBuffersMask(paletteData) == 0) {
            ParticleEffectTemplate particleEffectTemplate;
            u8 animID;

            uiSetupTaskData->animContext = ov12_02237EFC(HEAP_ID_BATTLE, NULL);

            animID = sTerrainFlashAnimIDs[terrain];
            particleEffectTemplate.resourceID = animID;
            particleEffectTemplate.cameraProjection = 1;

            uiSetupTaskData->animObjects[0] = ov12_02237F38(uiSetupTaskData->animContext, &particleEffectTemplate);

            particleEffectTemplate.resourceID = animID + 1;
            particleEffectTemplate.cameraProjection = 1;

            uiSetupTaskData->animObjects[1] = ov12_02237F38(uiSetupTaskData->animContext, &particleEffectTemplate);

            ov12_02238004(uiSetupTaskData->animObjects[0]);
            Sound_PlayEffect(SEQ_SE_DP_PASA2_sseq);

            uiSetupTaskData->step++;
        }
        break;
    case 2:
        if (uiSetupTaskData->frameCount == 10) {
            PaletteData_StartFade(paletteData, PLTTBUF_MAIN_BG_F, 0xF3FF, 0, 0, 16, fadeTarget);
            PaletteData_StartFade(paletteData, PLTTBUF_MAIN_OBJ_F, 0x3FFF, 0, 0, 16, fadeTarget);
        }

        if (uiSetupTaskData->frameCount == 20) {
            ov12_02238004(uiSetupTaskData->animObjects[1]);
        }

        if (uiSetupTaskData->frameCount == 23) {
            Sound_PlayEffect(SEQ_SE_DP_PASA3_sseq);
        }

        if (uiSetupTaskData->frameCount == 28) {
            MI_CpuCopy16(BattleSystem_GetSavedBgPalettes(uiSetupTaskData->battleSys), PaletteData_GetUnfadedBuffer(paletteData, 0), PALETTE_SIZE_BYTES * 7);

            if (BattleSystem_GetBattleType(uiSetupTaskData->battleSys) == BATTLE_TYPE_AI_PARTNER) {
                MI_CpuCopy16(BattleSystem_GetSavedObjPalettes(uiSetupTaskData->battleSys), PaletteData_GetUnfadedBuffer(paletteData, 2), PALETTE_SIZE_BYTES * 5);
            } else if (BattleSystem_GetBattleType(uiSetupTaskData->battleSys) & BATTLE_TYPE_DOUBLES) {
                MI_CpuCopy16(BattleSystem_GetSavedObjPalettes(uiSetupTaskData->battleSys), PaletteData_GetUnfadedBuffer(paletteData, 2), PALETTE_SIZE_BYTES * 7);
            } else if (BattleSystem_GetBattleType(uiSetupTaskData->battleSys) & BATTLE_TYPE_TRAINER) {
                MI_CpuCopy16(BattleSystem_GetSavedObjPalettes(uiSetupTaskData->battleSys), PaletteData_GetUnfadedBuffer(paletteData, 2), PALETTE_SIZE_BYTES * 5);
            } else {
                MI_CpuCopy16(BattleSystem_GetSavedObjPalettes(uiSetupTaskData->battleSys), PaletteData_GetUnfadedBuffer(paletteData, 2), PALETTE_SIZE_BYTES * 4);
            }

            PaletteData_StartFade(paletteData, PLTTBUF_MAIN_BG_F, 0xF3FF, 0, 16, 0, fadeTarget);
            PaletteData_StartFade(paletteData, PLTTBUF_MAIN_OBJ_F, 0x3FFF, 0, 16, 0, fadeTarget);
            PaletteData_StartFade(paletteData, PLTTBUF_SUB_BG_F | PLTTBUF_SUB_OBJ_F, 0xFFFF, 0, 16, 0, fadeTarget);
        }

        if (uiSetupTaskData->frameCount == 50) {
            PaletteData_StartFade(paletteData, PLTTBUF_MAIN_BG_F, 0xC00, 0, 16, 0, 0);
            uiSetupTaskData->step++;
        }
        break;
    case 3:
        if (ov12_0223802C(uiSetupTaskData->animObjects[1]) == 0) {
            ov12_02237F74(uiSetupTaskData->animContext);
            uiSetupTaskData->step++;
        }
        break;
    case 4:
        sub_02015738(BattleSystem_GetPaletteAnimator(uiSetupTaskData->battleSys), 0);
        Heap_Free(data);
        SysTask_Done(task);
        break;
    case 5:
        ov12_02237F98(uiSetupTaskData->animContext);
        ov12_02237F74(uiSetupTaskData->animContext);
        uiSetupTaskData->step++;
    case 6:
        MI_CpuCopy16(BattleSystem_GetSavedBgPalettes(uiSetupTaskData->battleSys), PaletteData_GetUnfadedBuffer(paletteData, 0), PALETTE_SIZE_BYTES * 7);

        if (BattleSystem_GetBattleType(uiSetupTaskData->battleSys) == BATTLE_TYPE_AI_PARTNER) {
            MI_CpuCopy16(BattleSystem_GetSavedObjPalettes(uiSetupTaskData->battleSys), PaletteData_GetUnfadedBuffer(paletteData, 2), PALETTE_SIZE_BYTES * 5);
        } else if (BattleSystem_GetBattleType(uiSetupTaskData->battleSys) & BATTLE_TYPE_DOUBLES) {
            MI_CpuCopy16(BattleSystem_GetSavedObjPalettes(uiSetupTaskData->battleSys), PaletteData_GetUnfadedBuffer(paletteData, 2), PALETTE_SIZE_BYTES * 7);
        } else if (BattleSystem_GetBattleType(uiSetupTaskData->battleSys) & BATTLE_TYPE_TRAINER) {
            MI_CpuCopy16(BattleSystem_GetSavedObjPalettes(uiSetupTaskData->battleSys), PaletteData_GetUnfadedBuffer(paletteData, 2), PALETTE_SIZE_BYTES * 5);
        } else {
            MI_CpuCopy16(BattleSystem_GetSavedObjPalettes(uiSetupTaskData->battleSys), PaletteData_GetUnfadedBuffer(paletteData, 2), PALETTE_SIZE_BYTES * 4);
        }

        PaletteData_StartFade(paletteData, PLTTBUF_MAIN_BG_F, 0xFFFF, 0, 0, 0, 0x7FFF);
        PaletteData_StartFade(paletteData, PLTTBUF_MAIN_OBJ_F, 0x3FFF, 0, 0, 0, 0xFFFF);
        PaletteData_StartFade(paletteData, PLTTBUF_SUB_BG_F | PLTTBUF_SUB_OBJ_F, 0xFFFF, 0, 0, 0, 0x7FFF);
        uiSetupTaskData->step = 4;
        break;
    }
}
