#include "pch/global_pch.h"
#define FieldTask_GetEnv TaskManager_GetEnvironment
#define FieldTask_GetFieldSystem TaskManager_GetFieldSystem
#define LoadStandardWindowGraphics LoadUserFrameGfx1
#define MessageLoader_Free DestroyMsgData
#define MessageLoader_GetNewString NewString_ReadMsgData
#define MessageLoader_Init NewMsgDataFromNarc
#define SaveData_GetTrainerInfo Save_PlayerData_GetProfile
#define StringList_AddFromMessageBank ListMenuItems_AppendFromMsgData
#define StringList_AddFromString ListMenuItems_AddItem
#define StringList_New ListMenuItems_New
#define StringTemplate_Default MessageFormat_New
#define StringTemplate_Format StringExpandPlaceholders
#define StringTemplate_Free MessageFormat_Delete
#define StringTemplate_SetPlayerName BufferPlayersName
#define String_Free String_Delete
#define String_Init String_New
#define TrainerInfo_Gender PlayerProfile_GetTrainerGender
#define Window_Add AddWindowParameterized
#define Window_DrawStandardFrame DrawFrameAndWindow1
#define Window_ScheduleCopyToVRAM ScheduleWindowCopyToVram
#define sStartMenuActions UNK_020F2ACC
#define DP_TEXT_BANK_START_MENU 323 // pl_msg.narc index of the start menu bank in D/P (Platinum: TEXT_BANK_START_MENU)
#define DP_START_MENU_WINDOW_BASE_TILE 0x23B // D/P start menu window base tile (Platinum: BASE_TILE_MESSAGE_WINDOW - 11 * 22)
#include "start_menu.h"

#include <nitro.h>

#include "constants/field/map_load.h"
#include "constants/field_base_tiles.h"
#include "constants/heap.h"
#include "constants/start_menu.h"
#include "generated/genders.h"
#include "generated/journal_location_events.h"
#include "generated/pokemon_data_params.h"
#include "generated/species.h"
#include "generated/text_banks.h"

#include "applications/bag/application.h"
#include "applications/mail.h"
#include "applications/party_menu/defs.h"
#include "applications/party_menu/main.h"
#include "applications/poffin_case/main.h"
#include "applications/pokedex/pokedex_main.h"
#include "applications/pokemon_summary_screen/main.h"
#include "applications/town_map/main.h"
#include "field/field_system.h"
#include "overlay005/fieldmap.h"
#include "overlay005/save_info_window.h"
#include "overlay005/sprite_resource_manager.h"

#include "appearance.h"
#include "bag.h"
#include "bag_context.h"
#include "berry_tag_data.h"
#include "bg_window.h"
#include "catching_show.h"
#include "comm_manager.h"
#include "dexmode_checker.h"
#include "easy_chat_args.h"
#include "easy_chat_sentence.h"
#include "evolution.h"
#include "field_bgm.h"
#include "field_move_tasks.h"
#include "field_overworld_state.h"
#include "field_system.h"
#include "field_task.h"
#include "font.h"
#include "game_records.h"
#include "gx_layers.h"
#include "heap.h"
#include "item.h"
#include "item_use_functions.h"
#include "journal.h"
#include "mail.h"
#include "map_header.h"
#include "map_object.h"
#include "menu.h"
#include "message.h"
#include "narc.h"
#include "party.h"
#include "player_avatar.h"
#include "player_move.h"
#include "pokedex.h"
#include "pokemon.h"
#include "poketch.h"
#include "render_window.h"
#include "ribbon_save_data.h"
#include "save_player.h"
#include "savedata.h"
#include "screen_fade.h"
#include "script_manager.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "system_flags.h"
#include "system_vars.h"
#include "text.h"
#include "trainer_case.h"
#include "trainer_info.h"
#include "union_room.h"
#include "unk_02033200.h"
#include "unk_0203D1B8.h"
#include "unk_020559DC.h"
#include "unk_0205C22C.h"
#include "unk_0206B9D8.h"
#include "vars_flags.h"

#include "res/graphics/start_menu/start_menu.naix"
#include "res/text/bank/easy_chat.h"
#include "res/text/bank/location_names.h"
#include "res/text/bank/start_menu.h"

enum StartMenuOption {
    START_MENU_OPTION_POKEDEX = 0,
    START_MENU_OPTION_POKEMON,
    START_MENU_OPTION_BAG,
    START_MENU_OPTION_TRAINER_CASE,
    START_MENU_OPTION_SAVE,
    START_MENU_OPTION_OPTIONS,
    START_MENU_OPTION_EXIT,
    START_MENU_OPTION_CHAT,
    START_MENU_OPTION_RETIRE,
};

typedef struct MenuMailData {
    u16 itemID;
    u8 partySlot;
    u8 usageType;
} MenuMailData;

typedef struct MenuEvolutionData {
    u8 slot;
    u8 class;
    u16 dummy;
    u16 targetSpecies;
    int method;
} MenuEvolutionData;

typedef struct MenuOverwriteMoveData {
    u16 usedItemID;
    u16 levelUpMoveIndex;
} MenuOverwriteMoveData;

typedef struct SaveMenu {
    u8 padding[4];
    u16 result;
    u8 padding2[2];
} SaveMenu;

StartMenu *StartMenu_New(void);
u32 StartMenu_GetNormalHiddenOptions(FieldSystem *fieldSystem);
u32 StartMenu_GetSafariHiddenOptions(FieldSystem *fieldSystem);
u32 StartMenu_GetPalParkHiddenOptions(FieldSystem *fieldSystem);
u32 StartMenu_GetBattleTowerSalonHiddenOptions(FieldSystem *fieldSystem);
u32 StartMenu_GetUnionRoomHiddenOptions(FieldSystem *fieldSystem);
u32 StartMenu_GetColosseumHiddenOptions(FieldSystem *fieldSystem);
void StartMenu_InitSprites(StartMenu *menu, u8 *options, u32 optionCount, u8 gender);
void StartMenu_FreeSprites(StartMenu *menu);
void StartMenu_AnimateSprites(StartMenu *menu);
void StartMenu_SetCursorPos(Sprite *sprite, u32 pos);
void StartMenu_SetIconAnimationAndPalette(Sprite *sprite, u16 anim, u16 palette);
void StartMenu_ChangeActiveMenuIcon(StartMenu *menu, u16 oldIndex, u16 index);
void StartMenu_TryTransitionIconAnimationToWiggle(Sprite *sprite);
BOOL StartMenu_Main(FieldTask *fieldTask);
void StartMenu_InitMenu(FieldTask *fieldTask);
BOOL StartMenu_Select(FieldTask *fieldTask);
u32 StartMenu_MakeOptionList(StartMenu *menu, u8 *listOut);
void StartMenu_Close(StartMenu *menu);
void sub_0203B2EC(StartMenu *menu, FieldSystem *fieldSystem);
void StartMenu_PrintBallCount(FieldTask *fieldTask);
void StartMenu_EraseBallCount(FieldTask *fieldTask);
void StartMenu_ApplicationStart(FieldTask *fieldTask);
void StartMenu_ApplicationRun(FieldTask *fieldTask);
BOOL StartMenu_SelectPokedex(FieldTask *fieldTask);
BOOL StartMenu_OpenPokedex(FieldTask *fieldTask);
BOOL StartMenu_ExitPokedex(FieldTask *fieldTask);
BOOL StartMenu_SelectTrainerCase(FieldTask *fieldTask);
BOOL StartMenu_TrainerCase(FieldTask *fieldTask);
BOOL StartMenu_ExitTrainerCase(FieldTask *fieldTask);
BOOL StartMenu_SelectOptions(FieldTask *fieldTask);
BOOL StartMenu_Options(FieldTask *fieldTask);
BOOL StartMenu_ExitOptions(FieldTask *fieldTask);
BOOL StartMenu_SelectChat(FieldTask *fieldTask);
BOOL StartMenu_Chat(FieldTask *fieldTask);
BOOL StartMenu_ExitChat(FieldTask *fieldTask);
BOOL StartMenu_SelectPokemon(FieldTask *fieldTask);
BOOL StartMenu_OpenPartyMenu(FieldTask *fieldTask);
BOOL StartMenu_SelectBag(FieldTask *fieldTask);
BOOL StartMenu_Bag(FieldTask *fieldTask);
BOOL StartMenu_ExitBag(FieldTask *fieldTask);
BOOL StartMenu_SelectSave(FieldTask *fieldTask);
void StartMenu_SaveWait(FieldTask *fieldTask);
void StartMenu_Save(FieldTask *fieldTask);
BOOL StartMenu_ExitSummary(FieldTask *fieldTask);
void StartMenu_ShowBerryTag(FieldTask *fieldTask, u16 berryItemID);
BOOL StartMenu_ExitBerryTag(FieldTask *fieldTask);
void StartMenu_EvolveInit(FieldTask *fieldTask);
void StartMenu_Evolve(FieldTask *fieldTask);
BOOL StartMenu_SelectRetire(FieldTask *fieldTask);
void StartMenu_ProcessGivenMail(FieldSystem *fieldSystem, StartMenu *menu, u8 mode);

typedef struct StartMenuAction {
    u32 bankEntry;
    void *callback;
} StartMenuAction;

// clang-format off
// `void *` is used for the `task` here to clean up the semantics of providing task functions for
// the table. As a bonus, it makes the exit action's special task-sentinel more visually prominent.
extern const StartMenuAction sStartMenuActions[];
// clang-format on

extern const SpriteTemplate sSpriteTemplates[];

extern const u8 sAllPockets[9];

extern const u8 gAllSummaryScreenPages[9];

extern const u8 sOnlyMovePages[3];

BOOL FieldSystem_IsInValidLocation(FieldSystem *fieldSystem);

#define HIDE_OPTION_POKEDEX      (1 << 0)
#define HIDE_OPTION_POKEMON      (1 << 1)
#define HIDE_OPTION_BAG          (1 << 2)
#define HIDE_OPTION_TRAINER_CASE (1 << 3)
#define HIDE_OPTION_SAVE         (1 << 4)
#define HIDE_OPTION_OPTIONS      (1 << 5)
#define HIDE_OPTION_EXIT         (1 << 6)
#define HIDE_OPTION_CHAT         (1 << 7)
#define HIDE_OPTION_RETIRE       (1 << 8)

void StartMenu_Open(FieldSystem *fieldSystem);

void StartMenu_OpenUnionRoom(FieldSystem *fieldSystem);

void StartMenu_OpenColosseum(FieldSystem *fieldSystem);

void StartMenu_OpenFromScript(FieldSystem *fieldSystem);

StartMenu *StartMenu_New(void);

u32 StartMenu_GetNormalHiddenOptions(FieldSystem *fieldSystem);

u32 StartMenu_GetSafariHiddenOptions(FieldSystem *fieldSystem);

u32 StartMenu_GetPalParkHiddenOptions(FieldSystem *fieldSystem);

u32 StartMenu_GetBattleTowerSalonHiddenOptions(FieldSystem *fieldSystem);

u32 StartMenu_GetUnionRoomHiddenOptions(FieldSystem *fieldSystem);

u32 StartMenu_GetColosseumHiddenOptions(FieldSystem *fieldSystem);

BOOL StartMenu_Main(FieldTask *fieldTask);

void StartMenu_InitMenu(FieldTask *fieldTask)
{
    // need to be declared here to match
    FieldSystem *fieldSystem;
    MessageLoader *loader;

    fieldSystem = FieldTask_GetFieldSystem(fieldTask);
    StartMenu *menu = FieldTask_GetEnv(fieldTask);
    u32 optionCount = StartMenu_MakeOptionList(menu, menu->options);

    Window_Add(fieldSystem->bgConfig, &menu->primaryWindow, BG_LAYER_MAIN_3, 20, 1, 11, optionCount * 3, 12, DP_START_MENU_WINDOW_BASE_TILE);
    LoadStandardWindowGraphics(fieldSystem->bgConfig, BG_LAYER_MAIN_3, BASE_TILE_STANDARD_WINDOW_FRAME, 11, STANDARD_WINDOW_FIELD, HEAP_ID_FIELD2);
    Window_DrawStandardFrame(&menu->primaryWindow, TRUE, BASE_TILE_STANDARD_WINDOW_FRAME, 11);

    loader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, DP_TEXT_BANK_START_MENU, HEAP_ID_FIELD2);

    menu->menuOptions = StringList_New(optionCount, HEAP_ID_FIELD2);
    menu->cursorPos = 0;

    for (u32 i = 0; i < optionCount; i++) {
        if (menu->options[i] == START_MENU_OPTION_TRAINER_CASE) {
            StringTemplate *template = StringTemplate_Default(HEAP_ID_FIELD2);
            String *string = String_Init(8, HEAP_ID_FIELD2);
            String *fmtString = MessageLoader_GetNewString(loader, sStartMenuActions[menu->options[i]].bankEntry);

            StringTemplate_SetPlayerName(template, 0, SaveData_GetTrainerInfo(fieldSystem->saveData));
            StringTemplate_Format(template, string, fmtString);
            StringList_AddFromString(menu->menuOptions, string, menu->options[i]);

            String_Free(fmtString);
            String_Free(string);
            StringTemplate_Free(template);
        } else {
            StringList_AddFromMessageBank(menu->menuOptions, loader, sStartMenuActions[menu->options[i]].bankEntry, menu->options[i]);
        }

        if (fieldSystem->menuCursorPos == menu->options[i]) {
            menu->cursorPos = i;
        }
    }

    fieldSystem->menuCursorPos = menu->options[menu->cursorPos];
    MessageLoader_Free(loader);

    MenuTemplate template;
    template.choices = menu->menuOptions;
    template.window = &menu->primaryWindow;
    template.fontID = FONT_MESSAGE;
    template.xSize = 1;
    template.ySize = optionCount;
    template.lineSpacing = 8;
    template.suppressCursor = TRUE;

    if (optionCount >= 4) {
        template.loopAround = TRUE;
    } else {
        template.loopAround = FALSE;
    }

    menu->menu = Menu_New(&template, 28, 4, menu->cursorPos, HEAP_ID_FIELD2, PAD_BUTTON_B | PAD_BUTTON_X);

    Window_ScheduleCopyToVRAM(&menu->primaryWindow);
    StartMenu_InitSprites(menu, menu->options, optionCount, TrainerInfo_Gender(SaveData_GetTrainerInfo(fieldSystem->saveData)));
}

#define ADD_OPTION_IF_NOT_HIDDEN(__menuOption, __hideFlag) \
    do {                                                   \
        if (!(menu->hideOptionFlags & __hideFlag)) {       \
            listOut[optionCount] = __menuOption;           \
            optionCount++;                                 \
        }                                                  \
    } while (0)

u32 StartMenu_MakeOptionList(StartMenu *menu, u8 *listOut);

void StartMenu_Close(StartMenu *menu);

void StartMenu_PrintBallCount(FieldTask *fieldTask);

void StartMenu_EraseBallCount(FieldTask *fieldTask);

BOOL StartMenu_Select(FieldTask *fieldTask);

void sub_0203B2EC(StartMenu *menu, FieldSystem *fieldSystem);

void StartMenu_InitSprites(StartMenu *menu, u8 *options, u32 optionCount, u8 gender);

void StartMenu_FreeSprites(StartMenu *menu);

void StartMenu_AnimateSprites(StartMenu *menu);

void StartMenu_SetCursorPos(Sprite *sprite, u32 pos);

void StartMenu_SetIconAnimationAndPalette(Sprite *sprite, u16 anim, u16 palette);

void StartMenu_ChangeActiveMenuIcon(StartMenu *menu, u16 oldIndex, u16 index);

void StartMenu_TryTransitionIconAnimationToWiggle(Sprite *sprite);

void StartMenu_ApplicationStart(FieldTask *fieldTask);

void StartMenu_ApplicationRun(FieldTask *fieldTask);

void StartMenu_SetCallback(StartMenu *menu, void *callback);

BOOL StartMenu_SelectPokedex(FieldTask *fieldTask);

BOOL StartMenu_OpenPokedex(FieldTask *fieldTask);

BOOL StartMenu_ExitPokedex(FieldTask *fieldTask);

BOOL StartMenu_SelectPokemon(FieldTask *fieldTask);

BOOL StartMenu_OpenPartyMenu(FieldTask *fieldTask);

BOOL StartMenu_ExitPartyMenu(FieldTask *fieldTask);

BOOL StartMenu_SelectBag(FieldTask *fieldTask);

BOOL StartMenu_Bag(FieldTask *fieldTask);

BOOL StartMenu_ExitBag(FieldTask *fieldTask);

BOOL StartMenu_SelectTrainerCase(FieldTask *fieldTask);

BOOL StartMenu_TrainerCase(FieldTask *fieldTask);

BOOL StartMenu_ExitTrainerCase(FieldTask *fieldTask);

BOOL StartMenu_SelectSave(FieldTask *fieldTask);

void StartMenu_Save(FieldTask *fieldTask);

void StartMenu_SaveWait(FieldTask *fieldTask);

BOOL StartMenu_SelectOptions(FieldTask *fieldTask);

BOOL StartMenu_Options(FieldTask *fieldTask);

BOOL StartMenu_ExitOptions(FieldTask *fieldTask);

BOOL StartMenu_SelectChat(FieldTask *fieldTask);

BOOL StartMenu_Chat(FieldTask *fieldTask);

BOOL StartMenu_ExitChat(FieldTask *fieldTask);

BOOL StartMenu_SelectRetire(FieldTask *fieldTask);

BOOL StartMenu_ExitSummary(FieldTask *fieldTask);

void StartMenu_ShowBerryTag(FieldTask *fieldTask, u16 berryItemID);

BOOL StartMenu_ExitBerryTag(FieldTask *fieldTask);

BOOL StartMenu_ExitTownMap(FieldTask *fieldTask);

BOOL StartMenu_FlyDestinationSelected(FieldTask *fieldTask);

BOOL StartMenu_ExitJournal(FieldTask *fieldTask);

void *StartMenu_BuildMailData(u16 itemID, u8 usageType, u8 partySlot);

BOOL StartMenu_ExitMail(FieldTask *fieldTask);

void StartMenu_ProcessGivenMail(FieldSystem *fieldSystem, StartMenu *menu, u8 mode);

BOOL StartMenu_ExitPoffinCase(FieldTask *fieldTask);

BOOL StartMenu_ExitPalPad(FieldTask *fieldTask);

BOOL StartMenu_ExitVsRecorder(FieldTask *fieldTask);

void StartMenu_EvolveInit(FieldTask *fieldTask);

void StartMenu_Evolve(FieldTask *fieldTask);
