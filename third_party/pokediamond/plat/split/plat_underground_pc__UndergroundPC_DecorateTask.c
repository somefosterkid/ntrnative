#include "pch/global_pch.h"
#include "underground/pc.h"

#include <nitro.h>
#include <string.h>

#include "constants/field_base_tiles.h"
#include "constants/map_object.h"

#include "field/field_system.h"
#include "underground/base_decoration.h"
#include "underground/item_list_menu.h"
#include "underground/manager.h"
#include "underground/menus.h"
#include "underground/mining.h"
#include "underground/player.h"
#include "underground/records.h"
#include "underground/secret_bases.h"
#include "underground/spheres.h"
#include "underground/text_printer.h"
#include "underground/traps.h"
#include "underground/vendors.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "camera.h"
#include "comm_player_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "coordinates.h"
#include "field_system.h"
#include "field_task.h"
#include "heap.h"
#include "list_menu.h"
#include "location.h"
#include "menu.h"
#include "message.h"
#include "player_avatar.h"
#include "render_window.h"
#include "save_player.h"
#include "screen_fade.h"
#include "scroll_prompts.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "system_flags.h"
#include "underground.h"
#include "unk_02033200.h"
#include "vars_flags.h"

#include "res/text/bank/underground_capture_flag.h"
#include "res/text/bank/underground_common.h"
#include "res/text/bank/underground_pc.h"

enum UndergroundPCMenuState {
    UG_PC_MENU_STATE_INIT = 0,
    UG_PC_MENU_STATE_MAIN,
    UG_PC_MENU_STATE_EXIT,
    UG_PC_MENU_STATE_DECORATE,
    UG_PC_MENU_STATE_INIT_CHECK_FLAGS = 6,
    UG_PC_MENU_STATE_CHECK_FLAGS,
    UG_PC_MENU_STATE_INIT_RADAR_MENU,
    UG_PC_MENU_STATE_RADAR_MENU_MAIN,
    UG_PC_MENU_STATE_START_TREASURE_RADAR,
    UG_PC_MENU_STATE_TREASURE_RADAR_NOT_AVAILABLE,
    UG_PC_MENU_STATE_START_SPHERE_RADAR,
    UG_PC_MENU_STATE_SPHERE_RADAR_NOT_AVAILABLE,
    UG_PC_MENU_STATE_START_TRAP_RADAR,
    UG_PC_MENU_STATE_TRAP_RADAR_NOT_AVAILABLE,
    UG_PC_MENU_STATE_EXIT_RADAR_ON_BUTTON_PRESS,
    UG_PC_MENU_STATE_INIT_STORE_GOODS,
    UG_PC_MENU_STATE_STORE_GOODS,
    UG_PC_MENU_STATE_STORE_GOODS_WAIT_FOR_MESSAGE,
    UG_PC_MENU_STATE_INIT_WITHDRAW_GOODS,
    UG_PC_MENU_STATE_WITHDRAW_GOODS,
    UG_PC_MENU_STATE_WITHDRAW_GOODS_WAIT_FOR_MESSAGE,
    UG_PC_MENU_STATE_WAIT_FOR_MESSAGE,
};

enum UndergroundPCMenuOption {
    UG_PC_MENU_OPTION_DECORATE = 0,
    UG_PC_MENU_OPTION_STORE_GOODS,
    UG_PC_MENU_OPTION_RECEIVE_GOODS,
    UG_PC_MENU_OPTION_CHECK_FLAGS,
    UG_PC_MENU_OPTION_USE_RADAR,
};

enum RadarMenuOption {
    RADAR_MENU_OPTION_TREASURE = 0,
    RADAR_MENU_OPTION_SPHERE,
    RADAR_MENU_OPTION_TRAP,
};

enum TakeFlagPromptState {
    TAKE_FLAG_PROMPT_STATE_INIT = 0,
    TAKE_FLAG_PROMPT_STATE_MAIN,
    TAKE_FLAG_PROMPT_STATE_EXIT,
};

enum DecorateState {
    DECORATE_STATE_FADE = 0,
    DECORATE_STATE_UPDATE_CAMERA,
    DECORATE_STATE_START,
    DECORATE_STATE_MAIN,
    DECORATE_STATE_REVERT_CAMERA,
    DECORATE_STATE_END,
};

typedef struct PCInteraction {
    u8 playerNetID;
    u8 pcNetID;
    u8 canTakeFlag;
} PCInteraction;

typedef struct DecorateContext {
    int state;
    int dummy;
    u8 unused;
} DecorateContext;

typedef struct TakeFlagPromptContext {
    int state;
    FieldSystem *fieldSystem;
    Menu *menu;
    PCInteraction pcInteraction;
    SysTask *sysTask;
} TakeFlagPromptContext;

void UndergroundPC_StartTakeFlagPromptTask(FieldSystem *fieldSystem, PCInteraction *pcInteraction);
void UndergroundPC_OpenPCMenu(FieldSystem *fieldSystem);
void UndergroundPC_UpdateCursorPos(UndergroundMenu *menu);

extern const WindowTemplate sYesNoWindowTemplate;


BOOL UndergroundPC_DecorateTask(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    DecorateContext *ctx = FieldTask_GetEnv(task);

    switch (ctx->state) {
    case DECORATE_STATE_FADE:
        Sound_PlayEffect(SEQ_SE_DP_PC_LOGIN_sseq);
        StartScreenFade(FADE_SUB_THEN_MAIN, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 6, 1, HEAP_ID_FIELD1);
        ctx->state = DECORATE_STATE_UPDATE_CAMERA;
        break;
    case DECORATE_STATE_UPDATE_CAMERA:
        if (IsScreenFadeDone()) {
            PlayerAvatar_SetVisible(fieldSystem->playerAvatar, FALSE);

            UndergroundPC_MoveCamera(TRUE, fieldSystem);
            StartScreenFade(FADE_MAIN_THEN_SUB, FADE_TYPE_CLAMP_IN, FADE_TYPE_CLAMP_IN, COLOR_BLACK, 6, 1, HEAP_ID_FIELD1);
            ctx->state = DECORATE_STATE_START;
        }
        break;
    case DECORATE_STATE_START:
        if (IsScreenFadeDone()) {
            BaseDecoration_StartDecorationMenuTask(fieldSystem, task);
            ctx->state = DECORATE_STATE_MAIN;
        }
        break;
    case DECORATE_STATE_MAIN:
        Sound_PlayEffect(SEQ_SE_DP_PC_LOGOFF_sseq);
        StartScreenFade(FADE_SUB_THEN_MAIN, FADE_TYPE_CLAMP_OUT, FADE_TYPE_CLAMP_OUT, COLOR_BLACK, 6, 1, HEAP_ID_FIELD1);
        ctx->state = DECORATE_STATE_REVERT_CAMERA;
        break;
    case DECORATE_STATE_REVERT_CAMERA:
        if (IsScreenFadeDone()) {
            PlayerAvatar_SetVisible(fieldSystem->playerAvatar, TRUE);
            UndergroundPC_MoveCamera(FALSE, fieldSystem);
            StartScreenFade(FADE_MAIN_THEN_SUB, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 6, 1, HEAP_ID_FIELD1);
            ctx->state = DECORATE_STATE_END;
        }
        break;
    case DECORATE_STATE_END:
        if (IsScreenFadeDone()) {
            SecretBases_LoadCurrentPlayerBase(fieldSystem);
            SystemFlag_SetDecoratedSecretBase(SaveData_GetVarsFlags(fieldSystem->saveData));
            UndergroundPC_OpenPCMenu(fieldSystem);
            Heap_Free(ctx);
            return TRUE;
        }
        break;
    }

    return FALSE;
}
