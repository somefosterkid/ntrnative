#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "font.h"
#include "overlay_42.h"
#include "palette.h"
#include "pm_string.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "sys_task_api.h"
#include "msgdata.h"
#include "list_menu_items.h"
#include "list_menu.h"
#include "frontier/frontier_menu_manager.h"
#include "frontier_graphics.h"
#include "frontier/frontier_script_manager.h"

struct BattleFrontier;
struct ColoredArrow;
struct FrontierGraphics;
struct FrontierParticleSystem;
struct FrontierScriptContext;
struct FrontierScriptManager;
struct G3DPipelineBuffers;
struct ListMenu;
struct Menu;
struct MsgData;
struct MessageFormat;
struct UnkStruct_ov63_0222BCE8_t;
struct UnkStruct_ov63_0222BE18_t;
struct UnkStruct_ov63_0222D1C0_t;
struct UnkStruct_ov42_022299C0;
struct UnkStruct_ov63_0222D848_t;
typedef struct BattleFrontier BattleFrontier;
typedef struct ColoredArrow ColoredArrow;
typedef void (*CursorCallback)(ListMenu *menu, u32 index, u8 onInit);
typedef void (*PrintCallback)(ListMenu *menu, u32 index, u8 yOffset);
ListMenu *ListMenuInit(const ListMenuTemplate *template, u16 startListPos, u16 startCursorPos, enum HeapID heapID);
typedef struct MenuTemplate {
    ListMenuItem *choices;
    Window *window;
    u8 fontID;
    u8 xSize;
    u8 ySize;
    u8 lineSpacing : 4;
    u8 suppressCursor : 2;
    u8 loopAround : 2;
} MenuTemplate;
typedef struct Menu Menu;
typedef struct UnkStruct_ov63_0222BCE8_t UnkStruct_ov63_0222BCE8;
typedef struct UnkStruct_ov63_0222BE18_t UnkStruct_ov63_0222BE18;
typedef struct UnkStruct_ov63_0222D1C0_t UnkStruct_ov63_0222D1C0;
typedef struct UnkStruct_ov63_0222D848_t UnkStruct_ov63_0222D848;
typedef struct FrontierParticleSystem FrontierParticleSystem;
typedef struct G3DPipelineBuffers G3DPipelineBuffers;
void DrawFrameAndWindow1(Window *window, u8 skipTransfer, u16 tile, u8 palette);
u32 ov80_0222EB14(FrontierMenuManager *param0);
void ov80_0222EB54(FrontierMenuManager *menuManager);
void ov80_0222EC90(SysTask *task, void *data);
void ov80_0222EE7C(FrontierMenuManager *menuManager);

void ov80_0222E948(FrontierMenuManager *menuManager);
void ov80_0222EA74(FrontierMenuManager *menuManager, u32 entryID, u32 altTextEntryID, u32 index);

void ov80_0222E948(FrontierMenuManager *menuManager) {
    FrontierGraphics *graphics = FrontierSystem_GetFrontierMap(menuManager->scriptMan);

    u32 menuWidth = ov80_0222EB14(menuManager);
    if (menuWidth % 8 == 0) {
        menuWidth /= 8;
    } else {
        menuWidth = menuWidth / 8 + 1;
    }

    if (menuManager->anchorRight) {
        menuManager->anchorX -= menuWidth;
    }

    if (menuManager->optionCount > 8) {
        if (menuManager->anchorBottom) {
            menuManager->anchorY -= 8 * 2;
        }
        AddWindowParameterized(graphics->bgConfig, &menuManager->window, 1, menuManager->anchorX, menuManager->anchorY, menuWidth, 8 * 2, 14, 1);
    } else {
        if (menuManager->anchorBottom) {
            menuManager->anchorY -= menuManager->optionCount * 2;
        }
        AddWindowParameterized(graphics->bgConfig, &menuManager->window, 1, menuManager->anchorX, menuManager->anchorY, menuWidth, menuManager->optionCount * 2, 14, 1);
    }
    DrawFrameAndWindow1(&menuManager->window, 1, 985, 12);
    ov80_0222EB54(menuManager);
    menuManager->listMenu = ListMenuInit(&menuManager->listMenuTemplate, 0, menuManager->initialCursorPos, (enum HeapID)(u8)menuManager->scriptMan->heapID);
    ov80_0222EE7C(menuManager);
    menuManager->sysTask = SysTask_CreateOnMainQueue(ov80_0222EC90, menuManager, 0);
}

void ov80_0222EA74(FrontierMenuManager *menuManager, u32 entryID, u32 altTextEntryID, u32 index) {
    String *fmtStr = String_New(80, menuManager->scriptMan->heapID);

    ReadMsgDataIntoString(menuManager->msgLoader, entryID, fmtStr);
    StringExpandPlaceholders(menuManager->strTemplate, menuManager->choiceStringBuffers[menuManager->optionCount], fmtStr);
    menuManager->listMenuChoiceStrings[menuManager->optionCount].text = menuManager->choiceStringBuffers[menuManager->optionCount];

    String_Delete(fmtStr);

    if (index == 0xFA) {
        menuManager->listMenuChoiceStrings[menuManager->optionCount].value = -3;
    } else {
        menuManager->listMenuChoiceStrings[menuManager->optionCount].value = index;
    }

    menuManager->choicesAltTextEntryIDs[menuManager->optionCount] = altTextEntryID;
    menuManager->optionCount++;
}
