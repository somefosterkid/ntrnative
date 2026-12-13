/* ov82_0222E7E8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "wifi_battle_tower/http.h"

#include "../notwin/ov82_0222E7E8.h"

s32 ov82_0222E7E8(UnkStruct_ov82_0222E7E8 *arg0) {
    BattleTowerHttp_RequestInfo();
    arg0->unk_1C = 8;
    return 3;
}
