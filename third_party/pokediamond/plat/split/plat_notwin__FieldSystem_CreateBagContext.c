/* FieldSystem_CreateBagContext: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/frontier/tower_records.h"
#include "bag.h"
#include "bag_context.h"
#include "constants/heap.h"
#include "error_handling.h"
#include "field/field_system.h"

extern u8 UNK_020F2BC4;
extern u8 UNK_020F2BC8;
extern u8 *UNK_02105DB8;
Bag *Save_Bag_Get(SaveData *saveData);
void sub_0203781C(FieldSystem *fieldSystem, BattleTowerRecordsAppArgs *param1);

void *FieldSystem_CreateBagContext(FieldSystem *fieldSystem, s32 pocketType) {
    Bag *temp_r6;
    BagContext *temp_r0;

    temp_r6 = Save_Bag_Get(fieldSystem->saveData);
    switch (pocketType) {                           /* irregular */
    case 0:
        UNK_02105DB8 = &UNK_020F2BC8;
        break;
    case 1:
        UNK_02105DB8 = &UNK_020F2BC4;
        break;
    default:
        ErrorHandling_AssertFail();
        break;
    }
    temp_r0 = BagContext_CreateWithPockets(temp_r6, UNK_02105DB8, HEAP_ID_32);
    BagContext_Init(temp_r0, fieldSystem->saveData, 3U, fieldSystem->bagCursor);
    sub_0203781C(fieldSystem, (BattleTowerRecordsAppArgs *) temp_r0);
    return temp_r0;
}
