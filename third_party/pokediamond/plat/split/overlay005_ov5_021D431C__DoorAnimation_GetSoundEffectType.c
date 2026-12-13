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


/* D/P has no Veilstone store chime: the store door slides (k4p); D/P map model ids */
u8 DoorAnimation_GetSoundEffectType(const int doorModelID)
{
    if ((doorModelID == 0x46) || (doorModelID == 0x1BA) || (doorModelID == 0x12A) || (doorModelID == 0x1C8) || (doorModelID == 0x1AB) || (doorModelID == 0x1E4) || (doorModelID == 0x4B)) {
        return DOOR_SOUND_EFFECT_TYPE_SLIDING;
    }

    return DOOR_SOUND_EFFECT_TYPE_HINGED;
}
