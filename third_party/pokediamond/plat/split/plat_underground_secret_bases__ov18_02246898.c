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

static void SecretBases_CalculateBaseCollision(SecretBase *secretBase, u32 *baseCollision);
static void SecretBases_SendBaseEntrancesBuffer(void);
static void SecretBases_ClearAllBaseEntranceProps(void);
void SecretBases_SetBaseEntrancePropLocation(int x, int z, int dir, int netID);
static void SecretBases_StartMoveToFromSecretBaseTask(FieldSystem *fieldSystem, int x, int z, int dir, int netID, BOOL forceExit);
static void SecretBases_StartExitBasePromptTask(FieldSystem *fieldSystem, int x, int z, int dir, int baseOwnerNetID, int netID);
static void SecretBases_StartEnterBasePromptTask(FieldSystem *fieldSystem, int x, int z, int dir, int baseOwnerNetID, int netID);
static BOOL SecretBases_TryEnterBase(int baseOwnerNetID, int netID);
static void SecretBases_ExitBase(int baseOwnerNetID, int netID, BOOL forceExit);
void SecretBases_CreateBase(void);
void SecretBases_ClearBaseEntranceProp(int netID);
static void SecretBases_DrawBaseEntrancesTask(SysTask *unused, void *unused1);
static void ov23_0224DC08(void);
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

void SecretBases_RequestClearTransitioningStatus(void);

void SecretBases_ClearTransitioningStatus(int netID, int unused1, void *unused2, void *unused3);

BOOL SecretBases_IsPlayerMidBaseTransition(int netID);

void SecretBases_SetEntranceForPlayer(int x, int z, int dir, int netID);

void SecretBases_SendBaseInfo(void);

void SecretBases_SendEnteredBase(int baseOwnerNetID);

void SecretBases_ProcessBaseEnter(int unused0, int unused1, void *data, void *unused3);

void SecretBases_ProcessBaseInfo(int netID, int unused1, void *data, void *unused3);

int CommPacketSizeOf_SecretBaseInfo(void);

BOOL SecretBases_HaveLinksReceivedBaseData(void);

void SecretBases_ClearLinksReceivedBaseData(void);

void SecretBases_SendBaseEntrancesBuffer(void);

void SecretBases_ProcessBaseEntrancesBuffer(int unused0, int unused1, void *data, void *unused3);

int CommPacketSizeOf_BaseEntrancesBuffer(void);

void SecretBases_SetBaseEntrancePropLocation(int x, int z, int dir, int netID);

void SecretBases_DrawBaseEntrancesTask(SysTask *unused, void *unused1);

void SecretBases_ClearBaseEntranceProp(int netID);

void SecretBases_ClearAllBaseEntranceProps(void);

BOOL SecretBases_StopFieldMap(FieldTask *task);

BOOL SecretBases_ResumeFieldMap(FieldTask *task);

BOOL SecretBases_MoveToFromSecretBaseTask(FieldTask *task);

void SecretBases_StartMoveToFromSecretBaseTask(FieldSystem *fieldSystem, int x, int z, int dir, int netID, BOOL forceExit);

void SecretBases_DiggerDrillTask(SysTask *sysTask, void *data)
{
    DiggerDrillContext *ctx = data;
    FieldSystem *fieldSystem = ctx->fieldSystem;
    BOOL canceled = FALSE;

    switch (ctx->state) {
    case DRILL_STATE_INIT:
        SecretBase *secretBase = SaveData_GetSecretBase(fieldSystem->saveData);

        ctx->hasExistingBase = SecretBase_IsActive(secretBase);

        CommPlayerMan_PauseFieldSystem();
        UndergroundTextPrinter_SetUndergroundTrapName(UndergroundMan_GetCommonTextPrinter(), TRAP_DIGGER_DRILL);
        Sound_PlayEffect(SEQ_SE_DP_DORIRU_sseq);

        ov5_021F58FC(PlayerAvatar_GetMapObject(fieldSystem->playerAvatar), 0, 0, 0);
        UndergroundTextPrinter_PrintText(UndergroundMan_GetCommonTextPrinter(), UndergroundCommon_Text_ItemWasUsed, FALSE, NULL);

        ctx->state = DRILL_STATE_WAIT;
        ctx->timer = 0;
        break;
    case DRILL_STATE_WAIT:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetCommonTextPrinter())) {
            ctx->timer++;

            if (ctx->timer > 30) {
                ctx->state = DRILL_STATE_CREATE_ENTRANCE;
            }
        }
        break;
    case DRILL_STATE_CREATE_ENTRANCE: {
        int x = CommPlayer_GetXInFrontOfPlayer(CommSys_CurNetId());
        int z = CommPlayer_GetZInFrontOfPlayer(CommSys_CurNetId());
        int dir = CommPlayer_GetOppositeDir(PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar));

        UndergroundTextPrinter_PrintText(UndergroundMan_GetCommonTextPrinter(), UndergroundCommon_Text_DiscoveredCavern, FALSE, NULL);
        SecretBases_SetBaseEntrancePropLocation(x, z, dir, NETID_CURRENT_PLAYER_BASE);
        ov5_021F5634(fieldSystem, x, 0, z);

        ctx->state = DRILL_STATE_PRINT_PROMPT;
    } break;
    case DRILL_STATE_PRINT_PROMPT:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetCommonTextPrinter())) {
            int bankEntry;

            if (SecretBases_CountPlayersInBase(CommSys_CurNetId(), FALSE) != 0) {
                bankEntry = UndergroundCommon_Text_CantMoveBaseSomeoneInside;
                ctx->state = DRILL_STATE_CANCEL_AFTER_BUTTON_PRESS;
            } else if (ctx->hasExistingBase) {
                bankEntry = UndergroundCommon_Text_MoveBasePrompt;
                ctx->state = DRILL_STATE_OPEN_CONFIRM_MENU;
            } else {
                bankEntry = UndergroundCommon_Text_MakeBasePrompt;
                ctx->state = DRILL_STATE_OPEN_CONFIRM_MENU;
            }

            UndergroundTextPrinter_PrintText(UndergroundMan_GetCommonTextPrinter(), bankEntry, FALSE, NULL);
        }
        break;
    case DRILL_STATE_CANCEL_AFTER_BUTTON_PRESS:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetCommonTextPrinter())) {
            if (JOY_NEW(PAD_BUTTON_A)) {
                canceled = TRUE;
            }
        }
        break;
    case DRILL_STATE_OPEN_CONFIRM_MENU:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetCommonTextPrinter())) {
            ctx->menu = Menu_MakeYesNoChoice(fieldSystem->bgConfig, &sYesNoWindowTemplate, BASE_TILE_STANDARD_WINDOW_FRAME, 11, HEAP_ID_FIELD1);
            ctx->state = 6;
        }
        break;
    case DRILL_STATE_CONFIRM:
        u32 input = Menu_ProcessInputAndHandleExit(ctx->menu, HEAP_ID_FIELD1);

        if (input == MENU_YES) {
            ctx->state = DRILL_STATE_REMOVE_DRILL;
            ctx->menu = NULL;
        } else if (input != MENU_NOTHING_CHOSEN) {
            canceled = TRUE;
            ctx->menu = NULL;
        }
        break;
    case DRILL_STATE_REMOVE_DRILL:
        UndergroundMenu_RemoveSelectedTrap(TRAP_DIGGER_DRILL);
        UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetCommonTextPrinter());
        CommManUnderground_CloseSecretBase();
        ctx->state = DRILL_STATE_CREATE_BASE_AND_END;
        break;
    case DRILL_STATE_CREATE_BASE_AND_END:
        if (CommServerClient_IsInClosedSecretBase() && CommSys_CurNetId() == 0) {
            u8 type = BASE_CREATE_REQ_NEW_BASE;

            if (ctx->hasExistingBase) {
                type = BASE_CREATE_REQ_MOVE_BASE;
            }

            SecretBases_CreateBase();

            CommSys_SendDataFixedSize(86, &type);
            SysTask_Done(sysTask);
            Heap_Free(ctx);

            UndergroundMan_ClearCurrentSysTaskInfo();
            return;
        }
        break;
    }

    if (canceled) {
        UndergroundTextPrinter_PrintText(UndergroundMan_GetCommonTextPrinter(), UndergroundCommon_Text_ClosedHole, TRUE, SecretBases_ResumeFieldSystem);
        SecretBases_ClearBaseEntranceProp(NETID_CURRENT_PLAYER_BASE);

        int x = CommPlayer_GetXInFrontOfPlayer(CommSys_CurNetId());
        int z = CommPlayer_GetZInFrontOfPlayer(CommSys_CurNetId());

        ov5_021F5634(fieldSystem, x, 0, z);

        SysTask_Done(sysTask);
        Heap_Free(ctx);

        UndergroundMan_ClearCurrentSysTaskInfo();
        ov23_0224DC24();
    }
}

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
