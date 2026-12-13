/* ov82_0222E8B0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "wifi_battle_tower/http.h"

#include "../notwin/ov82_0222E7E8.h"

s32 ov82_0222F700(void *);

s32 ov82_0222E8B0(UnkStruct_ov82_0222E8B0 *arg0) {
    BattleTowerHttp_RequestRoomCount(arg0->unk_38);
    arg0->unk_1C = 0xA;
    ov82_0222F700(arg0);
    return 3;
}
