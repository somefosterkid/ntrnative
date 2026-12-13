#include "berry_patch_manager.h"

#include <nitro.h>

#include "constants/items.h"

#include "struct_decls/map_object.h"

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/field_effect_manager.h"
#include "overlay005/map_object_anim_cmd.h"
#include "overlay005/ov5_021DFB54.h"

#include "bag.h"
#include "berry_patch_graphics.h"
#include "berry_patches.h"
#include "easy3d.h"
#include "field_task.h"
#include "gfx_box_test.h"
#include "heap.h"
#include "location.h"
#include "map_object.h"
#include "player_avatar.h"
#include "savedata_misc.h"
#include "sys_task_manager.h"
#include "system.h"
#include "terrain_collision_manager.h"
#include "tv_segment.h"
#include "unk_020655F4.h"

#include "res/graphics/field_effects/field_effects.naix"

typedef struct BerryWateringTask {
    enum BerryWateringState state;
    enum FaceDirection direction;
    int timer;
    SysTask *animationTask;
} BerryWateringTask;

void BerryPatchManager_Init3DRendering(FieldSystem *fieldSystem, BerryPatchManager *manager);
void BerryPatchManager_Cleanup3DRendering(BerryPatchManager *manager);

MapObject *MapObjectManager_GetFirstObjectWithXAndZ(const MapObjectManager *mapObjMan, int x, int z);
BOOL BerryPatches_CheckCollision(FieldSystem *fieldSystem, BerryWateringTask *task, enum FaceDirection direction)
{
    int playerX = PlayerAvatar_GetXPos(fieldSystem->playerAvatar);
    int playerZ = PlayerAvatar_GetZPos(fieldSystem->playerAvatar);

    if (direction == FACE_LEFT) {
        playerX--;
    } else if (direction == FACE_RIGHT) {
        playerX++;
    } else if (direction == FACE_UP) {
        playerZ--;
    } else if (direction == FACE_DOWN) {
        playerZ++;
    } else {
        GF_ASSERT(FALSE);
    }

    if (TerrainCollisionManager_CheckCollision(fieldSystem, playerX, playerZ)) {
        return TRUE;
    }

    return MapObjectManager_GetFirstObjectWithXAndZ(fieldSystem->mapObjMan, playerX, playerZ) != NULL;
}
