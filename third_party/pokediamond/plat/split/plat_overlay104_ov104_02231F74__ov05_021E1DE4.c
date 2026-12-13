#include "overlay104/ov104_02231F74.h"

#include <nitro.h>
#include <string.h>

#include "constants/battle_frontier_movements.h"
#include "constants/field_base_tiles.h"
#include "constants/narc.h"

#include "applications/party_menu/main.h"
#include "overlay063/ov63_0222BE18.h"
#include "overlay063/ov63_0222CCE4.h"
#include "overlay063/ov63_0222D77C.h"
#include "overlay063/struct_ov63_0222BEC0_decl.h"
#include "overlay063/struct_ov63_0222CCB8.h"
#include "overlay104/defs.h"
#include "overlay104/frontier_script_context.h"
#include "overlay104/frontier_script_manager.h"
#include "overlay104/struct_ov104_0222FEDC.h"
#include "overlay104/struct_ov104_02230BE4.h"
#include "overlay104/struct_ov104_0223319C.h"
#include "overlay104/struct_ov104_022331E8.h"

#include "battle_frontier.h"
#include "bg_window.h"
#include "character_sprite.h"
#include "easy_chat_sentence.h"
#include "font.h"
#include "game_options.h"
#include "heap.h"
#include "list_menu.h"
#include "menu.h"
#include "message.h"
#include "narc.h"
#include "palette.h"
#include "pltt_transfer.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "render_text.h"
#include "render_window.h"
#include "save_player.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"

#define LIST_MENU_ENTRY_NO_ALT_TEXT 0xFF
#define LIST_MENU_BUILDER_HEADER    0xFA
#define LIST_MENU_MAX_DISPLAY       8
#define CURSOR_MARGIN_SIZE          12

#define MON_SPRITE_BASE_RESOURCE_ID       2000
#define ITEM_SPRITE_BASE_RESOURCE_ID      2009
#define ITEM_SPRITE_SECONDARY_RESOURCE_ID 2001

typedef struct {
    u16 unk_00;
    u16 unk_02;
} UnkStruct_ov104_022419A0;

static void OpenMessageBox(FrontierScriptManager *scriptMan);
static void GetMessage(FrontierScriptManager *scriptMan, const MessageLoader *msgLoader, u32 entryID);
static void PrintMessage(FrontierScriptManager *scriptMan, enum Font font, int renderDelay, BOOL canSpeedUp, int autoScroll);
static void FrontierMenuManager_Init(FrontierScriptManager *scriptMan, FrontierMenuManager *menuManager, u8 anchorX, u8 anchorY, u8 initialCursorPos, u8 canExitWithB, u16 *selectedOptionPtr, StringTemplate *strTemplate, MessageLoader *msgLoader);
static void AddMenuEntry(FrontierMenuManager *menuManager, u32 entryID, u32 altTextEntryID, u32 index);
static u32 CalcMenuWidth(FrontierMenuManager *menuManager);
void SetupSingleColumnMenu(FrontierMenuManager *menuManager);
static void MenuSysTaskCallback(SysTask *task, void *data);
static void FreeManagerWithMenu(FrontierMenuManager *menuManager);
static void UpdateMenuAltText(FrontierMenuManager *menuManager);
static void PrintListMenuAltText(FrontierMenuManager *menuManager, u16 entryID, u32 printerDelay);
static void ShowSentence(FrontierScriptManager *scriptMan, u8 renderDelay, u16 sentenceType, u16 sentenceID, u16 word1, s16 word2, u8 canSpeedUp);
static void GetStringFromSentence(String *msgBuf, u16 sentenceType, u16 sentenceID, u16 word1, u16 word2);
static BOOL WaitForFinishedPrinting(FrontierScriptContext *ctx);
static void AddListMenuEntry(FrontierMenuManager *menuManager, u32 entryID, u32 altTextEntryID, u32 index);
static u32 CalcListMenuWidth(FrontierMenuManager *param0);
static void InitListMenuTemplate(FrontierMenuManager *menuManager);
static void SetListMenuItemAltColor(ListMenu *listMenu, u32 index, u8 yOffset);
static void ListMenuDummyCursorCallback(ListMenu *listMenu, u32 index, u8 onInit);
static void ListMenuSysTaskCallback(SysTask *task, void *data);
static void FreeManagerWithListMenu(FrontierMenuManager *menuManager, u8 playSound);
static void UpdateListMenuAltText(FrontierMenuManager *menuManager);

void FrontierShowMessage(FrontierScriptManager *scriptMan, const MessageLoader *msgLoader, u16 messageID, u8 canSpeedUp, FrontierMessageOptions *msgOptions);

void OpenMessageBox(FrontierScriptManager *scriptMan);

void GetMessage(FrontierScriptManager *scriptMan, const MessageLoader *msgLoader, u32 entryID);

void PrintMessage(FrontierScriptManager *scriptMan, enum Font font, int renderDelay, BOOL canSpeedUp, int autoScroll);

void Frontier_CloseMessage(FrontierScriptManager *scriptMan);

void ShowSentence(FrontierScriptManager *scriptMan, u8 renderDelay, u16 sentenceType, u16 sentenceID, u16 word1, s16 word2, u8 canSpeedUp);

void GetStringFromSentence(String *msgBuf, u16 sentenceType, u16 sentenceID, u16 word1, u16 word2);

void FrontierMenuManager_Init(FrontierScriptManager *scriptMan, FrontierMenuManager *menuManager, u8 anchorX, u8 anchorY, u8 initialCursorPos, u8 canExitWithB, u16 *selectedOptionPtr, StringTemplate *strTemplate, MessageLoader *msgLoader);

FrontierMenuManager *FrontierMenuManager_New(FrontierScriptManager *scriptMan, u8 anchorX, u8 anchorY, u8 initalCursorPos, u8 canExitWithB, u16 *selectedOptionPtr, StringTemplate *strTemplate, MessageLoader *msgLoader);

void FrontierMenuManager_AddMenuEntry(FrontierMenuManager *menuManager, u32 entryID, u32 altTextEntryID, u32 index);

void FrontierMenuManager_ShowMenu(FrontierMenuManager *menuManager);

void AddMenuEntry(FrontierMenuManager *menuManager, u32 entryID, u32 altTextEntryID, u32 index);

u32 CalcMenuWidth(FrontierMenuManager *menuManager);

void SetupSingleColumnMenu(FrontierMenuManager *menuManager)
{
    menuManager->menuTemplate.choices = menuManager->menuChoiceStrings;
    menuManager->menuTemplate.window = &menuManager->window;
    menuManager->menuTemplate.fontID = FONT_SYSTEM;
    menuManager->menuTemplate.xSize = 1;
    menuManager->menuTemplate.ySize = menuManager->optionCount;
    menuManager->menuTemplate.lineSpacing = 0;
    menuManager->menuTemplate.suppressCursor = FALSE;

    if (menuManager->optionCount >= 4) {
        menuManager->menuTemplate.loopAround = TRUE;
    } else {
        menuManager->menuTemplate.loopAround = FALSE;
    }
}

void MenuSysTaskCallback(SysTask *task, void *data);

void FreeManagerWithMenu(FrontierMenuManager *menuManager);

void UpdateMenuAltText(FrontierMenuManager *menuManager);

FrontierMenuManager *FrontierMenuManager_New2(FrontierScriptManager *scriptMan, u8 anchorX, u8 anchorY, u8 initialCursorPos, u8 canExitWithB, u16 *selectedOptionPtr, StringTemplate *strTemplate, MessageLoader *msgLoader);

void FrontierMenuManager_AddListMenuEntry(FrontierMenuManager *menuManager, u32 entry, u32 altTextEntryID, u32 index);

void FrontierMenuManager_ShowListMenu(FrontierMenuManager *menuManager);

void AddListMenuEntry(FrontierMenuManager *menuManager, u32 entryID, u32 altTextEntryID, u32 index);

u32 CalcListMenuWidth(FrontierMenuManager *param0);

void InitListMenuTemplate(FrontierMenuManager *menuManager);

void SetListMenuItemAltColor(ListMenu *listMenu, u32 index, u8 yOffset);

void ListMenuDummyCursorCallback(ListMenu *listMenu, u32 index, u8 onInit);

void ListMenuSysTaskCallback(SysTask *task, void *data);

void FreeManagerWithListMenu(FrontierMenuManager *menuManager, u8 playSound);

void PrintListMenuAltText(FrontierMenuManager *menuManager, u16 entryID, u32 printerDelay);

void UpdateListMenuAltText(FrontierMenuManager *menuManager);

void FrontierMenuManager_FreeListMenu(FrontierMenuManager *menuManager);

// clang-format off
extern const u8 sFrontierMovementDelayLengths[];

extern UnkStruct_ov104_022419A0 sFrontierMovementActions[];
// clang-format on

void FrontierObject_DoAnimation(SysTask *task, void *data);

void ov104_02232C80(UnkStruct_ov63_0222CCB8 *param0, UnkStruct_ov63_0222BEC0 *param1, int param2, int action);

void ov104_02232CE0(FrontierGraphics *param0, Pokemon *param1, enum HeapID heapID, int param3, int param4, int param5, int param6, int param7, int param8, u16 param9);

void ov104_02232E80(FrontierGraphics *param0, int param1);

extern const SpriteTemplate sMonSpriteTemplate;

extern const SpriteTemplate sItemSpriteTemplate;

void BattleFrontier_LoadMonSpriteData(FrontierGraphics *graphics);

void BattleFrontier_UnloadMonSpriteData(FrontierGraphics *graphics);

ManagedSprite *BattleFrontier_CreateMonSprite(FrontierGraphics *graphics, Pokemon *mon, int resourceID, int x, int y);

void BattleFrontier_DeleteMonSprite(FrontierGraphics *graphics, ManagedSprite *sprite, int resourceID);

void BattleFrontier_LoadItemSpriteData(FrontierGraphics *graphics);

void BattleFrontier_UnloadItemSpriteData(FrontierGraphics *graphics);

ManagedSprite *BattleFrontier_CreateItemSprite(FrontierGraphics *graphics, int x, int y);

void BattleFrontier_DeleteItemSprite(FrontierGraphics *graphics, ManagedSprite *sprite);

void BattleFrontier_PrintNormalTrainerMessage(FrontierScriptContext *ctx, u16 *args);

void BattleFrontier_PrintTrainerMessage(FrontierScriptContext *ctx, u16 *args, u32 bankID);

BOOL WaitForFinishedPrinting(FrontierScriptContext *ctx);

void ov104_0223319C(SysTask *param0, void *param1);

void ov104_022331E8(SysTask *param0, void *param1);

void FrontierMenuManager_SetHorizontalAnchor(FrontierMenuManager *menuManager, BOOL anchorRight);

void FrontierMenuManager_SetVerticalAnchor(FrontierMenuManager *menuManager, BOOL anchorBottom);
