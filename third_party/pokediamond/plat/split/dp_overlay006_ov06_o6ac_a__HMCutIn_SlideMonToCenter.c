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

BOOL HMCutIn_SlideMonToCenter(HMCutIn *cutIn)
{
    const VecFx32 *pokemonSpritePosition;
    VecFx32 position;

    cutIn->pokemonSpriteDeltaX /= 2;

    if (cutIn->pokemonSpriteDeltaX > (FX32_ONE * -2)) {
        cutIn->pokemonSpriteDeltaX = (FX32_ONE * -2);
        cutIn->state++;

        sub_02005578(GetMonData(cutIn->mon, MON_DATA_SPECIES, NULL));
    }

    pokemonSpritePosition = Sprite_GetPosition(cutIn->pokemonSprite);
    position = *pokemonSpritePosition;
    position.x += cutIn->pokemonSpriteDeltaX;

    Sprite_SetPosition(cutIn->pokemonSprite, &position);
    return FALSE;
}

int ov06_02248F70(FieldSystem *fieldSystem, BOOL param1, BOOL param2);

void ov06_0224CF90(OverworldAnimManager *animMan, void *context);
