#include "pch/global_pch.h"
#define FieldTask_GetEnv TaskManager_GetEnvironment
#define FieldTask_GetFieldSystem TaskManager_GetFieldSystem
#define FieldTransition_FadeIn CallTask_FadeFromBlack
#define FieldTransition_FadeOut CallTask_FadeToBlack
#define FieldTransition_StartMap CallTask_RestoreOverworld
#define PlayerAvatar_GetXPos PlayerAvatar_GetXCoord
#define PlayerAvatar_GetZPos PlayerAvatar_GetZCoord
#define SaveData_GetVarsFlags Save_VarsFlags_Get
#define Sound_PlayEffect PlaySE
#define SystemFlag_ClearPoketchHidden sub_0205F1D4
#define SystemFlag_SetPoketchHidden sub_0205F1C4
#define sub_02056B30 sub_0204C1B4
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

void UseVistaLighthouseBinoculars(FieldSystem *fieldSystem);

BOOL Task_UseVistaLighthouseBinoculars(FieldTask *taskMan)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    VistaLighthouseBinoculars *binoculars = FieldTask_GetEnv(taskMan);
    VarsFlags *varsFlags = SaveData_GetVarsFlags(fieldSystem->saveData);

    switch (binoculars->state) {
    case 0:
        binoculars->xPos = PlayerAvatar_GetXPos(fieldSystem->playerAvatar);
        binoculars->zPos = PlayerAvatar_GetZPos(fieldSystem->playerAvatar);
        FieldSystem_SetTemporaryMapChange(fieldSystem, TRUE);
        FieldTransition_FadeOut(taskMan);
        binoculars->state++;
        break;
    case 1:
        FieldTransition_FinishMap(taskMan);
        binoculars->state++;
        break;
    case 2:
        SystemFlag_SetPoketchHidden(varsFlags);

        Location locationPokemonLeague;

        Location_Set(&locationPokemonLeague, MAP_HEADER_POKEMON_LEAGUE, -1, 847, 561, DIR_SOUTH);
        FieldTask_ChangeMapByLocation(taskMan, &locationPokemonLeague);
        binoculars->state++;
        break;
    case 3:
        FieldTransition_StartMap(taskMan);
        binoculars->state++;
        break;
    case 4:
        VistaLighthouseBinoculars_SetPlayerHidden(fieldSystem->playerAvatar, TRUE);
        VistaLighthouseBinoculars_SetCamera(fieldSystem);
        sub_02056B30(taskMan, 3, 17, 0xffff, 0x0, 6, 1, HEAP_ID_FIELD2);
        Sound_PlayEffect(SEQ_SE_DP_KASYA_sseq);
        binoculars->state++;
        break;
    case 5:
        if (gSystem.pressedKeys & (PAD_BUTTON_A | PAD_BUTTON_B)) {
            binoculars->state++;
        }
        break;
    case 6:
        sub_02056B30(taskMan, 3, 16, 0xffff, 0x0, 6, 1, HEAP_ID_FIELD2);
        Sound_PlayEffect(SEQ_SE_DP_KASYA_sseq);
        binoculars->state++;
        break;
    case 7:
        FieldTransition_FinishMap(taskMan);
        binoculars->state++;
        break;
    case 8:
        SystemFlag_ClearPoketchHidden(varsFlags);

        Location locationVistaLighthouse;

        Location_Set(&locationVistaLighthouse, MAP_HEADER_VISTA_LIGHTHOUSE, -1, binoculars->xPos, binoculars->zPos, DIR_NORTH);
        FieldTask_ChangeMapByLocation(taskMan, &locationVistaLighthouse);
        binoculars->state++;
        break;
    case 9:
        FieldTransition_StartMap(taskMan);
        binoculars->state++;
        break;
    case 10:
        VistaLighthouseBinoculars_SetPlayerHidden(fieldSystem->playerAvatar, FALSE);
        FieldTransition_FadeIn(taskMan);
        binoculars->state++;
        break;
    case 11:
        Heap_Free(binoculars);
        FieldSystem_SetTemporaryMapChange(fieldSystem, FALSE);
        return TRUE;
    }

    return FALSE;
}

void VistaLighthouseBinoculars_SetPlayerHidden(PlayerAvatar *playerAvatar, BOOL hidden);

void VistaLighthouseBinoculars_SetCamera(FieldSystem *fieldSystem);
