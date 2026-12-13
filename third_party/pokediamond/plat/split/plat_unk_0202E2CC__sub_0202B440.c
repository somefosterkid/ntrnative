#include "unk_0202E2CC.h"

#include <nitro.h>
#include <string.h>

#include "constants/tv_broadcast.h"

#include "struct_defs/struct_0202E7E4.h"
#include "struct_defs/struct_0202E7F0.h"
#include "struct_defs/struct_0202E7FC.h"
#include "struct_defs/struct_0202E808.h"
#include "struct_defs/struct_0202E810.h"
#include "struct_defs/struct_0202E81C.h"
#include "struct_defs/struct_0202E828.h"
#include "struct_defs/struct_0202E834.h"
#include "struct_defs/tv.h"
#include "struct_defs/tv_segment_contest_hall_showcased_pokemon.h"

#include "inlines.h"
#include "rtc.h"
#include "savedata.h"

void TVBroadcast_ClearPlayedSegments(TVBroadcast *broadcast);
TVSegmentInstance *sub_0202E4DC(TVBroadcast *broadcast, int param1);

int TVBroadcast_SaveSize(void);

void TVBroadcast_Init(TVBroadcast *broadcast);

void sub_0202E2EC(TVBroadcast *broadcast);

void TVBroadcast_UpdateProgramTimeSlot(TVBroadcast *broadcast, int deltaMinutes, int currentMinute);

void TVBroadcast_ClearWatchProgress(TVBroadcast *broadcast);

void TVBroadcast_SetProgramFinished(TVBroadcast *broadcast, BOOL finished);

BOOL TVBroadcast_IsProgramFinished(const TVBroadcast *broadcast);

void TVBroadcast_SetPlayedSegment(TVBroadcast *broadcast, int segmentID);

void TVBroadcast_ClearPlayedSegments(TVBroadcast *broadcast);

BOOL TVBroadcast_IsPlayedSegment(const TVBroadcast *broadcast, int segmentID)
{
    int i;

    for (i = 0; i < TV_BROADCAST_MAX_PLAYED_SEGMENTS; i++) {
        if (broadcast->playedSegments[i] == segmentID) {
            return TRUE;
        }
    }

    return FALSE;
}

int TVBroadcast_CountPlayedSegments(const TVBroadcast *broadcast)
{
    int i, playedCount;

    for (i = 0, playedCount = 0; i < TV_BROADCAST_MAX_PLAYED_SEGMENTS; i++) {
        if (broadcast->playedSegments[i] != 0) {
            playedCount++;
        }
    }

    return playedCount;
}

void sub_0202E3F4(TVSegmentInstance *param0, int segmentID, const u8 *param2)
{
    RTCDate time;
    GetCurrentDate(&time);

    param0->timestamp = Date_Encode(&time);
    param0->segmentID = segmentID;
    param0->timesPlayed = 0;

    MI_CpuCopyFast(param2, param0->segment, 40);
}

BOOL TVBroadcast_SaveSegmentData(TVBroadcast *broadcast, int param1, int param2, const u8 *param3)
{
    int i;
    TVSegmentInstance *v1 = sub_0202E4DC(broadcast, param1);

    for (i = 0; i < 4; i++) {
        if (v1[i].segmentID == param2) {
            if (v1[i].timesPlayed >= 3) {
                sub_0202E3F4(&v1[i], param2, param3);
                return 1;
            }

            return 0;
        }
    }

    for (i = 0; i < 4; i++) {
        if (v1[i].segmentID == 0) {
            sub_0202E3F4(&v1[i], param2, param3);
            return 1;
        }
    }

    for (i = 0; i < 4; i++) {
        if (v1[i].timesPlayed >= 3) {
            sub_0202E3F4(&v1[i], param2, param3);
            return 1;
        }
    }


    return 0;
}

const u16 *sub_0202E4C8(const TVWifiEpisode *param0)
{
    return param0->name;
}

int sub_0202E4CC(const TVWifiEpisode *param0)
{
    return param0->language;
}

int sub_0202E4D0(const TVWifiEpisode *param0)
{
    return param0->gameVersion;
}

TVSegmentInstance *sub_0202E4D4(TVWifiEpisode *param0)
{
    return &param0->details;
}

TVSegmentInstance *sub_0202E4D8(TVSegmentInstance *param0)
{
    return param0;
}

TVSegmentInstance *sub_0202E4DC(TVBroadcast *broadcast, int param1);

TVWifiEpisode *sub_0202E518(TVBroadcast *broadcast, int param1);

int sub_0202E55C(const TVSegmentInstance *param0);

void sub_0202E560(TVSegmentInstance *param0);

void *sub_0202E574(TVSegmentInstance *param0);

int sub_0202E578(const TVSegmentInstance *param0, int param1, int param2, BOOL param3, u8 *param4);

int sub_0202E5B8(const TVWifiEpisode *param0, int param1, int param2, BOOL param3, u8 *param4);

int sub_0202E614(const TVBroadcast *broadcast, int param1, int param2, BOOL param3, BOOL param4, u8 *param5);

BOOL sub_0202E6B0(TVBroadcast *broadcast, int param1, int param2);

TVSegmentInstance *sub_0202E768(TVBroadcast *broadcast, int param1, int param2);

TVWifiEpisode *sub_0202E794(TVBroadcast *broadcast, int param1, int param2);

BOOL sub_0202E7C0(int param0);

int sub_0202E7D0(int param0);

TVSegment_ContestHall_ShowcasedPokemon *TVBroadcast_GetShowcasedPokemon(TVBroadcast *broadcast);

UnkStruct_0202E7E4 *sub_0202E7E4(TVBroadcast *broadcast);

UnkStruct_0202E7F0 *sub_0202E7F0(TVBroadcast *broadcast);

UnkStruct_0202E7FC *sub_0202E7FC(TVBroadcast *broadcast);

UnkStruct_0202E808 *TVBroadcast_GetSafariGameData(TVBroadcast *broadcast);

UnkStruct_0202E810 *sub_0202E810(TVBroadcast *broadcast);

UnkStruct_0202E81C *sub_0202E81C(TVBroadcast *broadcast);

TVBroadcast_BattlePointData *TVBroadcast_GetBattlePointData(TVBroadcast *broadcast);

TVBroadcast_GTSData *TVBroadcast_GetGTSData(TVBroadcast *broadcast);
