#include "unk_0203D1B8.h"

#include <nitro.h>
#include <string.h>

#include "constants/heap.h"
#include "generated/game_records.h"
#include "generated/pokemon_contest_ranks.h"
#include "generated/pokemon_contest_types.h"
#include "generated/trainer_score_events.h"

#include "struct_defs/choose_starter_data.h"
#include "struct_defs/clear_game_player_info.h"
#include "struct_defs/dress_up_photo.h"
#include "struct_defs/frontier_records_app_args.h"
#include "struct_defs/gts_player_data.h"
#include "struct_defs/hall_of_fame_display_data.h"
#include "struct_defs/image_clips.h"
#include "struct_defs/struct_0203DA00.h"
#include "struct_defs/struct_0203DDFC.h"
#include "struct_defs/struct_0203DE34.h"
#include "struct_defs/struct_0203E348.h"
#include "struct_defs/struct_0203E6C0.h"
#include "struct_defs/struct_0206BC70.h"

#include "applications/bag/application.h"
#include "applications/berry_tag.h"
#include "applications/diploma.h"
#include "applications/easy_chat/main.h"
#include "applications/frontier/records/main.h"
#include "applications/frontier/tower_records.h"
#include "applications/journal_display/journal_controller.h"
#include "applications/mail.h"
#include "applications/move_reminder.h"
#include "applications/naming_screen.h"
#include "applications/options_menu.h"
#include "applications/party_menu/defs.h"
#include "applications/party_menu/main.h"
#include "applications/pc_boxes/application_manager.h"
#include "applications/pc_boxes/defs.h"
#include "applications/pc_hall_of_fame/manager.h"
#include "applications/poffin_case/main.h"
#include "applications/pokedex/pokedex_main.h"
#include "applications/pokemon_summary_screen/main.h"
#include "applications/scratch_off_cards/main.h"
#include "applications/signature.h"
#include "applications/town_map/main.h"
#include "applications/trade_room/application.h"
#include "applications/trade_room/defs.h"
#include "applications/trainer_case/main.h"
#include "applications/wifi_earth.h"
#include "battle/battle_main.h"
#include "choose_starter/choose_starter_app.h"
#include "cutscenes/boat_cutscene.h"
#include "cutscenes/end_credits/main.h"
#include "cutscenes/hall_of_fame.h"
#include "cutscenes/trade_sequence/main.h"
#include "dw_warp/dw_warp.h"
#include "field/field_system.h"
#include "gts_application/application.h"
#include "library_tv/library_tv.h"
#include "overlay005/daycare.h"
#include "overlay006/struct_npc_trade_animation_template.h"
#include "overlay007/accessory_shop.h"
#include "overlay022/ov22_02255D44.h"
#include "overlay022/ov22_0225B660.h"
#include "overlay058/ov58_021D0D80.h"
#include "overlay059/ov59_021D0D80.h"
#include "overlay064/ov64_0222DCE0.h"
#include "overlay101/ov101_021D0D80.h"
#include "savedata/save_table.h"
#include "wifi_battle_tower/application.h"

#include "bag.h"
#include "bag_context.h"
#include "battle_tower_save.h"
#include "coins.h"
#include "comm_manager.h"
#include "dexmode_checker.h"
#include "easy_chat_args.h"
#include "egg_hatch.h"
#include "evolution.h"
#include "field_battle_data_transfer.h"
#include "field_bgm.h"
#include "field_move_tasks.h"
#include "field_overworld_state.h"
#include "field_system.h"
#include "field_task.h"
#include "field_transition.h"
#include "game_options.h"
#include "game_records.h"
#include "global_trade.h"
#include "hall_of_fame_entries.h"
#include "heap.h"
#include "item_use_functions.h"
#include "mail.h"
#include "math_util.h"
#include "move_reminder_data.h"
#include "overlay_manager.h"
#include "overworld_map_history.h"
#include "party.h"
#include "player_avatar.h"
#include "pokedex.h"
#include "pokemon.h"
#include "poketch.h"
#include "record_mixed_rng.h"
#include "ribbon_save_data.h"
#include "rtc.h"
#include "save_player.h"
#include "savedata.h"
#include "savedata_misc.h"
#include "start_menu.h"
#include "string_gf.h"
#include "system_data.h"
#include "system_flags.h"
#include "system_vars.h"
#include "trainer_case.h"
#include "trainer_case_save_data.h"
#include "trainer_info.h"
#include "tv_segment.h"
#include "union_room.h"
#include "unk_02017498.h"
#include "unk_020298BC.h"
#include "unk_02038FFC.h"
#include "unk_020559DC.h"
#include "vars_flags.h"
#include "wifi_history_save_data.h"

#include "constdata/const_020EA328.h"
#include "constdata/const_020EA358.h"
#include "constdata/const_020F2FCC.h"
#include "constdata/const_020F410C.h"
#include "constdata/const_020F6890.h"
#include "res/text/bank/easy_chat.h"

FS_EXTERN_OVERLAY(battle);
FS_EXTERN_OVERLAY(pc_boxes);
FS_EXTERN_OVERLAY(easy_chat);
FS_EXTERN_OVERLAY(pokedex);
FS_EXTERN_OVERLAY(overlay22);
FS_EXTERN_OVERLAY(overlay58);
FS_EXTERN_OVERLAY(overlay59);
FS_EXTERN_OVERLAY(overlay61);
FS_EXTERN_OVERLAY(overlay64);
FS_EXTERN_OVERLAY(trainer_case);
FS_EXTERN_OVERLAY(signature);
FS_EXTERN_OVERLAY(options_menu);
FS_EXTERN_OVERLAY(choose_starter);
FS_EXTERN_OVERLAY(town_map);
FS_EXTERN_OVERLAY(journal_display);
FS_EXTERN_OVERLAY(bag);
FS_EXTERN_OVERLAY(berry_tag);
FS_EXTERN_OVERLAY(hall_of_fame);
FS_EXTERN_OVERLAY(pc_hall_of_fame);
FS_EXTERN_OVERLAY(trade_room);
FS_EXTERN_OVERLAY(battle_tower_records_app);
FS_EXTERN_OVERLAY(wifi_earth);
FS_EXTERN_OVERLAY(cutscenes);
FS_EXTERN_OVERLAY(gts_application);
FS_EXTERN_OVERLAY(trade_sequence);
FS_EXTERN_OVERLAY(wifi_battle_tower);
FS_EXTERN_OVERLAY(end_credits);
FS_EXTERN_OVERLAY(overlay101);
FS_EXTERN_OVERLAY(frontier_records_app);
FS_EXTERN_OVERLAY(scratch_off_cards);
FS_EXTERN_OVERLAY(dw_warp);

#include <nitro/code16.h>

typedef struct {
    enum HeapID heapID;
    PartyMenu *partyMenu;
    PokemonSummary *monSummary;
} UnkStruct_0203D444;

typedef struct {
    u16 *unk_00;
    u16 *unk_04;
    u16 *unk_08;
    EasyChatArgs *unk_0C;
} UnkStruct_0203D764;

typedef struct {
    u32 unk_00;
    u16 *unk_04;
    BOOL unk_08;
    UnkStruct_0203DA00 *unk_0C;
} UnkStruct_0203DA64;

typedef struct {
    int unk_00;
    TradeRoomArgs trArgs;
    TradeAnimationTemplate unk_48;
    EvolutionData *unk_60;
    int unused;
} UnkStruct_0203DBF0;

typedef struct {
    int unk_00;
    int unk_04;
    u16 *unk_08;
    NamingScreenArgs *unk_0C;
    String *unk_10;
} UnkStruct_0203DE98;

typedef struct {
    int unk_00;
    s64 startTime;
    UnkStruct_0203E348 unk_0C;
} UnkStruct_0203E35C;

void sub_0203DF68(FieldTask *taskMan);
u8 sub_0203E484(SaveData *saveData, u8 slotMachineID);

BOOL ApplicationInit_Battle(ApplicationManager *appMan, int *state);

BOOL ApplicationMain_Battle(ApplicationManager *appMan, int *state);

BOOL ApplicationExit_Battle(ApplicationManager *appMan, int *state);

extern const ApplicationManagerTemplate gBattleApplicationTemplate;

void FieldSystem_StartBattleProcess(FieldSystem *fieldSystem, FieldBattleDTO *dto);

extern const u8 Unk_020EA164[9];

void sub_0203D1E4(FieldSystem *fieldSystem, BagContext *param1);

BagContext *FieldSystem_OpenBag(FieldSystem *fieldSystem, ItemUseContext *itemUseCtx);

void *FieldSystem_CreateBagContext(FieldSystem *fieldSystem, int pocketType);

u16 BagContext_GetSelectedItem(void *bagContext)
{
    u16 selectedItem = BagContext_GetItem(bagContext);

    if (selectedItem != 0 && BagContext_GetExitCode(bagContext) == 5) {
        GF_ASSERT(FALSE);
    }

    return selectedItem;
}

void sub_0203D2E4(FieldSystem *fieldSystem, void *appArgs)
{
    FS_EXTERN_OVERLAY(berry_tag);

    const ApplicationManagerTemplate appTemplate = {
        BerryTag_Init,
        BerryTag_Main,
        BerryTag_Exit,
        FS_OVERLAY_ID(berry_tag)
    };

    FieldSystem_StartChildProcess(fieldSystem, &appTemplate, appArgs);
}

void sub_0203D30C(FieldSystem *fieldSystem, void *appArgs)
{
    FS_EXTERN_OVERLAY(journal_display);

    const ApplicationManagerTemplate appTemplate = {
        JournalController_Init,
        JournalController_Main,
        JournalController_Exit,
        FS_OVERLAY_ID(journal_display)
    };

    FieldSystem_StartChildProcess(fieldSystem, &appTemplate, fieldSystem->saveData);
}

void FieldSystem_OpenSummaryScreen(FieldSystem *fieldSystem, void *appArgs)
{
    FieldSystem_StartChildProcess(fieldSystem, &gPokemonSummaryScreenApp, appArgs);
}

PartyMenu *PartyMenu_New(enum HeapID heapID, FieldSystem *fieldSystem, int type, int mode)
{
    PartyMenu *partyMenu = Heap_Alloc(heapID, sizeof(PartyMenu));

    MI_CpuClearFast(partyMenu, sizeof(PartyMenu));

    partyMenu->party = SaveData_GetParty(fieldSystem->saveData);
    partyMenu->bag = SaveData_GetBag(fieldSystem->saveData);
    partyMenu->mailbox = SaveData_GetMailbox(fieldSystem->saveData);
    partyMenu->options = SaveData_GetOptions(fieldSystem->saveData);
    partyMenu->type = type;
    partyMenu->mode = mode;
    partyMenu->fieldSystem = fieldSystem;

    return partyMenu;
}

PartyMenu *FieldSystem_OpenPartyMenu(FieldSystem *fieldSystem, FieldMoveContext *fieldMoveCtx, u8 selectedMonSlot)
{
    PartyMenu *partyMenu = PartyMenu_New(HEAP_ID_FIELD2, fieldSystem, PARTY_MENU_TYPE_BASIC, PARTY_MENU_MODE_FIELD);
    partyMenu->fieldMoveContext = fieldMoveCtx;
    partyMenu->selectedMonSlot = selectedMonSlot;

    FieldSystem_StartChildProcess(fieldSystem, &gPokemonPartyAppTemplate, partyMenu);
    return partyMenu;
}

PartyMenu *FieldSystem_OpenPartyMenu_SelectPokemon(int unused, FieldSystem *fieldSystem)
{
    PartyMenu *partyMenu = PartyMenu_New(HEAP_ID_FIELD2, fieldSystem, PARTY_MENU_TYPE_BASIC, PARTY_MENU_MODE_SELECT_NO_PROMPT);

    FieldSystem_StartChildProcess(fieldSystem, &gPokemonPartyAppTemplate, partyMenu);
    return partyMenu;
}

PartyMenu *FieldSystem_OpenPartyMenu_SelectForTrade(int unused, FieldSystem *fieldSystem)
{
    PartyMenu *partyMenu = PartyMenu_New(HEAP_ID_FIELD2, fieldSystem, PARTY_MENU_TYPE_BASIC, PARTY_MENU_MODE_NPC_TRADE);

    FieldSystem_StartChildProcess(fieldSystem, &gPokemonPartyAppTemplate, partyMenu);
    return partyMenu;
}

int PartyMenu_GetSelectedSlot(PartyMenu *partyMenu)
{
    return partyMenu->selectedMonSlot;
}

PartyMenu *FieldSystem_OpenPartyMenu_SelectForDaycare(int unused, FieldSystem *fieldSystem, int selectedMonSlot)
{
    PartyMenu *partyMenu = PartyMenu_New(HEAP_ID_FIELD2, fieldSystem, PARTY_MENU_TYPE_BASIC, PARTY_MENU_MODE_DAYCARE);
    partyMenu->selectedMonSlot = selectedMonSlot;

    FieldSystem_StartChildProcess(fieldSystem, &gPokemonPartyAppTemplate, partyMenu);
    return partyMenu;
}

int PartyMenu_GetMenuSelectionResult(PartyMenu *partyMenu)
{
    return partyMenu->menuSelectionResult;
}

int PokemonSummary_GetPartySlot(PokemonSummary *monSummary)
{
    return monSummary->monIndex;
}

BOOL sub_0203D444(FieldTask *taskMan)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    UnkStruct_0203D444 *taskEnv = FieldTask_GetEnv(taskMan);
    int *taskState = FieldTask_GetState(taskMan);

    switch (*taskState) {
    case 0:
        FieldSystem_StartChildProcess(fieldSystem, &gPokemonPartyAppTemplate, taskEnv->partyMenu);
        *taskState = 1;
        break;
    case 1:
        if (!FieldSystem_IsRunningApplication(fieldSystem)) {
            switch (taskEnv->partyMenu->selectedMonSlot) {
            case PARTY_MENU_SLOT_CANCEL:
                UnionRoom_SendPartySelectionResult(UR_PARTY_SELECTION_CANCELLED);
                *taskState = 4;
                break;
            case 6:
                UnionRoom_SendPartySelectionResult(UR_PARTY_SELECTION_CONFIRMED);
                *taskState = 4;
                break;
            default:
                *taskState = 2;
            }
        }
        break;
    case 2:
        taskEnv->monSummary = sub_0203D670(fieldSystem, taskEnv->heapID, SUMMARY_MODE_NORMAL);
        taskEnv->monSummary->monIndex = taskEnv->partyMenu->selectedMonSlot;
        FieldSystem_OpenSummaryScreen(fieldSystem, taskEnv->monSummary);
        *taskState = 3;
        break;
    case 3:
        if (!FieldSystem_IsRunningApplication(fieldSystem)) {
            Heap_Free(taskEnv->monSummary);
            *taskState = 0;
        }
        break;
    case 4:
        Heap_Free(taskEnv);
        return 1;
    }

    return 0;
}

PartyMenu *FieldSystem_OpenPartyMenu_SelectForUnionRoomBattle(FieldTask *taskMan, enum HeapID heapID)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);

    UnkStruct_0203D444 *v0 = Heap_Alloc(heapID, sizeof(UnkStruct_0203D444));
    v0->heapID = heapID;

    PartyMenu *partyMenu = PartyMenu_New(heapID, fieldSystem, PARTY_MENU_TYPE_BASIC, PARTY_MENU_MODE_SELECT_CONFIRM);
    partyMenu->minSelectionSlots = 2;
    partyMenu->maxSelectionSlots = 2;
    partyMenu->reqLevel = 30;
    partyMenu->battleRegulation = NULL;
    v0->partyMenu = partyMenu;

    FieldTask_InitCall(taskMan, sub_0203D444, v0);

    return partyMenu;
}

PartyMenu *FieldSystem_OpenPartyMenu_SelectForContest(int unused, FieldSystem *fieldSystem, enum PokemonContestType contestType, int contestRank, int useDefaultContestRank, int selectedMonSlot)
{
    PartyMenu *partyMenu = PartyMenu_New(HEAP_ID_FIELD2, fieldSystem, PARTY_MENU_TYPE_BASIC, PARTY_MENU_MODE_CONTEST);
    partyMenu->selectedMonSlot = selectedMonSlot;
    partyMenu->unk_29 = 2;
    partyMenu->contestType = contestType;

    if (useDefaultContestRank == FALSE) {
        partyMenu->contestRank = contestRank;
    } else {
        partyMenu->contestRank = CONTEST_RANK_NORMAL;
    }

    FieldSystem_StartChildProcess(fieldSystem, &gPokemonPartyAppTemplate, partyMenu);

    return partyMenu;
}

void *FieldSystem_GetPartyMenuMonSummary(int unused, FieldSystem *fieldSystem, int partySlot)
{
    PokemonSummary *monSummary = Heap_Alloc(HEAP_ID_FIELD2, sizeof(PokemonSummary));

    monSummary->monData = SaveData_GetParty(fieldSystem->saveData);
    monSummary->options = SaveData_GetOptions(fieldSystem->saveData);
    monSummary->dataType = SUMMARY_DATA_PARTY_MON;
    monSummary->monIndex = partySlot;
    monSummary->monMax = Party_GetCurrentCount(monSummary->monData);
    monSummary->move = 0;
    monSummary->mode = SUMMARY_MODE_NORMAL;
    monSummary->specialRibbons = SaveData_GetRibbons(fieldSystem->saveData);
    monSummary->dexMode = SaveData_GetDexMode(fieldSystem->saveData);
    monSummary->showContest = PokemonSummaryScreen_ShowContestData(fieldSystem->saveData);
    monSummary->chatotCry = NULL;

    PokemonSummaryScreen_FlagVisiblePages(monSummary, gAllSummaryScreenPages);
    PokemonSummaryScreen_SetPlayerProfile(monSummary, SaveData_GetTrainerInfo(fieldSystem->saveData));
    FieldSystem_StartChildProcess(fieldSystem, &gPokemonSummaryScreenApp, monSummary);

    return monSummary;
}

PartyMenu *FieldSystem_OpenPartyMenu_SelectForSpinTrade(FieldSystem *fieldSystem, int selectedMonSlot);

PokemonSummary *sub_0203D670(FieldSystem *fieldSystem, enum HeapID heapID, int mode);

void *FieldSystem_OpenSummaryScreenSelectMove(enum HeapID heapID, FieldSystem *fieldSystem, u8 partySlot);

int PokemonSummary_GetSelectedMoveSlot(void *summary);

void FieldSystem_OpenPokemonStorage(FieldSystem *fieldSystem, PokemonStorageSession *pokemonStorageSession);

BOOL sub_0203D764(FieldTask *taskMan);

void sub_0203D80C(FieldTask *taskMan, u16 *param1, u16 *param2, u16 *param3);

void FieldSystem_OpenEasyChat(FieldSystem *fieldSystem, EasyChatArgs *args);

void FieldSystem_OpenTownMap(FieldSystem *fieldSystem, TownMapContext *townMapCtx);

void *FieldSystem_OpenTownMapItem(FieldSystem *fieldSystem);

void OpenOptionsMenu(FieldSystem *fieldSystem, Options *options);

void *FieldSystem_OpenOptionsMenu(FieldSystem *fieldSystem);

extern const ApplicationManagerTemplate gMailAppArgsTemplate;

void LaunchMailApp(FieldSystem *fieldSystem, MailAppArgs *mailAppArgs);

MailAppArgs *FieldSystem_LaunchMailApp_Write(FieldSystem *fieldSystem, enum MailContext context, u8 partySlot, u8 mailType, int unusedHeapID);

MailAppArgs *FieldSystem_LaunchMailApp_Read(FieldSystem *fieldSystem, enum MailContext context, u8 param2, enum HeapID heapID);

MailAppArgs *FieldSystem_LaunchMailApp_ReadHeld(FieldSystem *fieldSystem, Pokemon *mon, enum HeapID heapID);

void OpenPoffinCaseApp(FieldSystem *fieldSystem, PoffinCaseAppData *poffinCaseAppData);

PoffinCaseAppData *FieldSystem_LaunchPoffinCaseApp(FieldSystem *fieldSystem, enum HeapID heapID);

void FieldSystem_OpenBattleTowerRecordsApp(FieldSystem *fieldSystem, BattleTowerRecordsAppArgs *args);

UnkStruct_0203DA00 *sub_0203DA00(enum HeapID heapID, SaveData *saveData, int slot, BOOL *param3, BOOL param4);

BOOL sub_0203DA64(FieldTask *taskMan);

void sub_0203DAC0(FieldTask *taskMan, u16 *param1, SaveData *saveData, u16 param3, u16 param4);

BOOL sub_0203DB10(FieldSystem *fieldSystem, void *param1);

BOOL sub_0203DB24(FieldSystem *fieldSystem, void *param1);

void sub_0203DB38(TradeRoomArgs *trArgs, FieldSystem *fieldSystem);

void sub_0203DBC0(TradeRoomArgs *trArgs);

BOOL sub_0203DBF0(FieldTask *taskMan);

void sub_0203DDDC(FieldTask *taskMan);

extern const ApplicationManagerTemplate Unk_020EA258;

extern const ApplicationManagerTemplate Unk_020EA248;

void sub_0203DDFC(FieldSystem *fieldSystem);

void *sub_0203DE34(FieldSystem *fieldSystem);

extern const ApplicationManagerTemplate Unk_020EA238;

void sub_0203DE78(FieldSystem *fieldSystem, SaveData *saveData);

void sub_0203DE88(FieldSystem *fieldSystem, SaveData *saveData);

BOOL sub_0203DE98(FieldTask *taskMan);

void sub_0203DF68(FieldTask *taskMan);

void sub_0203DFE8(
    FieldTask *taskMan,
    enum NamingScreenType type,
    int param2,
    int param3,
    int param4,
    const u16 *param5,
    u16 *param6);

void FieldSystem_OpenTrainerCase(FieldSystem *fieldSystem, TrainerCase *trainerCase);

BOOL FieldSystem_OpenPokedex(FieldSystem *fieldSystem, PokedexOverlayArgs *args);

void FieldSystem_LaunchChooseStarterApp(FieldSystem *fieldSystem, ChooseStarterData *chooseStarterData);

void FieldSystem_LaunchSignatureApp(FieldSystem *fieldSystem);

void FieldSystem_LaunchGTSApp(FieldSystem *fieldSystem, BOOL connectToWiFi);

void *sub_0203E1AC(FieldSystem *fieldSystem, int param1, int param2);

extern const ApplicationManagerTemplate Unk_020EA328;

void sub_0203E224(FieldSystem *fieldSystem);

void FieldTask_StartHallOfFame(FieldSystem *fieldSystem, HallOfFameDisplayData *displayData);

void *FieldTask_OpenPCHallOfFameScreen(FieldSystem *fieldSystem);

void FieldSystem_StartEndCredits(FieldSystem *fieldSystem, ClearGamePlayerInfo *clearGamePlayerInfo);

void FieldSystem_OpenMoveReminderMenu(FieldSystem *fieldSystem, MoveReminderData *moveReminderData);

void FieldTask_PlayBoatCutscene_CanalaveShip(FieldSystem *fieldSystem, void *taskEnv);

void FieldTask_PlayBoatCutscene_SnowpointShip(FieldSystem *fieldSystem, void *taskEnv);

void FieldSystem_HatchEgg(FieldSystem *fieldSystem);

BOOL sub_0203E348(FieldSystem *fieldSystem, UnkStruct_0203E348 *param1);

BOOL sub_0203E35C(FieldTask *taskMan);

void sub_0203E414(FieldTask *task, int slotMachineID);

enum SlotMachineID {
    SLOT_MACHINE_0,
    SLOT_MACHINE_1,
    SLOT_MACHINE_2,
    SLOT_MACHINE_3,
    SLOT_MACHINE_4,
    SLOT_MACHINE_5,
    SLOT_MACHINE_6,
    SLOT_MACHINE_7,
    SLOT_MACHINE_8,
    SLOT_MACHINE_9,
    SLOT_MACHINE_10,
    SLOT_MACHINE_11,
    SLOT_MACHINE_COUNT
};

u8 sub_0203E484(SaveData *saveData, u8 slotMachineID);

BOOL FieldTask_AccessoryShop(FieldTask *task);

void AccessoryShop_Init(FieldTask *task);

void *FieldSystem_ShowDiploma(FieldSystem *fieldSystem, enum HeapID heapID, BOOL isNatDex);

void *FieldSystem_OpenBattleFrontierRecord(FieldSystem *fieldSystem, u8 challengeType, u8 facility, u16 species, enum HeapID heapID);

PartyMenu *FieldSystem_OpenPartyMenu_SelectForItemUsage(FieldSystem *fieldSystem, enum HeapID heapID, enum Item item);

void *FieldSystem_OpenScratchOffCardsApp(FieldSystem *fieldSystem, enum HeapID heapID);

extern const u8 sTeachMoveSummaryPages[3];

void *FieldSystem_OpenSummaryScreenTeachMove(int unused, FieldSystem *fieldSystem, u16 partySlot, u16 move);

void sub_0203E6C0(FieldSystem *fieldSystem, int param1, int param2);

FS_EXTERN_OVERLAY(library_tv);

extern const ApplicationManagerTemplate LibraryTV_template;

void FieldSystem_StartLibraryTV(FieldSystem *fieldSystem);

extern const ApplicationManagerTemplate sDWWarpTemplate;

void FieldSystem_StartDWWarp(FieldSystem *fieldSystem);
