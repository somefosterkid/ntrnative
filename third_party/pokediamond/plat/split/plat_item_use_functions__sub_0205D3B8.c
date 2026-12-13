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
static void UseTownMapFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseExplorerKitFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseBicycleFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseJournalFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseTMHMFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseMailFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseBerryFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UsePoffinCaseFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UsePalPadFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UsePokeRadarFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseSprayDuckFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseMulchFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseHoneyFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseVsSeekerFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseOldRodFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseGoodRodFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
void UseSuperRodFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseEvoStoneFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseEscapeRopeFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseAzureFluteFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseVsRecorderFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
static void UseGracideaFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);
BOOL UseBicycleInField(ItemFieldUseContext *usageContext);
BOOL UseJournalInField(ItemFieldUseContext *usageContext);
BOOL UseOldRodInField(ItemFieldUseContext *usageContext);
BOOL UseGoodRodInField(ItemFieldUseContext *usageContext);
BOOL UseSuperRodInField(ItemFieldUseContext *usageContext);
static BOOL UseBagMessageItem(ItemFieldUseContext *usageContext);
static BOOL UseTownMapInField(ItemFieldUseContext *usageContext);
BOOL UsePoffinCaseInField(ItemFieldUseContext *usageContext);
BOOL UsePalPadInField(ItemFieldUseContext *usageContext);
static BOOL UseExplorerKitInField(ItemFieldUseContext *usageContext);
BOOL UsePokeRadarInField(ItemFieldUseContext *usageContext);
BOOL UseSprayDuckInField(ItemFieldUseContext *usageContext);
BOOL UseVsSeekerInField(ItemFieldUseContext *usageContext);
static BOOL UseAzureFluteInField(ItemFieldUseContext *usageContext);
static BOOL UseVsRecorderInField(ItemFieldUseContext *usageContext);
static BOOL UseGracideaInField(ItemFieldUseContext *usageContext);
void *sub_02068BEC(void *some_param);
void *sub_02068B9C(void *some_param);
static void *sub_02068708(void *some_param);
void *sub_02068A28(void *some_param);
static void *sub_020691CC(void *some_param);
static void *OpenPartyMenuForGracidea(void *fieldSystem);
enum ItemUseCheckResult CanUseBicycle(const ItemUseContext *usageContext);
enum ItemUseCheckResult CanUseExplorerKit(const ItemUseContext *usageContext);
enum ItemUseCheckResult CanUseBerry(const ItemUseContext *usageContext);
enum ItemUseCheckResult CanUsePokeRadar(const ItemUseContext *usageContext);
enum ItemUseCheckResult CanUseSprayDuck(const ItemUseContext *usageContext);
enum ItemUseCheckResult CanUseMulch(const ItemUseContext *usageContext);
enum ItemUseCheckResult CanUseVsSeeker(const ItemUseContext *usageContext);
enum ItemUseCheckResult CanUseFishingRod(const ItemUseContext *usageContext);
static enum ItemUseCheckResult CanUseEscapeRope(const ItemUseContext *usageContext);
static enum ItemUseCheckResult CanUseAzureFlute(const ItemUseContext *usageContext);
BOOL MountOrUnmountBicycle(FieldTask *task);
static BOOL PrintRegisteredKeyItemUseMessage(FieldTask *task);
void RegisteredItem_CreateGoToAppTask(ItemFieldUseContext *usageContext, void *param1);
static BOOL RegisteredItem_GoToApp(FieldTask *task);
static BOOL WarpWithEscapeRope(FieldTask *task);
static BOOL sub_020685AC(FieldTask *task);
static void PrintRegisteredKeyItemError(ItemFieldUseContext *usageContext, u32 param1);

// clang-format off
extern const ItemUseFuncDat sItemUseFuncs[];
// clang-format on

u32 ItemUseFunction_Get(u16 funcType, u16 functionIdx);

void ItemUseContext_Init(FieldSystem *fieldSystem, ItemUseContext *ctxOut);

void ItemUseContext_InitForDistortionWorld(FieldSystem *fieldSystem, ItemUseContext *ctxOut);

UnkStruct_0206851C *sub_0206851C(u32 param0, u16 param1, u16 param2, u16 param3, u16 param4);

void sub_02068540(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext, u32 param2);

void sub_02068584(ItemFieldUseContext *usageContext, u32 param1);

BOOL sub_020685AC(FieldTask *task);

void UseHealingItemFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

void UseTownMapFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UseTownMapInField(ItemFieldUseContext *usageContext);

void *sub_02068708(void *fieldSystem);

void UseExplorerKitFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UseExplorerKitInField(ItemFieldUseContext *usageContext);

enum ItemUseCheckResult CanUseExplorerKit(const ItemUseContext *usageContext);

void UseBicycleFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext);

BOOL UseBicycleInField(ItemFieldUseContext *usageContext);

BOOL MountOrUnmountBicycle(FieldTask *task);

enum ItemUseCheckResult CanUseBicycle(const ItemUseContext *usageContext);

void UseJournalFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(usageContext->fieldTask);
    StartMenu *v1 = FieldTask_GetEnv(usageContext->fieldTask);

    sub_0203D30C(fieldSystem, NULL);
    StartMenu_SetCallback(v1, StartMenu_ExitJournal);
}

BOOL UseJournalInField(ItemFieldUseContext *usageContext)
{
    RegisteredItem_CreateGoToAppTask(usageContext, sub_02068A28);
    return TRUE;
}

void *sub_02068A28(void *some_param)
{
    sub_0203D30C(some_param, NULL);
    return NULL;
}

void UseTMHMFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(usageContext->fieldTask);
    StartMenu *menu = FieldTask_GetEnv(usageContext->fieldTask);
    PartyMenu *partyMenu = Heap_Alloc(HEAP_ID_FIELD2, sizeof(PartyMenu));

    memset(partyMenu, 0, sizeof(PartyMenu));

    partyMenu->party = SaveData_GetParty(fieldSystem->saveData);
    partyMenu->bag = SaveData_GetBag(fieldSystem->saveData);
    partyMenu->mailbox = SaveData_GetMailbox(fieldSystem->saveData);
    partyMenu->options = SaveData_GetOptions(fieldSystem->saveData);
    partyMenu->fieldMoveContext = &menu->fieldMoveContext;
    partyMenu->type = PARTY_MENU_TYPE_BASIC;
    partyMenu->mode = PARTY_MENU_MODE_TEACH_MOVE;
    partyMenu->fieldSystem = fieldSystem;
    partyMenu->usedItemID = usageContext->item;
    partyMenu->selectedMonSlot = usageContext->selectedMonSlot;
    partyMenu->learnedMove = Item_MoveForTMHM(usageContext->item);

    FieldSystem_StartChildProcess(fieldSystem, &gPokemonPartyAppTemplate, partyMenu);
    menu->taskData = partyMenu;
    StartMenu_SetCallback(menu, StartMenu_ExitPartyMenu);
}

void UseMailFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(usageContext->fieldTask);
    StartMenu *menu = FieldTask_GetEnv(usageContext->fieldTask);
    MailAppArgs *args = FieldSystem_LaunchMailApp_Read(fieldSystem, MAIL_CONTEXT_CHECK, Item_GetMailType(usageContext->item), HEAP_ID_FIELD2);

    menu->additionalTaskContext = StartMenu_BuildMailData(usageContext->item, MAIL_READ_FROM_BAG, 0);
    menu->taskData = args;

    StartMenu_SetCallback(menu, StartMenu_ExitMail);
}

enum ItemUseCheckResult CanUseBerry(const ItemUseContext *usageContext)
{
    return ITEM_USE_CAN_USE;
}

void UseBerryFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext)
{
    FieldSystem *fieldSystem;
    StartMenu *v1;
    MapObject *v2;

    fieldSystem = FieldTask_GetFieldSystem(usageContext->fieldTask);
    v1 = FieldTask_GetEnv(usageContext->fieldTask);

    if (additionalContext->berryPatchFlags & BERRY_PATCH_FLAG_EMPTY) {
        sub_02068540(usageContext, additionalContext, SCRIPT_ID(BERRY_TREE_INTERACTIONS, 1));
    } else {
        UseHealingItemFromMenu(usageContext, additionalContext);
    }
}

BOOL BerryPatch_IsEmpty(const ItemUseContext *usageContext)
{
    if (usageContext->berryPatchFlags & BERRY_PATCH_FLAG_EMPTY) {
        return TRUE;
    }

    return FALSE;
}

void UsePoffinCaseFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(usageContext->fieldTask);
    StartMenu *menu = FieldTask_GetEnv(usageContext->fieldTask);
    PoffinCaseAppData *poffinCase = FieldSystem_LaunchPoffinCaseApp(fieldSystem, HEAP_ID_FIELD2);

    menu->taskData = poffinCase;
    StartMenu_SetCallback(menu, StartMenu_ExitPoffinCase);
}

BOOL UsePoffinCaseInField(ItemFieldUseContext *usageContext)
{
    RegisteredItem_CreateGoToAppTask(usageContext, sub_02068B9C);
    return TRUE;
}

void *sub_02068B9C(void *some_param)
{
    return FieldSystem_LaunchPoffinCaseApp(some_param, HEAP_ID_FIELD2);
}

void UsePalPadFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(usageContext->fieldTask);
    StartMenu *menu = FieldTask_GetEnv(usageContext->fieldTask);

    sub_0203DE78(fieldSystem, fieldSystem->saveData);
    menu->taskData = NULL;
    StartMenu_SetCallback(menu, StartMenu_ExitPalPad);
}

BOOL UsePalPadInField(ItemFieldUseContext *usageContext)
{
    RegisteredItem_CreateGoToAppTask(usageContext, sub_02068BEC);
    return TRUE;
}

void *sub_02068BEC(void *some_param)
{
    sub_0203DE78(some_param, ((FieldSystem *)some_param)->saveData);
    return NULL;
}

void UsePokeRadarFromMenu(ItemMenuUseContext *usageContext, const ItemUseContext *additionalContext)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(usageContext->fieldTask);
    StartMenu *menu = FieldTask_GetEnv(usageContext->fieldTask);
    int *v2 = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(int));

    (*v2) = 0;
    FieldSystem_StartFieldMap(fieldSystem);

    menu->callback = RefreshRadarChain;
    menu->taskData = v2;
    menu->state = START_MENU_STATE_NEW_TASK;
}

BOOL UsePokeRadarInField(ItemFieldUseContext *usageContext)
{
    int *v0 = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(int));

    *v0 = 0;
    FieldSystem_CreateTask(usageContext->fieldSystem, RefreshRadarChain, v0);

    return FALSE;
}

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
