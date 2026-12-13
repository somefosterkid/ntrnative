#include "pch/global_pch.h"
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

BOOL StartMenu_ExitPartyMenu(FieldTask *fieldTask)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(fieldTask);
    StartMenu *menu = FieldTask_GetEnv(fieldTask);
    PartyMenu *partyMenu = (PartyMenu *)Heap_Alloc(HEAP_ID_FIELD2, sizeof(PartyMenu));

    memcpy(partyMenu, menu->taskData, sizeof(PartyMenu));
    Heap_Free(menu->taskData);

    PokemonSummary *summary;
    MenuEvolutionData *evoData;
    switch (partyMenu->menuSelectionResult) {
    case PARTY_MENU_EXIT_CODE_SUMMARY:
        summary = Heap_Alloc(HEAP_ID_FIELD2, sizeof(PokemonSummary));

        summary->monData = SaveData_GetParty(fieldSystem->saveData);
        summary->options = SaveData_GetOptions(fieldSystem->saveData);
        summary->dataType = SUMMARY_DATA_PARTY_MON;
        summary->monIndex = partyMenu->selectedMonSlot;
        summary->monMax = Party_GetCurrentCount(summary->monData);
        summary->move = 0;
        summary->mode = SUMMARY_MODE_NORMAL;
        summary->specialRibbons = SaveData_GetRibbons(fieldSystem->saveData);
        summary->dexMode = SaveData_GetDexMode(fieldSystem->saveData);
        summary->showContest = PokemonSummaryScreen_ShowContestData(fieldSystem->saveData);
        summary->chatotCry = NULL;

        PokemonSummaryScreen_FlagVisiblePages(summary, gAllSummaryScreenPages);
        PokemonSummaryScreen_SetPlayerProfile(summary, SaveData_GetTrainerInfo(fieldSystem->saveData));
        FieldSystem_OpenSummaryScreen(fieldSystem, summary);

        menu->taskData = summary;
        StartMenu_SetCallback(menu, StartMenu_ExitSummary);
        break;
    case PARTY_MENU_EXIT_CODE_OVERWRITE_MOVE_TM_HM:
        summary = Heap_Alloc(HEAP_ID_FIELD2, sizeof(PokemonSummary));

        summary->monData = SaveData_GetParty(fieldSystem->saveData);
        summary->options = SaveData_GetOptions(fieldSystem->saveData);
        summary->dataType = SUMMARY_DATA_PARTY_MON;
        summary->monIndex = partyMenu->selectedMonSlot;
        summary->monMax = 1;
        summary->move = partyMenu->learnedMove;
        summary->mode = SUMMARY_MODE_SELECT_MOVE;
        summary->dexMode = SaveData_GetDexMode(fieldSystem->saveData);
        summary->showContest = PokemonSummaryScreen_ShowContestData(fieldSystem->saveData);
        summary->chatotCry = NULL;

        PokemonSummaryScreen_FlagVisiblePages(summary, sOnlyMovePages);
        PokemonSummaryScreen_SetPlayerProfile(summary, SaveData_GetTrainerInfo(fieldSystem->saveData));
        FieldSystem_OpenSummaryScreen(fieldSystem, summary);

        MenuOverwriteMoveData *tmhmOverwriteData = Heap_Alloc(HEAP_ID_FIELD2, sizeof(MenuOverwriteMoveData));

        tmhmOverwriteData->usedItemID = partyMenu->usedItemID;
        tmhmOverwriteData->levelUpMoveIndex = 0;
        menu->additionalTaskContext = tmhmOverwriteData;

        menu->taskData = summary;
        StartMenu_SetCallback(menu, StartMenu_ExitSummary);
        break;
    case PARTY_MENU_EXIT_CODE_OVERWRITE_MOVE_LEVEL_UP:
        summary = Heap_Alloc(HEAP_ID_FIELD2, sizeof(PokemonSummary));

        summary->monData = SaveData_GetParty(fieldSystem->saveData);
        summary->options = SaveData_GetOptions(fieldSystem->saveData);
        summary->dataType = SUMMARY_DATA_PARTY_MON;
        summary->monIndex = partyMenu->selectedMonSlot;
        summary->monMax = 1;
        summary->move = partyMenu->learnedMove;
        summary->mode = SUMMARY_MODE_SELECT_MOVE;
        summary->dexMode = SaveData_GetDexMode(fieldSystem->saveData);
        summary->showContest = PokemonSummaryScreen_ShowContestData(fieldSystem->saveData);
        summary->chatotCry = NULL;

        PokemonSummaryScreen_FlagVisiblePages(summary, sOnlyMovePages);
        PokemonSummaryScreen_SetPlayerProfile(summary, SaveData_GetTrainerInfo(fieldSystem->saveData));
        FieldSystem_OpenSummaryScreen(fieldSystem, summary);

        MenuOverwriteMoveData *levelUpOverwriteData = Heap_Alloc(HEAP_ID_FIELD2, sizeof(MenuOverwriteMoveData));

        levelUpOverwriteData->usedItemID = ITEM_NONE;
        levelUpOverwriteData->levelUpMoveIndex = (u16)partyMenu->levelUpMoveIndex;
        menu->additionalTaskContext = levelUpOverwriteData;

        menu->taskData = summary;
        StartMenu_SetCallback(menu, StartMenu_ExitSummary);
        break;
    case PARTY_MENU_EXIT_CODE_WRITE_MAIL:
        menu->taskData = FieldSystem_LaunchMailApp_Write(fieldSystem, MAIL_CONTEXT_WRITE, partyMenu->selectedMonSlot, Item_GetMailType(partyMenu->usedItemID), HEAP_ID_FIELD2);

        if (partyMenu->mode == PARTY_MENU_MODE_GIVE_ITEM_DONE) {
            menu->additionalTaskContext = StartMenu_BuildMailData(partyMenu->usedItemID, MAIL_GIVE_FROM_PARTY_MENU, partyMenu->selectedMonSlot);
        } else {
            menu->additionalTaskContext = StartMenu_BuildMailData(partyMenu->usedItemID, MAIL_GIVE_FROM_BAG, partyMenu->selectedMonSlot);
        }

        StartMenu_SetCallback(menu, StartMenu_ExitMail);
        break;
    case PARTY_MENU_EXIT_CODE_READ_MAIL:
        Pokemon *mon = Party_GetPokemonBySlotIndex(SaveData_GetParty(fieldSystem->saveData), partyMenu->selectedMonSlot);

        menu->taskData = FieldSystem_LaunchMailApp_ReadHeld(fieldSystem, mon, HEAP_ID_FIELD2);
        menu->additionalTaskContext = StartMenu_BuildMailData(partyMenu->usedItemID, MAIL_READ_FROM_PARTY_MENU, partyMenu->selectedMonSlot);

        StartMenu_SetCallback(menu, StartMenu_ExitMail);
        break;
    case PARTY_MENU_EXIT_CODE_GIVE_ITEM:
        u32 *slot = (u32 *)Heap_Alloc(HEAP_ID_FIELD2, sizeof(u32));
        *slot = partyMenu->selectedMonSlot;
        menu->additionalTaskContext = (void *)slot;

        Bag *bag = SaveData_GetBag(fieldSystem->saveData);
        TrainerInfo *unused = SaveData_GetTrainerInfo(fieldSystem->saveData);

        menu->taskData = BagContext_CreateWithPockets(bag, sAllPockets, HEAP_ID_FIELD2);

        BagContext_Init(menu->taskData, fieldSystem->saveData, BAG_MODE_GIVE_TO_MON, fieldSystem->bagCursor);

        sub_0203D1E4(fieldSystem, menu->taskData);
        StartMenu_SetCallback(menu, StartMenu_ExitBag);
        break;
    case PARTY_MENU_EXIT_CODE_EVOLVE_BY_ITEM:
        evoData = Heap_Alloc(HEAP_ID_FIELD2, sizeof(MenuEvolutionData));

        evoData->dummy = partyMenu->usedItemID;
        evoData->class = EVO_CLASS_BY_ITEM;
        evoData->slot = partyMenu->selectedMonSlot;
        evoData->targetSpecies = partyMenu->evoTargetSpecies;
        evoData->method = partyMenu->evoType;

        menu->taskData = evoData;
        menu->state = PLAT_START_MENU_STATE_EVOLVE_INIT;
        break;
    case PARTY_MENU_EXIT_CODE_EVOLVE_BY_LEVEL:
        evoData = Heap_Alloc(HEAP_ID_FIELD2, sizeof(MenuEvolutionData));

        evoData->dummy = MapHeader_GetMapEvolutionMethod(fieldSystem->location->mapHeaderID);
        evoData->class = EVO_CLASS_BY_LEVEL;
        evoData->slot = partyMenu->selectedMonSlot;
        evoData->targetSpecies = partyMenu->evoTargetSpecies;
        evoData->method = partyMenu->evoType;
        menu->taskData = evoData;
        menu->state = PLAT_START_MENU_STATE_EVOLVE_INIT;
        break;

    case PARTY_MENU_EXIT_CODE_CUT:
    case PARTY_MENU_EXIT_CODE_FLY:
    case PARTY_MENU_EXIT_CODE_SURF:
    case PARTY_MENU_EXIT_CODE_STRENGTH:
    case PARTY_MENU_EXIT_CODE_DEFOG:
    case PARTY_MENU_EXIT_CODE_ROCK_SMASH:
    case PARTY_MENU_EXIT_CODE_WATERFALL:
    case PARTY_MENU_EXIT_CODE_ROCK_CLIMB:
    case PARTY_MENU_EXIT_CODE_FLASH:
    case PARTY_MENU_EXIT_CODE_TELEPORT:
    case PARTY_MENU_EXIT_CODE_DIG:
    case PARTY_MENU_EXIT_CODE_SWEET_SCENT:
    case PARTY_MENU_EXIT_CODE_CHATTER:
        FieldMovePokemon fieldMoveMon;

        fieldMoveMon.fieldMove = partyMenu->menuSelectionResult - PARTY_MENU_EXIT_CODE_CUT;
        fieldMoveMon.fieldMonId = partyMenu->selectedMonSlot;
        fieldMoveMon.fieldTask = fieldTask;

        FieldMoveTask task = (FieldMoveTask)FieldMove_GetTaskOrError(FIELD_MOVE_TASK, fieldMoveMon.fieldMove);
        task(&fieldMoveMon, &menu->fieldMoveContext);
        break;
    case PARTY_MENU_EXIT_CODE_RETURN_TO_BAG:
        menu->taskData = FieldSystem_OpenBag(fieldSystem, &menu->itemUseCtx);
        StartMenu_SetCallback(menu, StartMenu_ExitBag);
        break;
    default:
        if (partyMenu->mode == PARTY_MENU_MODE_USE_ITEM || partyMenu->mode == PARTY_MENU_MODE_TEACH_MOVE || partyMenu->mode == PARTY_MENU_MODE_TEACH_MOVE_DONE || partyMenu->mode == PARTY_MENU_MODE_USE_EVO_ITEM || partyMenu->mode == PARTY_MENU_MODE_LEVEL_MOVE_DONE) {
            menu->taskData = FieldSystem_OpenBag(fieldSystem, &menu->itemUseCtx);

            if (partyMenu->selectedMonSlot >= MAX_PARTY_SIZE) {
                BagContext_SetSelectedMonSlot(menu->taskData, 0);
            } else {
                BagContext_SetSelectedMonSlot(menu->taskData, partyMenu->selectedMonSlot);
            }

            StartMenu_SetCallback(menu, StartMenu_ExitBag);
        } else if (partyMenu->mode == PARTY_MENU_MODE_GIVE_ITEM) {
            menu->taskData = FieldSystem_OpenBag(fieldSystem, &menu->itemUseCtx);
            StartMenu_SetCallback(menu, StartMenu_ExitBag);
        } else {
            FieldSystem_StartFieldMap(fieldSystem);
            menu->state = PLAT_START_MENU_STATE_REINIT;
        }
    }

    Heap_Free(partyMenu);

    return FALSE;
}
