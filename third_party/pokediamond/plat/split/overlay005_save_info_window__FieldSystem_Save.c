#include "overlay005/save_info_window.h"
#include <nitro.h>
#include <string.h>
#include "constants/field/window.h"
#include "constants/fieldmap.h"
#include "constants/narc.h"
#include "applications/poketch/poketch_system.h"
#include "overlay005/ov5_021EA714.h"
#include "overlay005/save_info_window.h"
#include "bg_window.h"
#include "comm_manager.h"
#include "field_overworld_state.h"
#include "font.h"
#include "location.h"
#include "map_header.h"
#include "message_util.h"
#include "player_avatar.h"
#include "pokedex.h"
#include "render_window.h"
#include "save_player.h"
#include "savedata.h"
#include "string_gf.h"
#include "text.h"
#include "trainer_info.h"




/* D/P inlines FieldSystem_SaveObjectsAndLocation (k4p) */
BOOL FieldSystem_Save(FieldSystem *fieldSystem)
{
    FieldSystem_SaveObjects(fieldSystem);
    FieldSystem_SendPoketchEvent(fieldSystem, POKETCH_EVENT_SAVE, 0);

    fieldSystem->location->x = PlayerAvatar_GetXPos(fieldSystem->playerAvatar);
    fieldSystem->location->z = PlayerAvatar_GetZPos(fieldSystem->playerAvatar);
    fieldSystem->location->warpId = WARP_ID_NONE;
    fieldSystem->location->faceDirection = PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar);
    return SaveData_Save(fieldSystem->saveData) == SAVE_RESULT_OK;
}
