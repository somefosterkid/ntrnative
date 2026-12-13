#include "item_use_functions.h"

#include "nitro/types.h"
#include <nitro.h>
#include <string.h>

#include "constants/savedata/vars_flags.h"

#include "struct_decls/map_object.h"

#include "applications/mail.h"
#include "applications/party_menu/defs.h"
#include "applications/party_menu/main.h"
#include "applications/poffin_case/main.h"
#include "field/field_system.h"
#include "overlay005/fieldmap.h"
#include "overlay005/fishing.h"
#include "overlay005/ov5_021DFB54.h"
#include "overlay005/ov5_021F007C.h"
#include "overlay005/save_info_window.h"
#include "overlay005/struct_ov5_021F0468_decl.h"
#include "overlay006/field_warp.h"
#include "savedata/save_table.h"

#include "bag.h"
#include "bag_context.h"
#include "berry_patch_manager.h"
#include "bg_window.h"
#include "field_bgm.h"
#include "field_map_change.h"
#include "field_message.h"
#include "field_system.h"
#include "field_task.h"
#include "game_options.h"
#include "heap.h"
#include "item.h"
#include "item_use_functions.h"
#include "items.h"
#include "mail.h"
#include "map_header.h"
#include "map_header_data.h"
#include "map_object.h"
#include "map_object_move.h"
#include "map_tile_behavior.h"
#include "party.h"
#include "player_avatar.h"
#include "player_move.h"
#include "pokedex.h"
#include "pokeradar.h"
#include "render_window.h"
#include "save_player.h"
#include "screen_fade.h"
#include "script_manager.h"
#include "sound.h"
#include "start_menu.h"
#include "string_gf.h"
#include "system.h"
#include "system_flags.h"
#include "system_vars.h"
#include "terrain_collision_manager.h"
#include "unk_0203C954.h"
#include "unk_0203D1B8.h"
#include "unk_0206B9D8.h"
#include "vars_flags.h"

#include "res/text/bank/location_names.h"

typedef struct ItemUseFuncDat {
    ItemMenuUseFunc useItemFromMenuFunc;
    ItemFieldUseFunc useItemInFieldFunc;
    ItemCheckUseFunc canUseItemFunc;
} ItemUseFuncDat;

void *FieldSystem_OpenTownMapItem(FieldSystem *fieldSystem);
static void ItemUseContext_InitForDistortionWorld(FieldSystem *fieldSystem, ItemUseContext *usageContext);
void UseHealingItemFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseTownMapFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseExplorerKitFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseBicycleFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseJournalFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseTMHMFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseMailFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseBerryFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UsePoffinCaseFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UsePalPadFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UsePokeRadarFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseSprayDuckFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseMulchFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseHoneyFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseVsSeekerFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseOldRodFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseGoodRodFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseSuperRodFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseEvoStoneFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseEscapeRopeFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseAzureFluteFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseVsRecorderFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseGracideaFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static BOOL UseBicycleInField(ItemFieldUseContext *usageContext);
static BOOL UseJournalInField(ItemFieldUseContext *usageContext);
static BOOL UseOldRodInField(ItemFieldUseContext *usageContext);
static BOOL UseGoodRodInField(ItemFieldUseContext *usageContext);
static BOOL UseSuperRodInField(ItemFieldUseContext *usageContext);
static BOOL UseBagMessageItem(ItemFieldUseContext *usageContext);
BOOL UseTownMapInField(ItemFieldUseContext *usageContext);
static BOOL UsePoffinCaseInField(ItemFieldUseContext *usageContext);
static BOOL UsePalPadInField(ItemFieldUseContext *usageContext);
static BOOL UseExplorerKitInField(ItemFieldUseContext *usageContext);
static BOOL UsePokeRadarInField(ItemFieldUseContext *usageContext);
static BOOL UseSprayDuckInField(ItemFieldUseContext *usageContext);
static BOOL UseVsSeekerInField(ItemFieldUseContext *usageContext);
static BOOL UseAzureFluteInField(ItemFieldUseContext *usageContext);
static BOOL UseVsRecorderInField(ItemFieldUseContext *usageContext);
static BOOL UseGracideaInField(ItemFieldUseContext *usageContext);
static void *sub_02068BEC(void *some_param);
static void *sub_02068B9C(void *some_param);
void *sub_02068708(void *some_param);
static void *sub_02068A28(void *some_param);
static void *sub_020691CC(void *some_param);
static void *OpenPartyMenuForGracidea(void *fieldSystem);
static enum ItemUseCheckResult CanUseBicycle(const ItemUseContext *usageContext);
static enum ItemUseCheckResult CanUseExplorerKit(const ItemUseContext *usageContext);
static enum ItemUseCheckResult CanUseBerry(const ItemUseContext *usageContext);
static enum ItemUseCheckResult CanUsePokeRadar(const ItemUseContext *usageContext);
static enum ItemUseCheckResult CanUseSprayDuck(const ItemUseContext *usageContext);
static enum ItemUseCheckResult CanUseMulch(const ItemUseContext *usageContext);
static enum ItemUseCheckResult CanUseVsSeeker(const ItemUseContext *usageContext);
static enum ItemUseCheckResult CanUseFishingRod(const ItemUseContext *usageContext);
static enum ItemUseCheckResult CanUseEscapeRope(const ItemUseContext *usageContext);
static enum ItemUseCheckResult CanUseAzureFlute(const ItemUseContext *usageContext);
static BOOL MountOrUnmountBicycle(FieldTask *task);
static BOOL PrintRegisteredKeyItemUseMessage(FieldTask *task);
void RegisteredItem_CreateGoToAppTask(ItemFieldUseContext *usageContext, void *param1);
static BOOL RegisteredItem_GoToApp(FieldTask *task);
static BOOL WarpWithEscapeRope(FieldTask *task);
BOOL sub_020685AC(FieldTask *task);
static void PrintRegisteredKeyItemError(ItemFieldUseContext *usageContext, u32 param1);

// clang-format off
extern const ItemUseFuncDat sItemUseFuncs[];
// clang-format on

u32 ItemUseFunction_Get(u16 funcType, u16 functionIdx);

void ItemUseContext_Init(FieldSystem *fieldSystem, ItemUseContext *ctxOut);

void ItemUseContext_InitForDistortionWorld(FieldSystem *fieldSystem, ItemUseContext *ctxOut);

UnkStruct_0206851C *sub_0206851C(u32 param0, u16 param1, u16 param2, u16 param3, u16 param4)
{
    UnkStruct_0206851C *v0 = Heap_Alloc(HEAP_ID_FIELD3, sizeof(UnkStruct_0206851C));

    v0->unk_00 = param0;
    v0->unk_04 = param1;
    v0->unk_06 = param2;
    v0->unk_08 = param3;
    v0->unk_0A = param4;

    return v0;
}

void sub_02068540(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext, u32 param2)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(usageContext->fieldTask);
    StartMenu *menu = FieldTask_GetEnv(usageContext->fieldTask);

    FieldSystem_StartFieldMap(fieldSystem);

    menu->callback = sub_020685AC;
    menu->taskData = sub_0206851C(param2, usageContext->item, 0, 0, 0);
    menu->state = START_MENU_STATE_NEW_TASK;
}

void sub_02068584(ItemFieldUseContext *usageContext, u32 param1)
{
    void *v0 = sub_0206851C(param1, usageContext->unk_28, 0, 0, 0);
    FieldSystem_CreateTask(usageContext->fieldSystem, sub_020685AC, v0);
}

BOOL sub_020685AC(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    UnkStruct_0206851C *v1 = FieldTask_GetEnv(task);
    int *v2 = FieldTask_GetState(task);
    MapObject *v3;

    switch (*v2) {
    case 0:
        sub_0203C9D4(fieldSystem, &v3);
        ScriptManager_Start(task, v1->unk_00, v3, NULL);

        *(u16 *)FieldSystem_GetScriptMemberPtr(fieldSystem, SCRIPT_DATA_PARAMETER_0) = v1->unk_04;
        *(u16 *)FieldSystem_GetScriptMemberPtr(fieldSystem, SCRIPT_DATA_PARAMETER_1) = v1->unk_06;
        *(u16 *)FieldSystem_GetScriptMemberPtr(fieldSystem, SCRIPT_DATA_PARAMETER_2) = v1->unk_08;
        *(u16 *)FieldSystem_GetScriptMemberPtr(fieldSystem, SCRIPT_DATA_PARAMETER_3) = v1->unk_0A;

        (*v2)++;
        break;
    case 1:
        Heap_Free(v1);
        return TRUE;
    }

    return FALSE;
}

void UseHealingItemFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(usageContext->fieldTask);
    StartMenu *menu = FieldTask_GetEnv(usageContext->fieldTask);
    PartyMenu *partyMenu = Heap_Alloc(HEAP_ID_FIELD2, sizeof(PartyMenu));

    memset(partyMenu, 0, sizeof(PartyMenu));

    partyMenu->party = SaveData_GetParty(fieldSystem->saveData);
    partyMenu->bag = SaveData_GetBag(fieldSystem->saveData);
    partyMenu->mailbox = SaveData_GetMailbox(fieldSystem->saveData);
    partyMenu->options = SaveData_GetOptions(fieldSystem->saveData);
    partyMenu->broadcast = SaveData_GetTVBroadcast(fieldSystem->saveData);
    partyMenu->fieldMoveContext = &menu->fieldMoveContext;
    partyMenu->type = PARTY_MENU_TYPE_BASIC;
    partyMenu->mode = PARTY_MENU_MODE_USE_ITEM;
    partyMenu->fieldSystem = fieldSystem;
    partyMenu->usedItemID = usageContext->item;
    partyMenu->selectedMonSlot = usageContext->selectedMonSlot;

    FieldSystem_StartChildProcess(fieldSystem, &gPokemonPartyAppTemplate, partyMenu);
    menu->taskData = partyMenu;
    StartMenu_SetCallback(menu, StartMenu_ExitPartyMenu);
}

void UseTownMapFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(usageContext->fieldTask);
    StartMenu *menu = FieldTask_GetEnv(usageContext->fieldTask);

    menu->taskData = FieldSystem_OpenTownMapItem(fieldSystem);
    StartMenu_SetCallback(menu, StartMenu_ExitTownMap);
}

BOOL UseTownMapInField(ItemFieldUseContext *usageContext)
{
    RegisteredItem_CreateGoToAppTask(usageContext, sub_02068708);
    return TRUE;
}

void *sub_02068708(void *fieldSystem)
{
    return FieldSystem_OpenTownMapItem(fieldSystem);
}

void UseExplorerKitFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UseExplorerKitInField(ItemFieldUseContext *usageContext);

enum ItemUseCheckResult CanUseExplorerKit(const ItemUseContext *usageContext);

void UseBicycleFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UseBicycleInField(ItemFieldUseContext *usageContext);

BOOL MountOrUnmountBicycle(FieldTask *task);

enum ItemUseCheckResult CanUseBicycle(const ItemUseContext *usageContext);

void UseJournalFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UseJournalInField(ItemFieldUseContext *usageContext);

void *sub_02068A28(void *some_param);

void UseTMHMFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

void UseMailFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

enum ItemUseCheckResult CanUseBerry(const ItemUseContext *usageContext);

void UseBerryFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL BerryPatch_IsEmpty(const ItemUseContext *usageContext);

void UsePoffinCaseFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UsePoffinCaseInField(ItemFieldUseContext *usageContext);

void *sub_02068B9C(void *some_param);

void UsePalPadFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UsePalPadInField(ItemFieldUseContext *usageContext);

void *sub_02068BEC(void *some_param);

void UsePokeRadarFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UsePokeRadarInField(ItemFieldUseContext *usageContext);

enum ItemUseCheckResult CanUsePokeRadar(const ItemUseContext *usageContext);

void UseSprayDuckFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UseSprayDuckInField(ItemFieldUseContext *usageContext);

enum ItemUseCheckResult CanUseSprayDuck(const ItemUseContext *usageContext);

void UseMulchFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

enum ItemUseCheckResult CanUseMulch(const ItemUseContext *usageContext);

void UseHoneyFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

void UseVsSeekerFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UseVsSeekerInField(ItemFieldUseContext *usageContext);

enum ItemUseCheckResult CanUseVsSeeker(const ItemUseContext *usageContext);

void UseOldRodFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UseOldRodInField(ItemFieldUseContext *usageContext);

void UseGoodRodFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UseGoodRodInField(ItemFieldUseContext *usageContext);

void UseSuperRodFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UseSuperRodInField(ItemFieldUseContext *usageContext);

enum ItemUseCheckResult CanUseFishingRod(const ItemUseContext *usageContext);

BOOL UseBagMessageItem(ItemFieldUseContext *usageContext);

BOOL PrintRegisteredKeyItemUseMessage(FieldTask *task);

void UseEvoStoneFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

void UseEscapeRopeFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

enum ItemUseCheckResult CanUseEscapeRope(const ItemUseContext *usageContext);

BOOL WarpWithEscapeRope(FieldTask *task);

void UseAzureFluteFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UseAzureFluteInField(ItemFieldUseContext *usageContext);

enum ItemUseCheckResult CanUseAzureFlute(const ItemUseContext *usageContext);

void UseVsRecorderFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UseVsRecorderInField(ItemFieldUseContext *usageContext);

void *sub_020691CC(void *some_param);

void UseGracideaFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UseGracideaInField(ItemFieldUseContext *usageContext);

void *OpenPartyMenuForGracidea(void *fieldSystem);

BOOL sub_02069238(FieldSystem *fieldSystem);

void PrintRegisteredKeyItemError(ItemFieldUseContext *usageContext, u32 error);

BOOL RegisteredItem_GoToApp(FieldTask *task);

void RegisteredItem_CreateGoToAppTask(ItemFieldUseContext *usageContext, void *param1);
