#ifndef POKEPLATINUM_START_MENU_H
#define POKEPLATINUM_START_MENU_H

#include "field/field_system_decl.h"
#include "overlay005/sprite_resource_manager.h"

#include "bg_window.h"
#include "field_move_tasks.h"
#include "field_task.h"
#include "item_use_functions.h"
#include "menu.h"
#include "string_list.h"

#define MAX_START_MENU_OPTIONS 7

typedef struct StartMenu {
    Window primaryWindow;
    Window secondaryWindow;
    Menu *menu;
    StringList *menuOptions;
    u16 cursorPos;
    u16 state;
    u32 input;
    u8 options[MAX_START_MENU_OPTIONS];
    SpriteResourceManager spriteManager;
    ManagedSprite *sprites[MAX_START_MENU_OPTIONS + 1];
    u32 spriteCount;
    u32 hideOptionFlags;
    BOOL inUnionRoom;
    FieldTaskFunc callback;
    ItemUseContext itemUseCtx;
    FieldMoveContext fieldMoveContext;
    void *taskData;
    void *additionalTaskContext;
} StartMenu;

enum PlatStartMenuState {
    PLAT_START_MENU_STATE_INIT = 0,
    PLAT_START_MENU_STATE_SELECT,
    PLAT_START_MENU_STATE_APP_START,
    PLAT_START_MENU_STATE_APP_RUN,
    PLAT_START_MENU_STATE_SAVE,
    PLAT_START_MENU_STATE_SAVE_WAIT,
    PLAT_START_MENU_STATE_EVOLVE_INIT,
    PLAT_START_MENU_STATE_EVOLVE,
    PLAT_START_MENU_STATE_8,
    PLAT_START_MENU_STATE_9,
    PLAT_START_MENU_STATE_NEW_TASK,
    PLAT_START_MENU_STATE_EXIT_WITH_NEW_TASK,
    PLAT_START_MENU_STATE_REINIT,
    PLAT_START_MENU_STATE_END,
    PLAT_START_MENU_STATE_REINIT_WAIT_FOR_FADE,
    PLAT_START_MENU_STATE_SAVED,
};

enum MailUsageType {
    MAIL_GIVE_FROM_PARTY_MENU = 0,
    MAIL_GIVE_FROM_BAG,
    MAIL_READ_FROM_PARTY_MENU,
    MAIL_READ_FROM_BAG,
};

extern const u8 gAllSummaryScreenPages[];

BOOL FieldSystem_IsInValidLocation(FieldSystem *fieldSystem);
void StartMenu_Open(FieldSystem *fieldSystem);
void StartMenu_OpenUnionRoom(FieldSystem *fieldSystem);
void StartMenu_OpenColosseum(FieldSystem *fieldSystem);
void StartMenu_OpenFromScript(FieldSystem *fieldSystem);
void StartMenu_SetCallback(StartMenu *menu, void *callback);
BOOL StartMenu_ExitPartyMenu(FieldTask *fieldTask);
BOOL StartMenu_ExitTownMap(FieldTask *fieldTask);
BOOL StartMenu_FlyDestinationSelected(FieldTask *fieldTask);
BOOL StartMenu_ExitJournal(FieldTask *fieldTask);
void *StartMenu_BuildMailData(u16 itemID, u8 usageType, u8 partySlot);
BOOL StartMenu_ExitMail(FieldTask *fieldTask);
BOOL StartMenu_ExitPoffinCase(FieldTask *fieldTask);
BOOL StartMenu_ExitPalPad(FieldTask *fieldTask);
BOOL StartMenu_ExitVsRecorder(FieldTask *fieldTask);

#endif // POKEPLATINUM_START_MENU_H
