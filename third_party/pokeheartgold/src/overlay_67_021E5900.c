#include "global.h"

#include "frontier_data.h"
#include "heap.h"
#include "overlay_67.h"
#include "overlay_67_app.h"
#include "overlay_manager.h"
#include "player_data.h"
#include "system.h"
#include "unk_0202D230.h"
#include "unk_02030A98.h"

BOOL ov67_021E5900(OverlayManager *man, int *state);

BOOL ov67_021E5900(OverlayManager *man, int *state) {
    Ov67App *v0;
    UnkOv67Args *v1;

    v1 = OverlayManager_GetArgs(man);
    Heap_Create(HEAP_ID_3, HEAP_ID_72, 0x20000U);
    v0 = OverlayManager_CreateAndGetData(man, sizeof(Ov67App), HEAP_ID_72);
    memset(v0, 0, sizeof(Ov67App));
    v0->isRankingsScreen = v1->unk_4;
    v0->unk_A = (s8)v1->unk_6;
    v0->options = Save_PlayerData_GetOptionsAddr(v1->saveData);
    v0->frontierSave = Save_Frontier_GetStatic(v1->saveData);
    v0->frontierData = Save_FrontierData_Get(v1->saveData);
    v0->downloadData = sub_0202D928(v1->saveData);
    v0->heapID = HEAP_ID_72;
    SetKeyRepeatTimers(4, 8);
    return 1;
}
