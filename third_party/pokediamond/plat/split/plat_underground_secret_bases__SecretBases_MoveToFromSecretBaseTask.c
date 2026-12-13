#include "pch/global_pch.h"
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


// D/P: PlayerAvatar_SetMapObjMovement has no speed parameter (Platinum: PlayerAvatar_SetMapObjMovement(playerAvatar, movementAction, speed))
void PlayerAvatar_SetMapObjMovementDP(PlayerAvatar *playerAvatar, enum MovementAction movementAction);

BOOL SecretBases_MoveToFromSecretBaseTask(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    BaseTransitionContext *ctx = FieldTask_GetEnv(task);

    switch (ctx->state) {
    case MOVE_STATE_INIT:
        SecretBases_SetEntranceGraphicsEnabled(FALSE);
        ov23_0224DC08();

        ctx->initialConnectedCount = CommSys_ConnectedCount();

        CommSys_DisableSendMovementData();
        Spheres_DisableBuriedSphereSparkles();

        if (CommManUnderground_TryEnterBaseTransitionState()) {
            ctx->state = MOVE_STATE_FADE_OUT;
        }
        break;
    case MOVE_STATE_FADE_OUT:
        FinishScreenFade();
        StartScreenFade(FADE_SUB_THEN_MAIN, FADE_TYPE_CIRCLE_OUT, FADE_TYPE_TOP_HALF_CIRCLE_OUT, COLOR_BLACK, 6, 1, HEAP_ID_FIELD1);
        UndergroundTopScreen_EndTask(fieldSystem->ugTopScreenCtx);
        Sound_PlayEffect(SEQ_SE_DP_KAIDAN2_sseq);
        ctx->state++;
        break;
    case MOVE_STATE_WAIT_FOR_FADE_OUT:
        if (IsScreenFadeDone()) {
            if (fieldSystem->ugTopScreenCtx == NULL) {
                ctx->state++;
            }
        }
        break;
    case MOVE_STATE_STOP_FIELD_MAP:
        if (SecretBases_StopFieldMap(task)) {
            ctx->state++;
        }
        break;
    case MOVE_STATE_UPDATE_LOCATION:
        Location nextLocation;
        nextLocation.mapHeaderID = ctx->mapHeaderID;
        nextLocation.warpId = ctx->warpID;
        nextLocation.x = ctx->x;
        nextLocation.z = ctx->z;
        nextLocation.faceDirection = ctx->dir;
        sub_020544F0(task, &nextLocation);
        ctx->state++;
        break;
    case MOVE_STATE_RESUME_FIELD_MAP:
        if (SecretBases_ResumeFieldMap(task)) {
            ctx->state++;
        }
        break;
    case MOVE_STATE_FADE_IN:
        fieldSystem->ugTopScreenCtx = UndergroundTopScreen_StartTask(fieldSystem);
        FinishScreenFade();
        StartScreenFade(FADE_MAIN_THEN_SUB, FADE_TYPE_CIRCLE_IN, FADE_TYPE_TOP_HALF_CIRCLE_IN, COLOR_BLACK, 6, 1, HEAP_ID_FIELD1);
        ctx->state++;
        break;
    case MOVE_STATE_WAIT_FOR_FADE_IN:
        if (!IsScreenFadeDone()) {
            break;
        }

        if (CommServerClient_IsInClosedSecretBase() && !UndergroundMan_AreCoordinatesInSecretBase(ctx->x, ctx->z)) {
            ctx->showBlockedEntranceMessage = FALSE;
        } else {
            ctx->showBlockedEntranceMessage = TRUE;
        }

        CommSys_EnableSendMovementData();
        CommPlayerMan_PauseFieldSystem();

        Graphics_LoadPalette(NARC_INDEX_DATA__UG_TRAP, text_window_NCLR, PAL_LOAD_MAIN_BG, PLTT_OFFSET(10), PALETTE_SIZE_BYTES * 4, HEAP_ID_FIELD1);
        LoadStandardWindowGraphics(fieldSystem->bgConfig, BG_LAYER_MAIN_3, BASE_TILE_STANDARD_WINDOW_FRAME, 11, STANDARD_WINDOW_UNDERGROUND, HEAP_ID_FIELD1);

        if (ctx->forceExit) {
            CommPlayerMan_ClearPauseContextBits();
            UndergroundTextPrinter_PrintText(UndergroundMan_GetCommonTextPrinter(), UndergroundCommon_Text_EscapedToAvoidDanger, FALSE, NULL);
            ctx->state = MOVE_STATE_END_AFTER_TEXT_OR_NEW_LINK;
        } else if (!secretBasesEnv->currentPlayerInBase) {
            ctx->state = MOVE_STATE_END;
        } else {
            ctx->timer = 0;
            ctx->state = MOVE_STATE_FRAME_DELAY;
        }
        break;
    case MOVE_STATE_FRAME_DELAY:
        ctx->timer++;
        ctx->timer = 0;
        ctx->state = MOVE_STATE_WAIT;
        break;
    case MOVE_STATE_WAIT:
        ctx->timer++;

        if (ctx->timer > 10) {
            if (!CommServerClient_IsInClosedSecretBase() || !ctx->showBlockedEntranceMessage) {
                ctx->state = MOVE_STATE_END;
            } else {
                ctx->state = MOVE_STATE_BLOCK_ENTRANCE;
            }
        }
        break;
    case MOVE_STATE_BLOCK_ENTRANCE:
        CommPlayerMan_ForceDir();
        PlayerAvatar_SetMapObjMovementDP(fieldSystem->playerAvatar, MovementAction_TurnActionTowardsDir(DIR_SOUTH, MOVEMENT_ACTION_WALK_ON_SPOT_FAST_NORTH));
        CommPlayer_SetDir(DIR_SOUTH);
        UndergroundTextPrinter_PrintText(UndergroundMan_GetCommonTextPrinter(), UndergroundCommon_Text_BlockedEntranceToDecorate, FALSE, NULL);
        Sound_PlayEffect(SEQ_SE_DP_DOOR_sseq);
        ctx->state = MOVE_STATE_FACE_NORTH_AND_END_AFTER_TEXT;
        break;
    case MOVE_STATE_FACE_NORTH_AND_END_AFTER_TEXT:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetCommonTextPrinter())) {
            if (JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B)) {
                ctx->state = MOVE_STATE_END;
                UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetCommonTextPrinter());
                CommPlayer_SetDir(DIR_NORTH);
            }
        }
        break;
    case MOVE_STATE_END:
        if (CommServerClient_IsInClosedSecretBase() && !UndergroundMan_AreCoordinatesInSecretBase(ctx->x, ctx->z)) {
            CommManUnderground_ReopenSecretBase();
        } else {
            CommManUnderground_TryExitBaseTransitionState();
        }

        CommPlayerMan_ResumeFieldSystem();
        Heap_Free(ctx);

        if (CommServerClient_IsInClosedSecretBase() && UndergroundMan_AreCoordinatesInSecretBase(ctx->x, ctx->z)) {
            UndergroundMan_DeactivateRadar();
        } else {
            UndergroundMan_SetNormalRadarActive();
        }

        if (secretBasesEnv->moveStatus == MOVE_STATUS_ENTERING_AS_CLIENT && secretBasesEnv->currentPlayerInBase) {
            secretBasesEnv->moveStatus = MOVE_STATUS_EXIT_IF_HOST;
        } else {
            secretBasesEnv->moveStatus = MOVE_STATUS_NONE;
        }

        ov23_0224DC24();
        SecretBases_SetEntranceGraphicsEnabled(TRUE);
        return TRUE;
    case MOVE_STATE_END_AFTER_TEXT_OR_NEW_LINK:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetCommonTextPrinter())) {
            if (JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B)) {
                ctx->state = MOVE_STATE_END;
                UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetCommonTextPrinter());
                return FALSE;
            }
        }

        if (CommSys_ConnectedCount() > 1 && ctx->initialConnectedCount == 0) {
            ctx->state = MOVE_STATE_END;
            UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetCommonTextPrinter());
        }
        break;
    }

    return FALSE;
}
