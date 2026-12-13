/* ov55_021D9F8C: no Platinum/HGSS twin; hand-decompiled (k2d) */
#include <nitro.h>

#include "heap.h"
#include "trainer_info.h"
#include "wifi_list.h"

#include "../notwin/ov55_021D868C.h"

/* string_template.h pulls pokemon.h (species.h ALIGN_4 fails under these flags) */
void StringTemplate_SetPlayerName(struct StringTemplate *template, u32 idx, const TrainerInfo *playerInfo);

void ov55_021DA0A4(UnkStruct_ov55_021D868C *param0, int param1);

int ov55_021D9F8C(UnkStruct_ov55_021D868C *param0, int param1)
{
    TrainerInfo *trainerInfo = TrainerInfo_New(52);

    TrainerInfo_SetName(trainerInfo, sub_0202AEF0(SaveData_GetWiFiList(param0->saveData), param0->friendSlots[param0->cursor] - 1));
    StringTemplate_SetPlayerName(param0->strTemplate, 0, trainerInfo);
    ov55_021DA0A4(param0, 28);
    Heap_Free(trainerInfo);
    param0->state = 28;

    return param1;
}
