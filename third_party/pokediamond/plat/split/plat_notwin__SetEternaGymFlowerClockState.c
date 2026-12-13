/* SetEternaGymFlowerClockState: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/SetEternaGymFlowerClockState.h"
#include "error_handling.h"
#include "field/field_system.h"
#include "field_message.h"
#include "field_task.h"
#include "heap.h"
#include "sound_playback.h"

BOOL ListMenuCursorCallback(FieldTask *task);
void ov06_02242C78(FieldSystem *fieldSystem, EternaGymFlowerClock *clock, u8 arg2, u32 arg3);
void ov06_02242CDC(EternaGymFlowerClock *clock, u8 x, u8 y, u16 cursor);
void ov06_02243080(EternaGymFlowerClock *clock, u32 msgID, u32 printerFlags);
void ov06_022430E0(EternaGymFlowerClock *clock);

void SetEternaGymFlowerClockState(FieldTask *taskManager, u8 x, u8 y, u16 cursor, u8 startValue, u32 param5)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskManager);
    EternaGymFlowerClock *clock;

    Sound_PlayEffect(0x67C);
    clock = Heap_Alloc(4, sizeof(EternaGymFlowerClock));
    if (clock == NULL) {
        ErrorHandling_AssertFail();
        return;
    }
    memset(clock, 0, sizeof(EternaGymFlowerClock));
    ov06_02242C78(fieldSystem, clock, startValue, param5);
    FieldMessage_AddWindow(clock->fieldSystem->bgConfig, &clock->msgWindow, 3);
    FieldMessage_DrawWindow(&clock->msgWindow, Save_PlayerData_GetOptionsAddr(clock->fieldSystem->saveData));
    ov06_02243080(clock, 10, 0);
    ov06_022430E0(clock);
    ov06_02242CDC(clock, x, y, cursor);
    FieldTask_InitCall(taskManager, ListMenuCursorCallback, clock);
}
