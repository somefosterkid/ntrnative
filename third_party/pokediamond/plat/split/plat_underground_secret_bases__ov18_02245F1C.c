#include "underground/secret_bases.h"

#include <nitro.h>
#include <string.h>

#include "constants/field_base_tiles.h"
#include "constants/heap.h"
#include "constants/map_object.h"
#include "generated/goods.h"
#include "generated/movement_actions.h"
#include "generated/trainer_score_events.h"
#include "generated/traps.h"

#include "field/field_system.h"
#include "overlay005/map_prop.h"
#include "overlay005/ov5_021F55CC.h"
#include "overlay005/ov5_021F5894.h"
#include "underground/comm_manager.h"
#include "underground/manager.h"
#include "underground/menus.h"
#include "underground/player.h"
#include "underground/player_talk.h"
#include "underground/records.h"
#include "underground/spheres.h"
#include "underground/text_printer.h"
#include "underground/top_screen.h"
#include "underground/traps.h"

#include "bg_window.h"
#include "comm_manager.h"
#include "comm_player_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "coordinates.h"
#include "field_map_change.h"
#include "field_system.h"
#include "field_task.h"
#include "font.h"
#include "game_records.h"
#include "goods.h"
#include "graphics.h"
#include "heap.h"
#include "journal.h"
#include "location.h"
#include "map_object_move.h"
#include "menu.h"
#include "message.h"
#include "player_avatar.h"
#include "player_move.h"
#include "render_window.h"
#include "savedata.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_list.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "system_flags.h"
#include "terrain_collision_manager.h"
#include "trainer_info.h"
#include "underground.h"
#include "unk_02033200.h"
#include "unk_020655F4.h"
#include "vars_flags.h"
#include "wireless_manager.h"

#include "res/field/props/models/prop_models.naix"
#include "res/graphics/trap_effects/trap_effects.naix"
#include "res/text/bank/underground_capture_flag.h"
#include "res/text/bank/underground_common.h"

#define ENTRANCE_LOCATION_NONE 0xFFF

#define NETID_CURRENT_PLAYER_BASE 16

#define SECRET_BASE_COUNT 17

#define DEFAULT_BASE_RETURN_X 72
#define DEFAULT_BASE_RETURN_Z 437

enum BaseCreateRequest {
    BASE_CREATE_REQ_USE_DIGGER_DRILL = 0,
    BASE_CREATE_REQ_CLOSE_BASE,
    BASE_CREATE_REQ_NEW_BASE,
    BASE_CREATE_REQ_MOVE_BASE,
};

enum BaseCreateEvent {
    BASE_CREATE_EVENT_CANT_DRILL = 0,
    BASE_CREATE_EVENT_USE_DRILL,
    BASE_CREATE_EVENT_CLOSE_BASE,
    BASE_CREATE_EVENT_MOVE_BASE,
    BASE_CREATE_EVENT_NEW_BASE,
    BASE_CREATE_EVENT_CANT_ENTER,
    BASE_CREATE_EVENT_CANT_DRILL_IN_BASE,
};

enum EnterPromptState {
    ENTER_PROMPT_STATE_INIT = 0,
    ENTER_PROMPT_STATE_OPEN_CONFIRM_MENU_OTHER_BASE,
    ENTER_PROMPT_STATE_CONFIRM_OTHER_BASE,
    ENTER_PROMPT_STATE_ENTER_AFTER_TEXT,
    ENTER_PROMPT_STATE_OPEN_CONFIRM_MENU_OWN_BASE,
    ENTER_PROMPT_STATE_CONFIRM_OWN_BASE,
    ENTER_PROMPT_STATE_OPEN_CLOSE_DOOR_MENU,
    ENTER_PROMPT_STATE_CLOSE_DOOR_MENU,
    ENTER_PROMPT_STATE_CLOSE_DOOR_COMMS,
    ENTER_PROMPT_STATE_ENTER_CLOSE_DOOR_AND_END,
    ENTER_PROMPT_STATE_ENTER_AND_END,
};

enum ExitPromptState {
    EXIT_PROMPT_STATE_INIT = 0,
    EXIT_PROMPT_STATE_OPEN_CONFIRM_MENU,
    EXIT_PROMPT_STATE_CONFIRM,
    EXIT_PROMPT_STATE_OPEN_CONFIRM_MENU_DOOR_CLOSED,
    EXIT_PROMPT_STATE_CONFIRM_DOOR_CLOSED,
    EXIT_PROMPT_STATE_OPEN_COMMS_CONFIRM_MENU,
    EXIT_PROMPT_STATE_CONFIRM_COMMS,
    EXIT_PROMPT_STATE_EXIT_AND_END,
};

enum DrillState {
    DRILL_STATE_INIT = 0,
    DRILL_STATE_WAIT,
    DRILL_STATE_CREATE_ENTRANCE,
    DRILL_STATE_PRINT_PROMPT,
    DRILL_STATE_CANCEL_AFTER_BUTTON_PRESS,
    DRILL_STATE_OPEN_CONFIRM_MENU,
    DRILL_STATE_CONFIRM,
    DRILL_STATE_REMOVE_DRILL = 9,
    DRILL_STATE_CREATE_BASE_AND_END,
};

enum FlagRankUpState {
    FLAG_RANK_UP_STATE_PRINT_FLAG_REGISTERED = 0,
    FLAG_RANK_UP_STATE_PRINT_RANK_UP,
    FLAG_RANK_UP_STATE_UPDATE_PC_PROP,
    FLAG_RANK_UP_STATE_3_UNUSED,
    FLAG_RANK_UP_STATE_END,
};

enum MoveToFromBaseState {
    MOVE_STATE_INIT = 0,
    MOVE_STATE_FADE_OUT,
    MOVE_STATE_WAIT_FOR_FADE_OUT,
    MOVE_STATE_STOP_FIELD_MAP,
    MOVE_STATE_UPDATE_LOCATION,
    MOVE_STATE_RESUME_FIELD_MAP,
    MOVE_STATE_FADE_IN,
    MOVE_STATE_WAIT_FOR_FADE_IN,
    MOVE_STATE_END_AFTER_TEXT_OR_NEW_LINK,
    MOVE_STATE_FRAME_DELAY,
    MOVE_STATE_WAIT,
    MOVE_STATE_BLOCK_ENTRANCE,
    MOVE_STATE_FACE_NORTH_AND_END_AFTER_TEXT,
    MOVE_STATE_END,
};

enum MoveStatus {
    MOVE_STATUS_NONE = 0,
    MOVE_STATUS_ENTERING,
    MOVE_STATUS_ERROR_WHILE_ENTERING,
    MOVE_STATUS_ENTERING_AS_CLIENT = 4,
    MOVE_STATUS_ENTERING_2,
    MOVE_STATUS_EXIT_IF_HOST,
};

typedef struct SecretBaseInfo {
    u8 ownerNetID;
    u8 visitorNetID;
    u8 secretBase[sizeof(SecretBase)];
} SecretBaseInfo;

typedef struct BaseEntrance {
    u16 x;
    u16 z;
    u8 dir;
} BaseEntrance;

typedef struct BaseExitEvent {
    u16 x;
    u16 z;
    u8 netID;
    u8 dir;
    u8 forceExit;
} BaseExitEvent;

typedef struct SecretBasesEnv {
    FieldSystem *fieldSystem;
    SysTask *sysTask;
    SecretBaseInfo baseInfo[SECRET_BASE_COUNT];
    SecretBaseInfo *currentOccupiedBaseInfo;
    u32 baseCollisions[SECRET_BASE_COUNT][SECRET_BASE_DEPTH];
    BaseEntrance baseEntrances[MAX_CONNECTED_PLAYERS];
    BaseEntrance baseEntrancesServer[MAX_CONNECTED_PLAYERS];
    u8 moveStatus;
    u8 baseEntrancePropIdxs[SECRET_BASE_COUNT];
    u16 baseEntrancePropXCoords[SECRET_BASE_COUNT];
    u16 baseEntrancePropZCoords[SECRET_BASE_COUNT];
    u8 baseEntrancePropDirs[SECRET_BASE_COUNT];
    u8 obtainedFlagOwnerNetIDs[MAX_CONNECTED_PLAYERS];
    u8 flagStealVictimNetIDs[MAX_CONNECTED_PLAYERS];
    u8 tookBackFlagMessageQueued[MAX_CONNECTED_PLAYERS];
    u8 occupiedBaseOwnerIDs[MAX_CONNECTED_PLAYERS];
    u8 baseTransitioningOwnerNetIDs[MAX_CONNECTED_PLAYERS]; // netID of the base the player is currently entering/exiting
    u8 baseEnteringOwnerNetIDs[MAX_CONNECTED_PLAYERS]; // netID of the base the player is currently entering
    u8 visitedBaseOwnerNetIDs[MAX_CONNECTED_PLAYERS];
    u8 playerAffectedByTool[MAX_CONNECTED_PLAYERS];
    u8 baseEntrancesBuffer[MAX_CONNECTED_PLAYERS * 4];
    u16 baseReturnXCoords[MAX_CONNECTED_PLAYERS];
    u16 baseReturnZCoords[MAX_CONNECTED_PLAYERS];
    u16 baseReturnDirs[MAX_CONNECTED_PLAYERS];
    u16 currentBaseReturnXCoord;
    u16 currentBaseReturnZCoord;
    u8 currentBaseReturnDir;
    u8 unused;
    u8 dummy;
    u8 linksReceivedBaseData;
    u8 baseEntranceGraphicsDisabled;
    u8 baseEntranceGraphicsEnabled;
    u8 currentPlayerInBase;
} SecretBasesEnv;

typedef struct BaseTransitionContext {
    FieldSystem *fieldSystem;
    Menu *menu;
    SysTask *sysTask;
    int state;
    int subState;
    enum MapHeaderID mapHeaderID;
    int warpID;
    int x;
    int z;
    int dir;
    u8 initialConnectedCount;
    u8 timer;
    u8 unused;
    u8 netID;
    u8 baseOwnerNetID;
    u8 forceExit;
    u8 showBlockedEntranceMessage;
} BaseTransitionContext;

typedef struct DiggerDrillContext {
    FieldSystem *fieldSystem;
    SysTask *sysTask;
    Menu *menu;
    int state;
    u8 unused;
    u8 timer;
    u8 hasExistingBase;
} DiggerDrillContext;

typedef struct BaseTransitionPromptEvent {
    u16 x;
    u16 z;
    u8 netID;
    u8 baseOwnerNetID;
    u8 dir;
    u8 entering; // false if exiting
} BaseTransitionPromptEvent;

typedef struct BaseTransitionEvent {
    u8 baseOwnerNetID;
    u8 success;
    u8 entering; // false if exiting
} BaseTransitionEvent;

typedef struct SecretBaseCreateEvent {
    u8 netID;
    u8 type;
} SecretBaseCreateEvent;

typedef struct FlagRankUpEvent {
    u8 netID;
    u8 prevFlagRank;
} FlagRankUpEvent;

typedef struct FlagRankUpContext {
    int state;
    u8 unused;
    u8 prevFlagRank;
} FlagRankUpContext;

typedef struct GoodInteractionEvent {
    u8 netID;
    u8 bankEntry;
} GoodInteractionEvent;

void SecretBases_CalculateBaseCollision(SecretBase *secretBase, u32 *baseCollision);
void SecretBases_SendBaseEntrancesBuffer(void);
void SecretBases_ClearAllBaseEntranceProps(void);
void SecretBases_SetBaseEntrancePropLocation(int x, int z, int dir, int netID);
void SecretBases_StartMoveToFromSecretBaseTask(FieldSystem *fieldSystem, int x, int z, int dir, int netID, BOOL forceExit);
void SecretBases_StartExitBasePromptTask(FieldSystem *fieldSystem, int x, int z, int dir, int baseOwnerNetID, int netID);
void SecretBases_StartEnterBasePromptTask(FieldSystem *fieldSystem, int x, int z, int dir, int baseOwnerNetID, int netID);
BOOL SecretBases_TryEnterBase(int baseOwnerNetID, int netID);
void SecretBases_ExitBase(int baseOwnerNetID, int netID, BOOL forceExit);
void SecretBases_CreateBase(void);
void SecretBases_ClearBaseEntranceProp(int netID);
void SecretBases_DrawBaseEntrancesTask(SysTask *unused, void *unused1);
void ov23_0224DC08(void);
void ov23_0224DC24(void);

extern SecretBasesEnv *secretBasesEnv;

extern const WindowTemplate sYesNoWindowTemplate;

extern const WindowTemplate sLeaveOpenOrCloseWindowTemplate;

// clang-format off
// these refer to a 8x2 grid of secret bases, not the grid of walkable tiles
extern u8 sSecretBaseXCoordinates[];

// these refer to a 8x2 grid of secret bases, not the grid of walkable tiles
extern u8 sSecretBaseZCoordinates[];
// clang-format on

int SecretBases_GetOwnerNetIDFromCoordinates(int x, int z);

BOOL SecretBases_AreCoordinatesOnBaseExit(int x, int z);

void SecretBases_GetBaseExitCoordinates(int netID, BaseEntrance *out);

void SecretBases_GetBaseExitCoordinatesOverrideNetID(int netID, BaseEntrance *out);

void SecretBasesEnv_Init(void *dest, FieldSystem *fieldSystem);

void SecretBases_LoadCurrentPlayerBase(FieldSystem *fieldSystem);

void SecretBases_AddGoodCollisionToBaseCollision(int x, int z, const u8 *goodCollision, u32 *baseCollision);

void SecretBases_CalculateBaseCollision(SecretBase *secretBase, u32 *baseCollision);

void SecretBases_DisableBaseEntranceGraphics(void);

void SecretBases_EnableBaseEntranceGraphics(void);

void SecretBasesEnv_Free(void);

void SecretBases_ResetAllBaseInfo(void);

void SecretBases_ClearAllBaseInfo(void);

int SecretBasesEnv_Size(void);

void SecretBases_ClearBaseEntranceData(int netID);

void SecretBases_RemoveBaseEntrance(int netID);

void SecretBases_ResumeFieldSystem(int unused);

int SecretBases_GetEntranceOwnerNetIDFromCoords(int x, int z);

void SecretBases_ProcessBaseTransitionPromptEvent(int unused0, int unused1, void *data, void *unused3);

void SecretBases_ProcessFailedBaseEnter(int unused0, int unused1, void *data, void *unused3);

int CommPacketSizeOf_BaseTransitionPromptEvent(void);

void SecretBases_ProcessBaseTransitionEvent(int netID, int unused1, void *data, void *unused3);

int CommPacketSizeOf_BaseTransitionEvent(void);

BOOL SecretBases_TryEnterBase(int baseOwnerNetID, int netID);

void SecretBases_ExitBase(int baseOwnerNetID, int netID, BOOL forceExit);

BOOL SecretBases_CheckForEnterExit(int netID, int x, int z);

void SecretBases_EndBaseTransitionPromptTaskSuccess(SysTask *sysTask, void *data);

void SecretBases_EndBaseTransitionPromptTaskFail(SysTask *sysTask, void *data);

void SecretBases_ExitBasePromptTask(SysTask *sysTask, void *data);

void SecretBases_StartExitBasePromptTask(FieldSystem *fieldSystem, int x, int z, int dir, int netID, int baseOwnerNetID);

BaseTransitionContext *BaseTransitionContext_New(FieldSystem *fieldSystem, int x, int z, int dir, int netID, int baseOwnerNetID);

int SecretBases_CountPlayersInBase(int ownerNetID, BOOL useServerLocation);

Menu *SecretBases_MakeLeaveOpenOrCloseMenu(BgConfig *bgConfig, const WindowTemplate *windowTemplate, u16 tile, u8 palette, enum HeapID heapID);

void SecretBases_EnterBasePromptTask(SysTask *sysTask, void *data);

void SecretBases_StartEnterBasePromptTask(FieldSystem *fieldSystem, int x, int z, int dir, int netID, int baseOwnerNetID);

int CommPacketSizeOf_BaseExitEvent(void);

void SecretBases_ProcessBaseExitEvent(int unused0, int unused1, void *data, void *unused3);

void SecretBases_RequestClearTransitioningStatus(void)
{
    CommSys_SendMessage(56);
}

void SecretBases_ClearTransitioningStatus(int netID, int unused1, void *unused2, void *unused3)
{
    secretBasesEnv->baseTransitioningOwnerNetIDs[netID] = NETID_NONE;
    secretBasesEnv->baseEnteringOwnerNetIDs[netID] = NETID_NONE;
}

BOOL SecretBases_IsPlayerMidBaseTransition(int netID)
{
    if (secretBasesEnv) {
        if (secretBasesEnv->baseTransitioningOwnerNetIDs[netID] != NETID_NONE) {
            return TRUE;
        }
    }

    return FALSE;
}

void SecretBases_SetEntranceForPlayer(int x, int z, int dir, int netID)
{
    SecretBaseInfo *baseInfo = &secretBasesEnv->baseInfo[netID];

    if (baseInfo) {
        SecretBase *secretBase = (SecretBase *)baseInfo->secretBase;

        SecretBase_SetEntrance(secretBase, x, z, CommPlayer_GetOppositeDir(dir));
        baseInfo->ownerNetID = netID;
    }
}

void SecretBases_SendBaseInfo(void)
{
    SecretBase *unused = (SecretBase *)secretBasesEnv->baseInfo[NETID_CURRENT_PLAYER_BASE].secretBase;
    int unused2 = CommSys_CurNetId();

    CommSys_WriteToQueue(53, &secretBasesEnv->baseInfo[NETID_CURRENT_PLAYER_BASE], sizeof(SecretBaseInfo));
}

void SecretBases_SendEnteredBase(int baseOwnerNetID)
{
    CommSys_WriteToQueueServer(54, &secretBasesEnv->baseInfo[baseOwnerNetID], sizeof(SecretBaseInfo));
}

void SecretBases_ProcessBaseEnter(int unused0, int unused1, void *data, void *unused3)
{
    SecretBaseInfo *baseInfo = data;

    if (!secretBasesEnv) {
        return;
    }

    if (CommSys_CurNetId() == baseInfo->visitorNetID && secretBasesEnv->moveStatus == MOVE_STATUS_ERROR_WHILE_ENTERING) {
        secretBasesEnv->moveStatus = MOVE_STATUS_NONE;

        CommPlayerMan_ResumeFieldSystem();
        CommSys_SendMessage(56);
        CommPlayer_SendPos(FALSE);

        ov23_0224DC24();
        return;
    }

    secretBasesEnv->moveStatus = MOVE_STATUS_ENTERING_2;

    int baseOwnerNetID = baseInfo->ownerNetID;
    GF_ASSERT(baseOwnerNetID < SECRET_BASE_COUNT);

    baseInfo = &secretBasesEnv->baseInfo[baseOwnerNetID];
    MI_CpuCopy8(data, baseInfo, sizeof(SecretBaseInfo));

    secretBasesEnv->occupiedBaseOwnerIDs[baseInfo->visitorNetID] = baseInfo->ownerNetID;

    if (baseInfo->ownerNetID != NETID_CURRENT_PLAYER_BASE) {
        secretBasesEnv->visitedBaseOwnerNetIDs[baseInfo->visitorNetID] = baseInfo->ownerNetID;
    }

    BaseEntrance exit;
    SecretBases_GetBaseExitCoordinatesOverrideNetID(baseInfo->ownerNetID, &exit);

    if (CommSys_CurNetId() == baseInfo->visitorNetID) {
        secretBasesEnv->currentPlayerInBase = TRUE;
        SecretBases_StartMoveToFromSecretBaseTask(secretBasesEnv->fieldSystem, exit.x, exit.z - 1, DIR_NORTH, baseInfo->visitorNetID, FALSE);
        secretBasesEnv->currentOccupiedBaseInfo = baseInfo;

        SecretBase *secretBase = (SecretBase *)baseInfo->secretBase;

        secretBasesEnv->currentBaseReturnXCoord = SecretBase_GetEntranceXCoord(secretBase);
        secretBasesEnv->currentBaseReturnZCoord = SecretBase_GetEntranceZCoord(secretBase);
        secretBasesEnv->currentBaseReturnDir = SecretBase_GetEntranceDir(secretBase);

        UndergroundMan_SendPlayerState();
    } else {
        UndergroundPlayer_MoveToFromSecretBaseClient(baseInfo->visitorNetID, exit.x, exit.z, DIR_NORTH);
    }
}

void SecretBases_ProcessBaseInfo(int netID, int unused1, void *data, void *unused3)
{
    u8 *info = data;
    if (!secretBasesEnv) {
        return;
    }

    SecretBaseInfo *baseInfo = &secretBasesEnv->baseInfo[netID];
    MI_CpuCopy8(info, baseInfo, sizeof(SecretBaseInfo));
    baseInfo->ownerNetID = netID;

    secretBasesEnv->dummy = 1;

    SecretBase *secretBase = (SecretBase *)baseInfo->secretBase;

    secretBasesEnv->baseEntrancesServer[netID].x = SecretBase_GetEntranceXCoord(secretBase);
    secretBasesEnv->baseEntrancesServer[netID].z = SecretBase_GetEntranceZCoord(secretBase);
    secretBasesEnv->baseEntrancesServer[netID].dir = SecretBase_GetEntranceDir(secretBase);

    SecretBases_SendBaseEntrancesBuffer();
    SecretBases_CalculateBaseCollision(secretBase, secretBasesEnv->baseCollisions[netID]);
    SecretBases_RemoveNewLinkFromBase(netID);
}

int CommPacketSizeOf_SecretBaseInfo(void)
{
    return sizeof(SecretBaseInfo);
}

BOOL SecretBases_HaveLinksReceivedBaseData(void)
{
    return secretBasesEnv->linksReceivedBaseData;
}

void SecretBases_ClearLinksReceivedBaseData(void)
{
    secretBasesEnv->linksReceivedBaseData = FALSE;
}

void SecretBases_SendBaseEntrancesBuffer(void)
{
    int index = 0;

    for (int netID = 0; netID < MAX_CONNECTED_PLAYERS; netID++) {
        BaseEntrance *entrance = &secretBasesEnv->baseEntrancesServer[netID];

        secretBasesEnv->baseEntrancesBuffer[index] = entrance->x & 0xFF;
        index++;
        secretBasesEnv->baseEntrancesBuffer[index] = ((entrance->x >> 8) & 0xF) + ((entrance->z >> 4) & 0xF0);
        index++;
        secretBasesEnv->baseEntrancesBuffer[index] = entrance->z & 0xFF;
        index++;
        secretBasesEnv->baseEntrancesBuffer[index] = entrance->dir;
        index++;
    }

    CommSys_WriteToQueueServer(55, &secretBasesEnv->baseEntrancesBuffer, sizeof(secretBasesEnv->baseEntrancesBuffer));
}

void SecretBases_ProcessBaseEntrancesBuffer(int unused0, int unused1, void *data, void *unused3)
{
    u8 *baseEntrancesBuffer = (u8 *)data;
    BaseEntrance temp;
    BaseEntrance *tempPtr;

    if (!secretBasesEnv) {
        return;
    }

    for (int netID = 0; netID < MAX_CONNECTED_PLAYERS; netID++) {
        SecretBases_ClearBaseEntranceProp(netID);
    }

    int index = 0;

    for (int netID = 0; netID < MAX_CONNECTED_PLAYERS; netID++) {
        BaseEntrance *baseEntrance = &secretBasesEnv->baseEntrances[netID];
        tempPtr = &temp;
        tempPtr->x = baseEntrancesBuffer[index];
        index++;
        tempPtr->x += (int)baseEntrancesBuffer[index] << 8 & 0xF00;
        tempPtr->z = (int)baseEntrancesBuffer[index] << 4 & 0xF00;
        index++;
        tempPtr->z += baseEntrancesBuffer[index];
        index++;
        tempPtr->dir = baseEntrancesBuffer[index];
        index++;

        if (tempPtr->x != ENTRANCE_LOCATION_NONE && tempPtr->z != ENTRANCE_LOCATION_NONE) {
            MI_CpuCopy8(tempPtr, baseEntrance, sizeof(BaseEntrance));
            SecretBases_SetBaseEntrancePropLocation(tempPtr->x, tempPtr->z, tempPtr->dir, netID);
        }
    }

    secretBasesEnv->linksReceivedBaseData = TRUE;
}

int CommPacketSizeOf_BaseEntrancesBuffer(void)
{
    return sizeof(secretBasesEnv->baseEntrancesBuffer);
}

void SecretBases_SetBaseEntrancePropLocation(int x, int z, int dir, int netID)
{
    secretBasesEnv->baseEntrancePropDirs[netID] = dir;
    secretBasesEnv->baseEntrancePropXCoords[netID] = x;
    secretBasesEnv->baseEntrancePropZCoords[netID] = z;
}

void SecretBases_DrawBaseEntrancesTask(SysTask *unused, void *unused1);

void SecretBases_ClearBaseEntranceProp(int netID);

void SecretBases_ClearAllBaseEntranceProps(void);

BOOL SecretBases_StopFieldMap(FieldTask *task);

BOOL SecretBases_ResumeFieldMap(FieldTask *task);

BOOL SecretBases_MoveToFromSecretBaseTask(FieldTask *task);

void SecretBases_StartMoveToFromSecretBaseTask(FieldSystem *fieldSystem, int x, int z, int dir, int netID, BOOL forceExit);

void SecretBases_DiggerDrillTask(SysTask *sysTask, void *data);

void SecretBases_UseDiggerDrill(void);

int CommPacketSizeOf_SecretBaseCreateEvent(void);

void SecretBases_ProcessBaseCreateRequest(int netID, int unused1, void *data, void *unused3);

void SecretBases_EndDiggerDrillTask(SysTask *sysTask, void *data);

void SecretBases_StartDiggerDrillTask(void);

void SecretBases_ProcessBaseCreateEvent(int unused0, int unused1, void *data, void *unused3);

BOOL SecretBases_GetQueuedMessage(String *dest);

SecretBase *SecretBases_GetCurrentOccupiedBase(SaveData *saveData);

// refers to a 8x2 grid of secret bases, not the grid of walkable tiles
int SecretBases_GetBaseXCoordinate(void);

// refers to a 8x2 grid of secret bases, not the grid of walkable tiles
int SecretBases_GetBaseZCoordinate(void);

BOOL SecretBases_AreCoordinatesWalkable(int x, int z);

void SecretBases_CreateBase(void);

int SecretBases_PrintBaseDecorationMessage(int bankEntry);

void SecretBases_EraseBaseDecorationMessageBox(void);

void SecretBases_SetGoodNameForPrinter(enum Good goodID);

void SecretBases_SetTwoDigitNumberWithIndexForPrinter(int num, int index);

enum Good SecretBases_GetGoodWithCollisionAtCoordinates(SecretBase *secretBase, int xWithinBase, int zWithinBase);

BOOL SecretBases_CheckForInteractableGood(int netID, CoordinatesU16 *coordinates);

void SecretBases_ProcessGoodInteractionEvent(int unused0, int unused1, void *data, void *unused3);

int CommPacketSizeOf_GoodInteractionEvent(void);

void SecretBases_QueueObtainedFlagMessage(int netID, int flagOwnerNetID);

void SecretBases_QueueTookFlagMessage(int netID, int victimNetID);

void SecretBases_QueueTookBackFlagMessage(int netID);

void SecretBases_UpdatePCMapProp(FlagRankUpContext *ctx);

void SecretBases_EndFlagRankUpTask(SysTask *sysTask, void *ctx);

void SecretBases_FlagRankUpTask(SysTask *sysTask, void *data);

void SecretBases_ProcessFlagRankUp(int netID, int unused1, void *data, void *unused3);

void SecretBases_ProcessFlagRankUpEvent(int unused0, int unused1, void *data, void *unused3);

int CommPacketSizeOf_FlagRankUpEvent(void);

enum Good SecretBases_GetPlacedGoodAtCoordinates(SecretBase *secretBase, int xWithinBase, int zWithinBase);

enum Trap SecretBases_GetTrapIDFromGoodID(enum Good goodID);

BOOL SecretBases_CheckPlayerTriggeredTool(int netID);

BOOL SecretBases_ClearToolEffectFlag(int netID);

void SecretBases_HandleDisconnectedPlayers(int unused);

BOOL SecretBases_RemovePlayerFromBase(int netID, BOOL forceExit);

void SecretBases_AbortBaseEnter(void);

void SecretBases_FlagEnteringBaseAsClient(void);

// if a new link joins while already in their secret base, kick them out
void SecretBases_RemoveNewLinkFromBase(int netID);

int SecretBases_GetCurrentBaseReturnXCoord(void);

int SecretBases_GetCurrentBaseReturnZCoord(void);

int SecretBases_GetCurrentBaseReturnDir(void);

void SecretBases_SetBaseReturnXCoord(int netID, int x);

void SecretBases_SetBaseReturnZCoord(int netID, int z);

void SecretBases_SetBaseReturnDir(int netID, int dir);

void SecretBases_SetEntranceGraphicsEnabled(BOOL enabled);

void ov23_0224DC08(void);

void ov23_0224DC24(void);
