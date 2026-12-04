#include "global.h"
#include "overlay_42_unk_struct_ov44_02232031.h"
#include "overlay_80_unk_struct_ov104_0223_c634.h"
#include "overlay_80_frontier_anim.h"
#include "sys_task.h"
#include "constants/heap.h"
#include "font.h"
#include "frontier/frontier_script_manager.h"
#include "list_menu_items.h"
#include "list_menu.h"
#include "list_menu_2d.h"
#include "frontier/frontier_menu_manager.h"
#include "overlay_45_unk_struct_ov66_02234798.h"

struct BattleFrontier;
struct ListMenuCursor;
struct FrontierScriptContext;
struct FrontierScriptManager;
struct ListMenu;
struct ListMenu2D;
struct MsgData;
struct String;
struct MessageFormat;
struct SysTask;
struct SysTaskQueue;
struct UnkStruct_ov63_0222BB38_t;
struct UnkStruct_ov63_0222BEC0_t;
struct UnkStruct_ov42_022299C0;
void String_Delete(String *string);
typedef struct BattleFrontier BattleFrontier;
void FillWindowPixelBuffer(Window *window, u8 val);
u8 AddTextPrinterParameterized(Window *window, u32 fontID, const String *string, u32 xOffset, u32 yOffset, u32 renderDelay, PrinterCallback_t callback);
typedef struct ListMenuCursor ListMenuCursor;
typedef void (*CursorCallback)(ListMenu *menu, u32 index, u8 onInit);
typedef void (*PrintCallback)(ListMenu *menu, u32 index, u8 yOffset);
void ListMenuGetCurrentItemArrayId(ListMenu *menu, u16 *outPos);
void ov80_0222EE14(FrontierMenuManager *menuManager, u16 entryID, u32 printerDelay);
void ov80_0222EDA0(FrontierMenuManager *menuManager, s32 playSound);
typedef struct UnkStruct_ov63_0222BB38_t UnkStruct_ov63_0222BB38;
typedef struct {
    const UnkStruct_ov63_0222BEC0 *unk_00;
    UnkStruct_ov63_0222BB38 *unk_04;
    u16 unk_08;
    u16 unk_0A;
    u16 unk_0C;
    u16 unk_0E;
    u16 unk_10;
    u8 unk_12;
    u8 unk_13;
} UnkStruct_ov63_0222CE44;
void ov80_0222EFD0(UnkStruct_ov44_02232031 *param0, UnkStruct_ov63_0222BEC0 *param1, int param2, int action);
s32 ov42_02228188(const UnkStruct_ov63_0222BEC0 *param0, int param1);
void ov42_02229200(UnkStruct_ov63_0222CE44 *param0, u16 param1);
void ov42_022299C0(struct UnkStruct_ov42_022299C0 *param0, UnkStruct_ov44_02232031 *param1);
void Heap_Free(void *ptr);
void SysTask_Destroy(SysTask *task);
extern const u8 ov80_0223BD44[7];

void ov80_0222EE14(FrontierMenuManager *menuManager, u16 entryID, u32 printerDelay);
void ov80_0222EE7C(FrontierMenuManager *menuManager);
void ov80_0222EEAC(FrontierMenuManager *menuManager);
void ov80_0222EEC8(SysTask *task, void *data);

UnkStruct_ov44_02232914 ov42_022282DC(const UnkStruct_ov63_0222BEC0 *param0);
UnkStruct_ov44_02232914 ov42_022282E8(const UnkStruct_ov63_0222BEC0 *param0);
typedef struct {
    u16 unk_00;
    u16 unk_02;
} UnkStruct_ov104_022419A0;
extern UnkStruct_ov104_022419A0 _0223DC20[32];

void ov80_0222EE14(FrontierMenuManager *menuManager, u16 entryID, u32 printerDelay) {
    String *fmtStr = String_New(80, menuManager->scriptMan->heapID);
    String *displayStr = String_New(80, menuManager->scriptMan->heapID);

    FillWindowPixelBuffer(menuManager->parent, 15);

    ReadMsgDataIntoString(menuManager->msgLoader, entryID, fmtStr);
    StringExpandPlaceholders(menuManager->strTemplate, displayStr, fmtStr);

    AddTextPrinterParameterized(menuManager->parent, FONT_MESSAGE, displayStr, 0, 0, printerDelay, 0L);

    String_Delete(fmtStr);
    String_Delete(displayStr);
}

void ov80_0222EE7C(FrontierMenuManager *menuManager) {
    ListMenuGetCurrentItemArrayId(menuManager->listMenu, &menuManager->listMenuAltTextIndex);

    if (menuManager->choicesAltTextEntryIDs[menuManager->listMenuAltTextIndex] != 0xFF) {
        ov80_0222EE14(menuManager, menuManager->choicesAltTextEntryIDs[menuManager->listMenuAltTextIndex], 0);
    }
}

void ov80_0222EEAC(FrontierMenuManager *menuManager) {
    if (menuManager == 0L) {
        return;
    }

    *menuManager->selectedOptionPtr = -2;
    ov80_0222EDA0(menuManager, 0);
}

void ov80_0222EEC8(SysTask *task, void *data) {
    FrontierAnimData *animData = data;
    UnkStruct_ov44_02232031 v1;
    u16 action = animData->animCmd->action;
    u16 count = animData->animCmd->count;

    switch (animData->state) {
    case 0:
        if (action == 0xFD13) {
            animData->state = 2;
            break;
        }
    case 1:
        if (ov42_02228188(animData->frontierObj->unk_00, 5) == 0) {
            if (action >= 32 && action <= 38) {
                animData->delay++;

                if (animData->delay >= ov80_0223BD44[action - 32]) {
                    animData->delay = 0;
                    animData->animCmd++;
                }
                break;
            } else if (action >= 39 && action < 41) {
                switch (action) {
                case 39:
                    ov42_02229200(animData->frontierObj->sprite, 1);
                    break;
                case 40:
                    ov42_02229200(animData->frontierObj->sprite, 0);
                    break;
                default:
                    ((0) ? (void)0 : GF_AssertFail());
                    break;
                }

                animData->animCmd++;
                break;
            }

            ov80_0222EFD0(&v1, animData->frontierObj->unk_00, animData->localID, action);
            ov42_022299C0(animData->unk_10, &v1);

            animData->elapsed++;

            if (animData->elapsed >= count) {
                animData->elapsed = 0;
                animData->animCmd++;
            }

            animData->state = 0;
        }
        break;
    case 2:
        if (ov42_02228188(animData->frontierObj->unk_00, 5) == 0) {
            (*animData->totalMovementCount)--;
            animData->frontierObj->movementTask = 0L;
            Heap_Free(animData);
            SysTask_Destroy(task);
            return;
        }
        break;
    }
}

void ov80_0222EFD0(UnkStruct_ov44_02232031 *param0, UnkStruct_ov63_0222BEC0 *param1, int param2, int action) {
    param0->unk7 = param2;
    param0->unk6 = _0223DC20[action].unk_02;
    param0->unk4 = _0223DC20[action].unk_00;

    if ((param0->unk4 == 2) || (param0->unk4 == 3) || (param0->unk4 == 6)) {
        param0->unk0 = ov42_022282E8(param1);
    } else {
        param0->unk0 = ov42_022282DC(param1);
    }
}
