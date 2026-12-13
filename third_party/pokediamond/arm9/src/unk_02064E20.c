#include "unk_02064E20.h"

#include "global.h"

#include "scrcmd.h"
#include "unk_02024E64.h"
#include "unk_02025484.h"

void KeepSafariTrain(struct FieldSystem *fieldSystem) {
    struct unk_2025484 *r4 = (struct unk_2025484 *)MiscSaveBlock_GetPersistedMapFeatures(FieldSystem_GetSaveData(fieldSystem));
    if ((u32)PersistedMapFeatures_GetID(r4) == 6) {
        return;
    }
    PersistedMapFeatures_InitWithID(r4, 6);
    u16 *ptr0 = (u16 *)PersistedMapFeatures_GetBuffer(r4, 6);
    ptr0[0] = 2;
}
