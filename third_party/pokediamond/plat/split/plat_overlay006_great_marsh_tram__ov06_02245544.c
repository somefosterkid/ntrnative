#include "overlay006/great_marsh_tram.h"

#include <nitro.h>
#include <string.h>

#include "constants/field/dynamic_map_features.h"
#include "constants/great_marsh_tram.h"

#include "struct_decls/map_object.h"

#include "field/field_system.h"
#include "overlay005/area_data.h"
#include "overlay005/map_prop.h"
#include "overlay005/map_prop_animation.h"

#include "field_system.h"
#include "field_task.h"
#include "heap.h"
#include "persisted_map_features.h"
#include "player_avatar.h"
#include "savedata_misc.h"
#include "sound_playback.h"
#include "unk_020655F4.h"

#include "res/field/props/models/prop_models.naix"

#define GREAT_MARSH_TRAM_ANIMATION_TAG 16

#define TRAM_POSITION_AREA_1_2 (FX32_CONST(16) * (32 * 1 + 8))
#define TRAM_POSITION_AREA_3_4 (FX32_CONST(16) * (32 * 2 + 18))
#define TRAM_POSITION_AREA_5_6 (FX32_CONST(16) * (32 * 3 + 12))

#define TRAM_AREA_1_2_SLOW_DOWN_POINT       (32 * 1 + 14)
#define TRAM_AREA_3_4_SLOW_DOWN_POINT_NORTH (32 * 2 + 10)
#define TRAM_AREA_3_4_SLOW_DOWN_POINT_SOUTH (32 * 2 + 24)
#define TRAM_AREA_5_6_SLOW_DOWN_POINT       (32 * 3 + 4)

typedef struct GreatMarshTramMovementTask GreatMarshTramMovementTask;

typedef BOOL (*GreatMarshTramMovementFunc)(FieldSystem *, GreatMarshTramMovementTask *, const fx32 *, VecFx32 *);

struct GreatMarshTramMovementTask {
    GreatMarshTramMovementFunc movementFunc;
    u8 isMovingSouth;
    u8 state;
    u8 speedLevel;
    u8 calledTramElapsedFrames;
    int movementType;
    fx32 destPos;
    int slowDownZ;
};

static BOOL MoveTram(FieldTask *taskMan);
static BOOL CallTramToPlayer(FieldSystem *fieldSystem, GreatMarshTramMovementTask *task, const fx32 *destZ, VecFx32 *tramPosition);
BOOL RideTramToArea(FieldSystem *fieldSystem, GreatMarshTramMovementTask *task, const fx32 *destZ, VecFx32 *tramPosition);

extern const int sRidingTramNorthMovements[7];

extern const int sRidingTramSouthMovements[7];

extern const u8 sCalledTramFramesPerSpeedLevel[7];

extern const fx32 sCalledTramSpeeds[7];

void GreatMarshTram_DynamicMapFeaturesInit(FieldSystem *fieldSystem);

void GreatMarshTram_MoveToLocation(FieldSystem *fieldSystem, u16 destination, u16 movementType);

u32 GreatMarshTram_CheckLocation(FieldSystem *fieldSystem, u16 location);

BOOL MoveTram(FieldTask *taskMan);

BOOL CallTramToPlayer(FieldSystem *fieldSystem, GreatMarshTramMovementTask *task, const fx32 *destZ, VecFx32 *tramPosition);

BOOL RideTramToArea(FieldSystem *fieldSystem, GreatMarshTramMovementTask *task, const fx32 *destZ, VecFx32 *tramPosition)
{
    VecFx32 playerPos;
    MapObject *playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
    PlayerAvatar_GetPosPtr(fieldSystem->playerAvatar, &playerPos);

    tramPosition->z = playerPos.z + FX32_CONST(8);

    if (tramPosition->z == *destZ) {
        return TRUE;
    } else if (!task->isMovingSouth) {
        if (LocalMapObj_IsAnimationSet(playerObj) == TRUE) {
            LocalMapObj_SetAnimationCode(playerObj, sRidingTramNorthMovements[task->speedLevel]);

            if (task->speedLevel < NELEMS(sRidingTramNorthMovements) - 1 && PlayerAvatar_GetZPos(fieldSystem->playerAvatar) > task->slowDownZ) {
                if (task->speedLevel == 0) {
                    Sound_PlayEffect(SEQ_SE_DP_TRAIN02_sseq);
                }

                task->speedLevel++;
            } else if (PlayerAvatar_GetZPos(fieldSystem->playerAvatar) <= task->slowDownZ) {
                if (task->speedLevel != 0) {
                    if (task->speedLevel == NELEMS(sRidingTramNorthMovements) - 1) {
                        Sound_PlayEffect(SEQ_SE_DP_TRAIN03_sseq);
                    }

                    task->speedLevel--;
                }
            }
        }
    } else if (LocalMapObj_IsAnimationSet(playerObj) == TRUE) {
        LocalMapObj_SetAnimationCode(playerObj, sRidingTramSouthMovements[task->speedLevel]);

        if (task->speedLevel < NELEMS(sRidingTramSouthMovements) - 1 && PlayerAvatar_GetZPos(fieldSystem->playerAvatar) < task->slowDownZ) {
            if (task->speedLevel == 0) {
                Sound_PlayEffect(SEQ_SE_DP_TRAIN02_sseq);
            }

            task->speedLevel++;
        } else if (PlayerAvatar_GetZPos(fieldSystem->playerAvatar) >= task->slowDownZ) {
            if (task->speedLevel != 0) {
                if (task->speedLevel == NELEMS(sRidingTramSouthMovements) - 1) {
                    Sound_PlayEffect(SEQ_SE_DP_TRAIN03_sseq);
                }

                task->speedLevel--;
            }
        }
    }

    return FALSE;
}
