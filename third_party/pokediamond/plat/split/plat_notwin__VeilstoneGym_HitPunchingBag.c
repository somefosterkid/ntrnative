/* VeilstoneGym_HitPunchingBag: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field/field_system.h"
#include "field_system.h"
#include "persisted_map_features.h"
#include "player_avatar.h"
#include "savedata_misc.h"

#include "../notwin/ov06_022426AC.h"

u32 ov06_0224249C(void *arg0, int arg1);
void ov06_0224252C(void *arg0, u32 arg1);

BOOL VeilstoneGym_HitPunchingBag(UnkStruct_VeilstoneGym_HitPunchingBag *arg0)
{
    void *bag;
    u32 res;
    u8 dir;

    if (PersistedMapFeatures_GetID(MiscSaveBlock_GetPersistedMapFeatures(FieldSystem_GetSaveData((FieldSystem *)arg0))) != 4) {
        return 0;
    }
    bag = arg0->unk_04->unk_24;
    if (bag == NULL) {
        return 0;
    }
    dir = PlayerAvatar_GetFacingDirection(arg0->unk_38);
    res = ov06_0224249C(bag, dir);
    if (res != 0xF) {
        ov06_0224252C(bag, res);
        return 1;
    }
    return 0;
}
