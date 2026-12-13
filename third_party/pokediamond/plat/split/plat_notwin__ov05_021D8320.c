/* ov05_021D8320: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "appearance.h"
#include "field/field_system.h"
#include "map_header_data.h"
#include "map_object.h"
#include "overlay005/field_control.h"
#include "party.h"
#include "player_avatar.h"
#include "player_move.h"
#include "savedata.h"
#include "script_manager.h"
#include "sound_playback.h"
#include "start_menu.h"
#include "struct_decls/map_object.h"
#include "system_flags.h"
#include "trainer_encounter.h"
#include "unk_0203C954.h"
#include "unk_02054884.h"
#include "vars_flags.h"

s32 Field_CheckMapTransition(FieldSystem *, const FieldInput *);
s32 Field_CheckWildEncounter(FieldSystem *);
s32 Field_NextTileBehavior(FieldSystem *);
s32 Field_ProcessStep(FieldSystem *);
s32 Field_TileBehaviorToScript(FieldSystem *, s32);
s32 Field_TrySetMapConnection(FieldSystem *);
s32 HoneyTree_TryInteract(FieldSystem *, s32 *);
s32 ov05_021D859C(FieldSystem *);
s32 ov05_021E61A4(FieldSystem *, PlayerAvatar *, enum TrainerAppearance, s32);
s32 sub_02034AF8(FieldSystem *);
u32 MapObject_GetScriptID(const MapObject *mapObj);
u32 MapObject_GetType(const MapObject *mapObj);
int PlayerAvatar_GetFacingDirection(PlayerAvatar *const playerAvatar);
Party *SaveArray_Party_Get(SaveData *saveData);
VarsFlags *Save_VarsFlags_Get(SaveData *saveData);
u8 sub_02037090(FieldSystem *fieldSystem, MapObject **param1);
enum TrainerAppearance sub_02057020(PlayerAvatar *playerAvatar, u16 pressedKeys, u16 heldKeys);
BOOL sub_0205DB44(FieldSystem *fieldSystem);

s32 ov05_021D8320(const FieldInput *input, FieldSystem *fieldSystem)
{
    if (input->dummy5 == FALSE && FieldSystem_RunInitScript(fieldSystem, 1) == TRUE) {
        return TRUE;
    }

    if (input->dummy5 == FALSE) {
        BOOL hasTwoAliveMons = Party_HasTwoAliveMons(SaveArray_Party_Get(fieldSystem->saveData));

        if (SystemFlag_CheckHasPartner(Save_VarsFlags_Get(fieldSystem->saveData)) == TRUE) {
            hasTwoAliveMons = TRUE;
        }

        if (FieldSystem_CheckForTrainersWantingBattle(fieldSystem, hasTwoAliveMons) == TRUE) {
            PlayerAvatar_ClearMoveState(fieldSystem->playerAvatar);
            MapObjectMan_PauseAllMovement(fieldSystem->mapObjMan);
            return TRUE;
        }
    }

    if (input->movement) {
        SystemFlag_CheckStep(Save_VarsFlags_Get(fieldSystem->saveData));

        if (Field_ProcessStep(fieldSystem) == TRUE) {
            return TRUE;
        }
    }

    if (FieldInput_Process(input, fieldSystem)) {
        ScriptManager_Set(fieldSystem, 4, NULL);
        return TRUE;
    }

    {
        int playerEvent = 0;
        enum TrainerAppearance direction = sub_02057020(fieldSystem->playerAvatar, input->pressedKeys, input->heldKeys);

        if (SystemFlag_HandleStrengthActive(Save_VarsFlags_Get(fieldSystem->saveData), HANDLE_FLAG_CHECK)) {
            playerEvent |= 1;
        }

        if (Party_HasMonWithMove(SaveArray_Party_Get(fieldSystem->saveData), 0x7F) != 0xFF) {
            playerEvent |= 2;
        }

        if (ov05_021E61A4(fieldSystem, fieldSystem->playerAvatar, direction, playerEvent) == TRUE) {
            return TRUE;
        }
    }

    if (input->endMovement) {
        if (Field_CheckWildEncounter(fieldSystem)) {
            return TRUE;
        }

        if (ov05_021D859C(fieldSystem) == TRUE) {
            return TRUE;
        }
    }

    if (input->sign
        && input->playerDir == PlayerAvatar_GetFacingDirection(fieldSystem->playerAvatar)
        && ov05_021D859C(fieldSystem) == TRUE) {
        return TRUE;
    }

    if (input->interact) {
        MapObject *object;
        s32 honeyEvent;
        s32 event;

        if (sub_02037090(fieldSystem, &object) == TRUE) {
            if (PlayerAvatar_CheckForceStopMovement(fieldSystem->playerAvatar) == TRUE) {
                PlayerAvatar_ForceStopMovement(fieldSystem->playerAvatar, PlayerAvatar_GetFacingDirection(fieldSystem->playerAvatar));
            }

            if (MapObject_GetType(object) != 0x9) {
                ScriptManager_Set(fieldSystem, MapObject_GetScriptID(object), object);
            } else {
                ScriptManager_Set(fieldSystem, 0, object);
            }

            return TRUE;
        }

        event = FieldEvent_GetInteractedBgEventScript(fieldSystem, MapHeaderData_GetBgEvents(fieldSystem), sub_02034AF8(fieldSystem));

        if (event != 0xFFFF) {
            ScriptManager_Set(fieldSystem, event, NULL);
            return TRUE;
        }

        if (HoneyTree_TryInteract(fieldSystem, &honeyEvent)) {
            ScriptManager_Set(fieldSystem, honeyEvent, NULL);
            return TRUE;
        }

        event = Field_TileBehaviorToScript(fieldSystem, Field_NextTileBehavior(fieldSystem));

        if (event != 0xFFFF) {
            ScriptManager_Set(fieldSystem, event, NULL);
            return TRUE;
        }
    }

    if (input->mapTransition && Field_CheckMapTransition(fieldSystem, input) == TRUE) {
        Field_TrySetMapConnection(fieldSystem);
        return TRUE;
    }

    if (input->registeredItem && sub_0205DB44(fieldSystem) == TRUE) {
        return TRUE;
    }

    if (input->menu && FieldSystem_IsInValidLocation(fieldSystem) == TRUE) {
        Sound_PlayEffect(0x5FD);
        StartMenu_Open(fieldSystem);
        return TRUE;
    }

    return FALSE;
}
