/* sub_0205312C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/naming_screen_dp.h"
#include "nitro/wm/common/wm.h"
#include "pal_pad.h"
#include "struct_defs/species.h"
#include "trainer_info.h"
#include "union_room.h"

#include "../notwin/sub_0205312C.h"

BOOL sub_02053000(UnionRoomPeerList *list, int index, WMBssDesc *bssDesc, PalPad *palPad);
void sub_02053104(u8 *peers, int index, s8 state);

void sub_0205312C(UnionRoomPeerList *list, UnionRoomManager *manager, void *unused, PalPad *palPad)
{
    int i;

    for (i = 0; i < 10; i++) {
        WMBssDesc *bssDesc = UnionRoom_GetBssDesc(manager, i);
        UnionRoomBssUserInfo *userInfo = (UnionRoomBssUserInfo *)bssDesc->gameInfo.userGameInfo;
        TrainerInfo *trainerInfo = (TrainerInfo *)userInfo->trainerInfo;

        switch (list->peers[i].kind) {
        case 0:
            if (bssDesc != NULL) {
                list->peers[i].avatar = TrainerInfo_Appearance(trainerInfo);
                list->peers[i].isFriend = PalPad_TrainerIsFriend(palPad, TrainerInfo_ID(trainerInfo));
                list->peers[i].sessionID = userInfo->sessionID;

                if (sub_02053000(list, i, bssDesc, palPad)) {
                    list->peers[i].state = 2;
                } else {
                    list->peers[i].state = 1;
                }
            }
            break;
        case 2:
            if (bssDesc == NULL || list->peers[i].sessionID != userInfo->sessionID) {
                sub_02053104((u8 *)list->peers, i, 3);
            }

            if (sub_02053000(list, i, bssDesc, palPad)) {
                if (list->peers[i].unk_09 == 1) {
                    list->peers[i].state = 3;
                }
            }
            break;
        case 4:
            list->peers[i].state = 0;
            break;
        }
    }
}
