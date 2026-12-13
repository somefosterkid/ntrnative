#include "overlay006/ov6_022465FC.h"

#include <nitro.h>

#include "constants/tv_broadcast.h"

#include "struct_decls/tv_broadcast.h"

#include "field/field_system.h"
#include "overlay006/tv_episode.h"
#include "savedata/save_table.h"

#include "math_util.h"
#include "narc.h"
#include "rtc.h"
#include "tv_segment.h"
#include "unk_0202E2CC.h"
#include "unk_020559DC.h"

#include "res/text/bank/tv_programs.h"

#define TV_BROADCAST_MAX_PROGRAM 10

#define TV_BROADCAST_MAX_PROGRAM_SEGMENTS            11
#define TV_BROADCAST_MAX_UNFILTERED_PENDING_SEGMENTS 16
#define TV_BROADCAST_MAX_FILTERED_PENDING_SEGMENTS   11

#define TV_BROADCAST_PROGRAMS_PER_HOUR   4
#define TV_BROADCAST_MINUTES_PER_PROGRAM (MINUTES_PER_HOUR / TV_BROADCAST_PROGRAMS_PER_HOUR)

typedef struct TVProgramFramingMessages {
    u8 goodMorning;
    u8 goodDay;
    u8 goodEvening;
    u8 leadSegment;
    u8 nextSegment;
    u8 farewell;
    u8 farewellExtended;
} TVProgramFramingMessages;

extern const TVProgramFramingMessages sProgramFramingMessages[9];

void FieldSystem_SetTVProgramFinished(FieldSystem *fieldSystem);

int TVBroadcast_GetPendingBroadcastType(FieldSystem *fieldSystem);

int TVBroadcast_GetScheduledProgramID(FieldSystem *fieldSystem);

int TVBroadcast_GetProgramType(int programID);

void TVBroadcast_LoadProgramSegmentIDsFromNarc(int programID, u8 *programSegmentIDs);

BOOL TVBroadcast_IsValidProgramSegmentDummy(FieldSystem *fieldSystem, int programID, int programSegmentID);

void TVBroadcast_LoadProgramSegmentIDs(int programID, FieldSystem *fieldSystem, u8 *programSegmentIDs);

int TVBroadcast_RandomPendingSegment(FieldSystem *fieldSystem, const u8 *pendingSegmentIDs);

int ov6_0224678C(TVBroadcast *broadcast, int programType, int param2, BOOL param3, BOOL param4, u8 *param5);

int TVBroadcast_GetPendingSegments(int programType, FieldSystem *fieldSystem, BOOL param2, BOOL param3, const u8 *programSegmentIDs, u8 *pendingSegmentIDs)
{
    u8 loadedPendingSegments[TV_BROADCAST_MAX_UNFILTERED_PENDING_SEGMENTS];
    TVBroadcast *broadcast = SaveData_GetTVBroadcast(fieldSystem->saveData);
    int pendingCount = 0;

    while (*programSegmentIDs != NULL) {
        MI_CpuClear8(loadedPendingSegments, TV_BROADCAST_MAX_UNFILTERED_PENDING_SEGMENTS);

        if (ov6_0224678C(broadcast, programType, *programSegmentIDs, param2, param3, loadedPendingSegments)) {
            for (int loadedIndex = 0; loadedPendingSegments[loadedIndex] != 0 && loadedIndex < TV_BROADCAST_MAX_UNFILTERED_PENDING_SEGMENTS; loadedIndex++) {
                pendingSegmentIDs[pendingCount] = loadedPendingSegments[loadedIndex];
                pendingCount++;
            }
        }

        programSegmentIDs++;
    }

    return pendingCount;
}

void TVBroadcast_ExcludeIneligibleSegments(FieldSystem *fieldSystem, int programType, u8 *pendingSegmentIDs)
{
    for (int segmentIndex = 0; *pendingSegmentIDs != NULL && segmentIndex < TV_BROADCAST_MAX_UNFILTERED_PENDING_SEGMENTS; pendingSegmentIDs++, segmentIndex++) {
        TVEpisode *episode = TVEpisode_New(fieldSystem, programType, *pendingSegmentIDs);

        if (!TVSegment_IsEligible(programType, fieldSystem, episode)) {
            *pendingSegmentIDs = NULL;
        }

        TVEpisode_Free(episode);
    }
}

void TVBroadcast_ExcludePlayedSegments(FieldSystem *fieldSystem, u8 *pendingSegmentIDs)
{
    TVBroadcast *broadcast = SaveData_GetTVBroadcast(fieldSystem->saveData);

    while (*pendingSegmentIDs != NULL) {
        if (TVBroadcast_IsPlayedSegment(broadcast, *pendingSegmentIDs)) {
            *pendingSegmentIDs = NULL;
        }

        pendingSegmentIDs++;
    }
}

int ov6_022468B0(FieldSystem *fieldSystem, BOOL param1, BOOL param2);

int TVBroadcast_GetNextSegmentID(FieldSystem *fieldSystem);

const TVProgramFramingMessages *TVBroadcast_GetScheduledProgramMessages(FieldSystem *fieldSystem);

int TVBroadcast_GetProgramFramingMessage(FieldSystem *fieldSystem, int framingMessageType);

BOOL TVBroadcast_LoadSegmentMessage(FieldSystem *fieldSystem, StringTemplate *template, int segmentID, u16 *bankDestVar, u16 *messageDestVar);
