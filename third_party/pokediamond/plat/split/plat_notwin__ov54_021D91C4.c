/* ov54_021D91C4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/versions.h"
#include "nitro/mi/memory.h"
#include "savedata.h"

#include "../notwin/ov54_021D91C4.h"

struct PlayerProfile *Save_PlayerData_GetProfile(SaveData *saveData);
u32 PlayerProfile_GetTrainerID(struct PlayerProfile *data);
u32 PlayerProfile_GetTrainerGender(struct PlayerProfile *data);
u16 *PlayerProfile_GetNamePtr(struct PlayerProfile *data);
u16 *CopyU16StringArrayN(u16 *dest, const u16 *src, u32 num);

void ov54_021D91C4(SaveData *saveData, Ov54_ProfileEntry *dst, Ov54_ProfilePayload *src, int count)
{
    int i;
    struct PlayerProfile *info = Save_PlayerData_GetProfile(saveData);

    i = 0;
    while (i < count) {
        MIi_CpuClearFast(0, dst, sizeof(Ov54_ProfileEntry));
        dst->trainerID = PlayerProfile_GetTrainerID(info);
        dst->gender = PlayerProfile_GetTrainerGender(info);
#ifdef DIAMOND
        dst->version = VERSION_DIAMOND;
#else
        dst->version = VERSION_PEARL;
#endif
        dst->unk_06 = 2;
        CopyU16StringArrayN(dst->name, PlayerProfile_GetNamePtr(info), 8);
        dst->payload = *src;
        dst->payload.unk_01 = 0;
        i++;
        dst++;
        src++;
    }
}
