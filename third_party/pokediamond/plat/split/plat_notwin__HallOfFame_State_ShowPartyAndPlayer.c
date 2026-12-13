/* HallOfFame_State_ShowPartyAndPlayer: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "constants/narc.h"
#include "cutscenes/hall_of_fame_dp.h"
#include "graphics.h"
#include "nitro/pad/common/pad.h"
#include "system.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

BOOL HallOfFame_IsSysTaskDone(HallOfFameMan *hallOfFameMan, int taskID);
void HallOfFame_ShowPlayerSprite(HallOfFameMan *hallOfFameMan, int taskID);
void ov69_0222E5F0(HallOfFameMan *hallOfFameMan, int taskID);
void ov69_0222E644(HallOfFameMan *hallOfFameMan, int taskID);
void ov69_0222EB4C(HallOfFameMan *hallOfFameMan);
void ov69_0222EC60(HallOfFameMan *hallOfFameMan, int taskID);
void ov69_0222F378(SysTask *task);

BOOL HallOfFame_State_ShowPartyAndPlayer(HallOfFameMan *hallOfFameMan) {
    if (hallOfFameMan->delay) {
        hallOfFameMan->delay--;
        return FALSE;
    }

    switch (hallOfFameMan->state) {
    case 0:
        GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__DENDOU_DEMO, 1, hallOfFameMan->bgConfig, 3, 0, 0, TRUE, HEAP_ID_63);
        hallOfFameMan->state++;
        break;
    case 1:
        HallOfFame_ShowPlayerSprite(hallOfFameMan, 0);
        ov69_0222E5F0(hallOfFameMan, 1);
        hallOfFameMan->state++;
        break;
    case 2:
        if (HallOfFame_IsSysTaskDone(hallOfFameMan, 0) && HallOfFame_IsSysTaskDone(hallOfFameMan, 1)) {
            hallOfFameMan->delay = 20;
            hallOfFameMan->state++;
        }
        break;
    case 3:
        ov69_0222E644(hallOfFameMan, 0);
        hallOfFameMan->state++;
        break;
    case 4:
        if (HallOfFame_IsSysTaskDone(hallOfFameMan, 0)) {
            ov69_0222EB4C(hallOfFameMan);
            hallOfFameMan->delay = 20;
            hallOfFameMan->state++;
        }
        break;
    case 5:
        ov69_0222EC60(hallOfFameMan, 0);
        hallOfFameMan->state++;
        break;
    case 6:
        if (HallOfFame_IsSysTaskDone(hallOfFameMan, 0)) {
            hallOfFameMan->delay = 20;
            hallOfFameMan->state++;
        }
        break;
    case 7:
        ov69_0222F378(hallOfFameMan->taskConfetti);
        hallOfFameMan->state++;
        break;
    case 8:
        if (gSystem.pressedKeys & (PAD_BUTTON_A | PAD_BUTTON_B)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}
