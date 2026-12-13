/* HOF_OverlayInit: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/naming_screen_dp.h"
#include "constants/heap.h"
#include "cutscenes/hall_of_fame_dp.h"
#include "generated/pokemon_data_params.h"
#include "heap.h"
#include "inlines.h"
#include "message.h"
#include "nitro/fx/fx.h"
#include "nitro/gx/gx.h"
#include "overlay_manager.h"
#include "party.h"
#include "pokemon.h"
#include "sound.h"
#include "spl_resource.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task_manager.h"
#include "system.h"

void ov69_0222DBAC(HallOfFameMan *hallOfFameMan);
void ov69_0222DD54(HallOfFameMan *hallOfFameMan);
void ov69_0222DE98(HallOfFameMan *hallOfFameMan);
SysTask *ov69_0222EDCC(HallOfFameMan *hallOfFameMan);
void ov69_0222EEBC(SysTask *task, fx16 param1, fx32 param2);
SysTask *ov69_0222F1B0(HallOfFameMan *hallOfFameMan);
void ov69_0222DB2C(SysTask *task, void *data);
SysTask *HallOfFame_ExecuteSysTaskOnVBlank(SysTaskFunc callback, void *param, int priority);

BOOL HOF_OverlayInit(ApplicationManager *appMan, int *state)
{
    HallOfFameMan *hallOfFameMan;
    int i, currentPartyCount;

    SetVBlankCallback(NULL, NULL);
    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_63, 0x30000);

    hallOfFameMan = ApplicationManager_NewData(appMan, sizeof(HallOfFameMan), HEAP_ID_63);

    hallOfFameMan->displayData = ApplicationManager_Args(appMan);
    hallOfFameMan->msgLoaderHallOfFame = MessageLoader_Init(0, 26, 312, HEAP_ID_63);
    hallOfFameMan->string_1C30 = String_Init(500, HEAP_ID_63);
    hallOfFameMan->string_1C4C = String_Init(500, HEAP_ID_63);
    hallOfFameMan->strTemplate = StringTemplate_Default(HEAP_ID_63);

    hallOfFameMan->monCount = 0;
    currentPartyCount = Party_GetCurrentCount(hallOfFameMan->displayData->party);

    for (i = 0; i < currentPartyCount; i++) {
        if (Pokemon_GetValue(Party_GetPokemonBySlotIndex(hallOfFameMan->displayData->party, i), MON_DATA_IS_EGG, NULL) == 0) {
            hallOfFameMan->slotIndexes[hallOfFameMan->monCount] = i;
            hallOfFameMan->monCount++;
        }
    }

    ov69_0222DBAC(hallOfFameMan);
    ov69_0222DD54(hallOfFameMan);
    ov69_0222DE98(hallOfFameMan);

    hallOfFameMan->taskConfetti = NULL;
    hallOfFameMan->taskSpotlights = ov69_0222EDCC(hallOfFameMan);

    ov69_0222EEBC(hallOfFameMan->taskSpotlights, -FX16_CONST(0.714f), FX32_CONST(20));
    ov69_0222EEBC(hallOfFameMan->taskSpotlights, -FX16_CONST(0.429f), FX32_CONST(60));
    ov69_0222EEBC(hallOfFameMan->taskSpotlights, -FX16_CONST(0.143f), FX32_CONST(40));
    ov69_0222EEBC(hallOfFameMan->taskSpotlights, FX16_CONST(0.143f), FX32_CONST(140));
    ov69_0222EEBC(hallOfFameMan->taskSpotlights, FX16_CONST(0.429f), FX32_CONST(120));
    ov69_0222EEBC(hallOfFameMan->taskSpotlights, FX16_CONST(0.714f), FX32_CONST(160));

    hallOfFameMan->taskConfetti = ov69_0222F1B0(hallOfFameMan);

    GX_SetDispSelect(GX_DISP_SELECT_MAIN_SUB);

    hallOfFameMan->state = 0;
    hallOfFameMan->task_1C28 = HallOfFame_ExecuteSysTaskOnVBlank(ov69_0222DB2C, hallOfFameMan, 6);

    Sound_SetSceneAndPlayBGM(SOUND_SCENE_8, 0x493, 1);

    return TRUE;
}
