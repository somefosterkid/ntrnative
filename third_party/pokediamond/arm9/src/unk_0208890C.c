#include "unk_0208890C.h"

#include "global.h"

#include "MI_memory.h"
#include "bag.h"
#include "heap.h"
#include "main.h"
#include "player_data.h"
#include "poke_overlay.h"

extern struct SaveData *FieldSystem_GetSaveData(struct FieldSystem *);
extern SavePoffinData *Save_PoffinData_Get(struct SaveData *save);
extern void FieldSystem_StartChildProcess(struct FieldSystem *, struct OverlayManagerTemplate *, void *);
extern BOOL PoffinBerrySelection_Init(struct OverlayManager *, u32 *);
extern BOOL PoffinBerrySelection_Main(struct OverlayManager *, u32 *);
extern BOOL PoffinBerrySelection_Exit(struct OverlayManager *, u32 *);

const struct OverlayManagerTemplate UNK_020FD6E4 = {
    PoffinBerrySelection_Init,
    PoffinBerrySelection_Main,
    PoffinBerrySelection_Exit,
    SDK_OVERLAY_INVALID_ID,
};

struct PoffinBerrySelectionContext *sub_0208890C(u32 a0, struct SaveData *save, enum HeapID heapID, struct JournalEntry *a3) {
    struct PoffinBerrySelectionContext *ret = Heap_Alloc(heapID, sizeof(struct PoffinBerrySelectionContext));
    MI_CpuFill8(ret, 0, sizeof(struct PoffinBerrySelectionContext));

    ret->saveData = save;
    ret->poffinCase = Save_PoffinData_Get(save);
    ret->trainerInfo = Save_PlayerData_GetProfile(save);
    ret->bag = Save_Bag_Get(save);
    ret->options = Save_PlayerData_GetOptionsAddr(save);
    ret->journalEntry = a3;
    ret->isInGroup = a0;

    return ret;
}

void sub_02088950(struct FieldSystem *fieldSystem, struct PoffinBerrySelectionContext *param1) {
    FieldSystem_StartChildProcess(fieldSystem, (struct OverlayManagerTemplate *)&UNK_020FD6E4, param1);
}

struct PoffinBerrySelectionContext *sub_02088960(struct FieldSystem *fieldSystem, u32 a1, enum HeapID heapID) {
    struct SaveData *save = FieldSystem_GetSaveData(fieldSystem);
    struct PoffinBerrySelectionContext *ret = sub_0208890C(a1, save, heapID, fieldSystem->journalEntry);

    sub_02088950(fieldSystem, ret);

    return ret;
}
