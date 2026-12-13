/* ov73_021D758C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/naming_screen_dp.h"
#include "../notwin/ov73_021D74F0.h"
#include "nitro/os/common/functionCost.h"
#include "overlay_manager.h"
#include "unk_020363E8.h"

#include "../notwin/ov73_021D758C.h"

extern const UnkStruct_ov73_021DBC9C ov73_021DBC9C[];
void ov73_021D8858(UnkStruct_ov73_021D74F0_1 *);
void sub_020335F0(s32, s32);
void *OverlayManager_GetData(ApplicationManager *appMan);
void *OverlayManager_GetField18(ApplicationManager *appMan);

s32 ov73_021D758C(ApplicationManager *appMan, s32 *state)
{
    u32 prev;
    UnkStruct_ov73_021D74F0 *field = OverlayManager_GetField18(appMan);
    UnkStruct_ov73_021D74F0_1 *data = OverlayManager_GetData(appMan);
    const UnkStruct_ov73_021DBC9C *entry = &ov73_021DBC9C[data->unk_0C];
    prev = data->unk_0C;

    switch (*state) {
    case 0:
        if (entry->unk_00 != NULL) {
            s32 sync = entry->unk_04;

            data->unk_0C = entry->unk_00(field, data, &data->unk_10);
            if (data->unk_14 != 0) {
                data->unk_0C = data->unk_18;
                data->unk_14 = 0;
            }
            if (prev != data->unk_0C) {
                data->unk_10 = 0;
                if ((u8)field->unk_06 != 0 && sync != 0) {
                    data->unk_08 = sync;
                    *state = 1;
                }
            }
        }
        break;
    case 1:
        CommTiming_StartSync((u8)data->unk_08);
        *state = 2;
        break;
    case 2:
        if (CommTiming_IsSyncState((u8)data->unk_08)) {
            *state = 0;
            data->unk_08 = 0;
        }
        break;
    }
    ov73_021D8858(data);
    sub_020335F0(data->unk_00, data->unk_20);
    if (data->unk_04 != 0) {
        return 1;
    }
    return 0;
}
