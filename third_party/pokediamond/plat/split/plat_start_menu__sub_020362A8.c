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

static StartMenu *StartMenu_New(void);
static u32 StartMenu_GetNormalHiddenOptions(FieldSystem *fieldSystem);
static u32 StartMenu_GetSafariHiddenOptions(FieldSystem *fieldSystem);
static u32 StartMenu_GetPalParkHiddenOptions(FieldSystem *fieldSystem);
static u32 StartMenu_GetBattleTowerSalonHiddenOptions(FieldSystem *fieldSystem);
static u32 StartMenu_GetUnionRoomHiddenOptions(FieldSystem *fieldSystem);
static u32 StartMenu_GetColosseumHiddenOptions(FieldSystem *fieldSystem);
static void StartMenu_InitSprites(StartMenu *menu, u8 *options, u32 optionCount, u8 gender);
static void StartMenu_FreeSprites(StartMenu *menu);
static void StartMenu_AnimateSprites(StartMenu *menu);
static void StartMenu_SetCursorPos(Sprite *sprite, u32 pos);
static void StartMenu_SetIconAnimationAndPalette(Sprite *sprite, u16 anim, u16 palette);
static void StartMenu_ChangeActiveMenuIcon(StartMenu *menu, u16 oldIndex, u16 index);
static void StartMenu_TryTransitionIconAnimationToWiggle(Sprite *sprite);
static BOOL StartMenu_Main(FieldTask *fieldTask);
static void StartMenu_InitMenu(FieldTask *fieldTask);
static BOOL StartMenu_Select(FieldTask *fieldTask);
static u32 StartMenu_MakeOptionList(StartMenu *menu, u8 *listOut);
static void StartMenu_Close(StartMenu *menu);
static void sub_0203B2EC(StartMenu *menu, FieldSystem *fieldSystem);
static void StartMenu_PrintBallCount(FieldTask *fieldTask);
static void StartMenu_EraseBallCount(FieldTask *fieldTask);
static void StartMenu_ApplicationStart(FieldTask *fieldTask);
static void StartMenu_ApplicationRun(FieldTask *fieldTask);
static BOOL StartMenu_SelectPokedex(FieldTask *fieldTask);
static BOOL StartMenu_OpenPokedex(FieldTask *fieldTask);
static BOOL StartMenu_ExitPokedex(FieldTask *fieldTask);
static BOOL StartMenu_SelectTrainerCase(FieldTask *fieldTask);
static BOOL StartMenu_TrainerCase(FieldTask *fieldTask);
static BOOL StartMenu_ExitTrainerCase(FieldTask *fieldTask);
static BOOL StartMenu_SelectOptions(FieldTask *fieldTask);
static BOOL StartMenu_Options(FieldTask *fieldTask);
static BOOL StartMenu_ExitOptions(FieldTask *fieldTask);
static BOOL StartMenu_SelectChat(FieldTask *fieldTask);
static BOOL StartMenu_Chat(FieldTask *fieldTask);
static BOOL StartMenu_ExitChat(FieldTask *fieldTask);
static BOOL StartMenu_SelectPokemon(FieldTask *fieldTask);
static BOOL StartMenu_OpenPartyMenu(FieldTask *fieldTask);
static BOOL StartMenu_SelectBag(FieldTask *fieldTask);
BOOL StartMenu_Bag(FieldTask *fieldTask);
BOOL StartMenu_ExitBag(FieldTask *fieldTask);
static BOOL StartMenu_SelectSave(FieldTask *fieldTask);
static void StartMenu_SaveWait(FieldTask *fieldTask);
static void StartMenu_Save(FieldTask *fieldTask);
static BOOL StartMenu_ExitSummary(FieldTask *fieldTask);
void StartMenu_ShowBerryTag(FieldTask *fieldTask, u16 berryItemID);
static BOOL StartMenu_ExitBerryTag(FieldTask *fieldTask);
static void StartMenu_EvolveInit(FieldTask *fieldTask);
static void StartMenu_Evolve(FieldTask *fieldTask);
static BOOL StartMenu_SelectRetire(FieldTask *fieldTask);
static void StartMenu_ProcessGivenMail(FieldSystem *fieldSystem, StartMenu *menu, u8 mode);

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

void StartMenu_InitMenu(FieldTask *fieldTask);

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

BOOL StartMenu_Bag(FieldTask *fieldTask)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(fieldTask);
    StartMenu *menu = FieldTask_GetEnv(fieldTask);

    menu->taskData = FieldSystem_OpenBag(fieldSystem, &menu->itemUseCtx);
    BagContext_SetSelectedMonSlot(menu->taskData, 0);
    menu->callback = StartMenu_ExitBag;


    return FALSE;
}

BOOL StartMenu_ExitBag(FieldTask *fieldTask)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(fieldTask);
    StartMenu *menu = FieldTask_GetEnv(fieldTask);
    BagContext *bagCtx = BagContext_New(HEAP_ID_FIELD2);

    memcpy(bagCtx, menu->taskData, BagContext_GetSize());
    Heap_Free(menu->taskData);

    switch (BagContext_GetExitCode(bagCtx)) {
    case BAG_EXIT_CODE_USE_ITEM:
        ItemMenuUseContext usageContext;

        usageContext.item = BagContext_GetItem(bagCtx);
        usageContext.selectedMonSlot = BagContext_GetSelectedMonSlot(bagCtx);
        usageContext.fieldTask = fieldTask;
        s32 itemFuncIndex = Item_LoadParam(usageContext.item, ITEM_PARAM_FIELD_USE_FUNC, HEAP_ID_FIELD2);
        ItemMenuUseFunc useItem = (ItemMenuUseFunc)ItemUseFunction_Get(ITEM_FUNC_USE_FROM_MENU, itemFuncIndex);
        useItem(&usageContext, &menu->itemUseCtx);
        break;
    case BAG_EXIT_CODE_CHECK_BERRY_TAG:
        StartMenu_ShowBerryTag(fieldTask, BagContext_GetItem(bagCtx));
        break;
    case BAG_EXIT_CODE_GIVE_ITEM:
        PartyMenu *partyMenu = Heap_Alloc(HEAP_ID_FIELD2, sizeof(PartyMenu));
        memset(partyMenu, 0, sizeof(PartyMenu));

        partyMenu->party = SaveData_GetParty(fieldSystem->saveData);
        partyMenu->bag = SaveData_GetBag(fieldSystem->saveData);
        partyMenu->mailbox = SaveData_GetMailbox(fieldSystem->saveData);
        partyMenu->options = SaveData_GetOptions(fieldSystem->saveData);
        partyMenu->fieldMoveContext = &menu->fieldMoveContext;
        partyMenu->type = PARTY_MENU_TYPE_BASIC;
        partyMenu->mode = PARTY_MENU_MODE_GIVE_ITEM;
        partyMenu->usedItemID = BagContext_GetItem(bagCtx);

        FieldSystem_StartChildProcess(fieldSystem, &gPokemonPartyAppTemplate, partyMenu);
        menu->taskData = partyMenu;
        StartMenu_SetCallback(menu, StartMenu_ExitPartyMenu);
        break;
    case BAG_EXIT_CODE_GIVE_FROM_MON_MENU:
        Party *party = SaveData_GetParty(fieldSystem->saveData);
        u32 slot = *(u32 *)menu->additionalTaskContext;
        u16 item = BagContext_GetItem(bagCtx);
        Pokemon *mon = Party_GetPokemonBySlotIndex(party, slot);

        Heap_Free(menu->additionalTaskContext);

        if (Item_IsMail(item) == TRUE && Pokemon_GetValue(mon, MON_DATA_HELD_ITEM, NULL) == ITEM_NONE) {
            menu->taskData = FieldSystem_LaunchMailApp_Write(fieldSystem, MAIL_CONTEXT_WRITE, slot, Item_GetMailType(item), HEAP_ID_FIELD2);
            menu->additionalTaskContext = StartMenu_BuildMailData(item, MAIL_GIVE_FROM_PARTY_MENU, slot);
            StartMenu_SetCallback(menu, StartMenu_ExitMail);
        } else {
            PartyMenu *partyMenu = Heap_Alloc(HEAP_ID_FIELD2, sizeof(PartyMenu));
            memset(partyMenu, 0, sizeof(PartyMenu));

            partyMenu->party = party;
            partyMenu->bag = SaveData_GetBag(fieldSystem->saveData);
            partyMenu->mailbox = SaveData_GetMailbox(fieldSystem->saveData);
            partyMenu->options = SaveData_GetOptions(fieldSystem->saveData);
            partyMenu->fieldMoveContext = &menu->fieldMoveContext;
            partyMenu->type = PARTY_MENU_TYPE_BASIC;
            partyMenu->usedItemID = BagContext_GetItem(bagCtx);
            partyMenu->selectedMonSlot = slot;
            partyMenu->fieldSystem = fieldSystem;

            if (partyMenu->usedItemID == ITEM_NONE) {
                partyMenu->mode = PARTY_MENU_MODE_FIELD;
            } else {
                partyMenu->mode = PARTY_MENU_MODE_GIVE_ITEM_DONE;
            }

            FieldSystem_StartChildProcess(fieldSystem, &gPokemonPartyAppTemplate, partyMenu);
            menu->taskData = partyMenu;
            StartMenu_SetCallback(menu, StartMenu_ExitPartyMenu);
        }
        break;
    case BAG_EXIT_CODE_DONE:
    default:
        FieldSystem_StartFieldMap(fieldSystem);
        menu->state = START_MENU_STATE_REINIT;
    }

    Heap_Free(bagCtx);

    return FALSE;
}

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
