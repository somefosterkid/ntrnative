#include <nitro.h>

#include "constants/menu.h"

#include "bg_window.h"
#include "billboard.h"
#include "game_records.h"
#include "list_menu.h"
#include "menu.h"
#include "notwin/ov06_02242EC0.h"
#include "savedata.h"

void ov06_02242F14(UnkStruct_ov06_02242F14 *arg0, s8 arg1);

void ov06_0223AEF8(Billboard *billboard, fx32 scaleX);

void ov06_02242FEC(UnkStruct_ov06_02242F54 *menu);

u16 ov06_02243408(SaveData *saveData, int index)
{
    if (index == 5) {
        return 0;
    }

    return GameRecords_GetRecordValue(SaveData_GetGameRecords(saveData), 0x36 + index * 2);
}
