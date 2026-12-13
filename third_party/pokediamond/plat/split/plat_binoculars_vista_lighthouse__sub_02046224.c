#include "binoculars_vista_lighthouse.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/map_object.h"

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"

#include "camera.h"
#include "field_map_change.h"
#include "field_map_change_flags.h"
#include "field_task.h"
#include "field_transition.h"
#include "heap.h"
#include "inlines.h"
#include "location.h"
#include "map_object.h"
#include "player_avatar.h"
#include "sound_playback.h"
#include "system.h"
#include "system_flags.h"
#include "unk_02056B30.h"
#include "vars_flags.h"
#include "dpcall/Camera_SetAnglePos.h"

typedef struct VistaLighthouseBinoculars {
    FieldSystem *fieldSystem;
    u16 xPos;
    u16 zPos;
    u8 state;
    u8 padding[3];
} VistaLighthouseBinoculars;

static BOOL Task_UseVistaLighthouseBinoculars(FieldTask *taskMan);
static void VistaLighthouseBinoculars_SetPlayerHidden(PlayerAvatar *playerAvatar, BOOL hidden);
void VistaLighthouseBinoculars_SetCamera(FieldSystem *fieldSystem);

void UseVistaLighthouseBinoculars(FieldSystem *fieldSystem);

BOOL Task_UseVistaLighthouseBinoculars(FieldTask *taskMan);

void VistaLighthouseBinoculars_SetPlayerHidden(PlayerAvatar *playerAvatar, BOOL hidden);

void VistaLighthouseBinoculars_SetCamera(FieldSystem *fieldSystem)
{
    VecFx32 target;
    CameraAngle angle;

    Camera_SetFOV(FX32_CONST(0.547f), fieldSystem->camera);
    Camera_SetDistance(FX32_CONST(248.1074f), fieldSystem->camera);

    target.x = FX32_CONST(13573.1399);
    target.y = FX32_CONST(350.8571f);
    target.z = FX32_CONST(9178.2534);

    Camera_SetTarget(&target, fieldSystem->camera);

    angle.x = FX32_CONST(0.5086f);
    angle.y = FX32_CONST(0.3203125f);
    angle.z = FX32_CONST(0);

    Camera_SetAnglePos(&angle, fieldSystem->camera);
    Camera_SetClipping(12 * FX32_ONE, 1564 * FX32_ONE, fieldSystem->camera);
}
