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

typedef struct VistaLighthouseBinoculars {
    FieldSystem *fieldSystem;
    u16 xPos;
    u16 zPos;
    u8 state;
    u8 padding[3];
} VistaLighthouseBinoculars;

BOOL Task_UseVistaLighthouseBinoculars(FieldTask *taskMan);
void VistaLighthouseBinoculars_SetPlayerHidden(PlayerAvatar *playerAvatar, BOOL hidden);
void VistaLighthouseBinoculars_SetCamera(FieldSystem *fieldSystem);

void UseVistaLighthouseBinoculars(FieldSystem *fieldSystem)
{
    VistaLighthouseBinoculars *binoculars = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(VistaLighthouseBinoculars));

    memset(binoculars, 0, sizeof(VistaLighthouseBinoculars));
    FieldTask_InitCall(fieldSystem->task, Task_UseVistaLighthouseBinoculars, binoculars);
}

BOOL Task_UseVistaLighthouseBinoculars(FieldTask *taskMan);

void VistaLighthouseBinoculars_SetPlayerHidden(PlayerAvatar *playerAvatar, BOOL hidden);

void VistaLighthouseBinoculars_SetCamera(FieldSystem *fieldSystem);
