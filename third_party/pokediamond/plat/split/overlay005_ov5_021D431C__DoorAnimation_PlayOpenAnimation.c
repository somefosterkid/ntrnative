#include "overlay005/ov5_021D431C.h"
#include <nitro.h>
#include <string.h>
#include "generated/movement_actions.h"
#include "struct_decls/map_object.h"
#include "field/field_system.h"
#include "overlay005/area_data.h"
#include "overlay005/fieldmap.h"
#include "overlay005/map_prop.h"
#include "overlay005/map_prop_animation.h"
#include "camera.h"
#include "field_task.h"
#include "heap.h"
#include "map_object.h"
#include "player_avatar.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "terrain_collision_manager.h"
#include "unk_02056B30.h"
#include "unk_020655F4.h"
#include "res/field/props/models/prop_models.naix"

void DoorAnimation_PlayOpenAnimation(FieldSystem *fieldSystem, const u8 tag)
{
    int doorModelID;
    int soundEffectID;
    int animationIndex;
    u8 animationCount;

    doorModelID = MapPropOneShotAnimationManager_GetAnimationMapPropModelID(fieldSystem->mapPropOneShotAnimMan, tag);
    animationCount = MapPropAnimationManager_GetPropAnimationCount(fieldSystem->mapPropAnimMan, doorModelID);

    if (DoorAnimation_GetSoundEffectType(doorModelID) != DOOR_SOUND_EFFECT_TYPE_HINGED) {
        soundEffectID = SEQ_SE_DP_DOOR10_sseq;
    } else {
        soundEffectID = SEQ_SE_DP_DOOR_OPEN_sseq;
    }

    if (animationCount == 2) {
        animationIndex = 0;
    } else if (animationCount == 4) {
        animationIndex = 0;
    } else {
        GF_ASSERT(FALSE);
        animationIndex = 0;
    }

    MapPropOneShotAnimationManager_PlayAnimationWithSoundEffect(fieldSystem->mapPropOneShotAnimMan, tag, animationIndex, soundEffectID);
}

void DoorAnimation_PlayCloseAnimation(FieldSystem *fieldSystem, const u8 tag)
{
    int doorModelID;
    int soundEffectID;
    int animationIndex;
    u8 animationCount;

    doorModelID = MapPropOneShotAnimationManager_GetAnimationMapPropModelID(fieldSystem->mapPropOneShotAnimMan, tag);
    animationCount = MapPropAnimationManager_GetPropAnimationCount(fieldSystem->mapPropAnimMan, doorModelID);

    if (DoorAnimation_GetSoundEffectType(doorModelID) != DOOR_SOUND_EFFECT_TYPE_HINGED) {
        soundEffectID = 0;
    } else {
        soundEffectID = SEQ_SE_DP_DOOR_CLOSE2_sseq;
    }

    if (animationCount == 2) {
        animationIndex = 1;
    } else if (animationCount == 4) {
        animationIndex = 1;
    } else {
        GF_ASSERT(FALSE);
        animationIndex = 1;
    }

    MapPropOneShotAnimationManager_PlayAnimationWithSoundEffect(fieldSystem->mapPropOneShotAnimMan, tag, animationIndex, soundEffectID);
}
