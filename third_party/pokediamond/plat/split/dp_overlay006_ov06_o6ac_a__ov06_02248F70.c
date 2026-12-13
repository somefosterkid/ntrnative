#include <nitro.h>

#include "overlay005/field_effect_manager.h"

#include "easy3d.h"
#include "field_system.h"
#include "notwin/ov06_0224690C.h"
#include "notwin/ov06_0224CEA4.h"
#include "overworld_anim_manager.h"
#include "pokemon.h"

extern const VecFx32 ov06_02251F0C;
extern const MtxFx33 ov06_02251F3C;

u32 sub_02005578(u16 species);

int ov06_02248D00(FieldSystem *fieldSystem);
int ov06_02248D60(int programID);
void TVBroadcast_LoadProgramSegmentIDs(int programID, FieldSystem *fieldSystem, u8 *programSegmentIDs);
int TVBroadcast_GetPendingSegments(int programType, FieldSystem *fieldSystem, BOOL param2, BOOL param3, const u8 *programSegmentIDs, u8 *pendingSegmentIDs);
void TVBroadcast_ExcludeIneligibleSegments(FieldSystem *fieldSystem, int programType, u8 *pendingSegmentIDs);
void TVBroadcast_ExcludePlayedSegments(FieldSystem *fieldSystem, u8 *pendingSegmentIDs);
int TVBroadcast_RandomPendingSegment(FieldSystem *fieldSystem, u8 *pendingSegmentIDs);

BOOL HMCutIn_SlideMonToCenter(HMCutIn *cutIn);

int ov06_02248F70(FieldSystem *fieldSystem, BOOL param1, BOOL param2)
{
    u8 programSegmentIDs[8];
    u8 pendingSegmentIDs[16];

    int programID = ov06_02248D00(fieldSystem);
    int programType = ov06_02248D60(programID);

    MI_CpuClear8(programSegmentIDs, sizeof(programSegmentIDs));
    MI_CpuClear8(pendingSegmentIDs, sizeof(pendingSegmentIDs));

    TVBroadcast_LoadProgramSegmentIDs(programID, fieldSystem, programSegmentIDs);

    int result = TVBroadcast_GetPendingSegments(programType, fieldSystem, param1, param2, programSegmentIDs, pendingSegmentIDs);

    if (result == 0) {
        return 0;
    }

    TVBroadcast_ExcludeIneligibleSegments(fieldSystem, programType, pendingSegmentIDs);
    TVBroadcast_ExcludePlayedSegments(fieldSystem, pendingSegmentIDs);

    result = TVBroadcast_RandomPendingSegment(fieldSystem, pendingSegmentIDs);

    return result;
}

void ov06_0224CF90(OverworldAnimManager *animMan, void *context);
