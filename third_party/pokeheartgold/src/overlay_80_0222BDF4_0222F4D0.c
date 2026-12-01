#include "global.h"

#include "render_text.h"
#include "text.h"
#include "constants/heap.h"
#include "bg_window.h"
#include "font.h"
#include "pm_string.h"
#include "sys_task.h"
#include "sys_task_api.h"
#include "list_menu.h"
#include "frontier/frontier_script_context.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_menu_manager.h"

s32 ov80_0222F4D0(void **arg0);

struct BattleFrontier;
struct ColoredArrow;
struct FrontierScriptContext;
struct FrontierScriptManager;
struct ListMenu;
struct Menu;
struct MsgData;
struct MessageFormat;
typedef struct {
    SysTask *unk_00;
    s16 unk_04;
    s16 unk_06;
    s8 unk_08;
    s8 unk_09;
    s8 unk_0A;
    u8 unk_0B;
} UnkStruct_ov104_0223319C;
typedef struct {
    SysTask *unk_00;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07;
    s16 unk_08;
    s8 unk_0A;
    u8 unk_0B;
} UnkStruct_ov104_022331E8;
typedef struct BattleFrontier BattleFrontier;
typedef struct ColoredArrow ColoredArrow;
typedef void (*CursorCallback)(ListMenu *menu, u32 index, u8 onInit);
typedef void (*PrintCallback)(ListMenu *menu, u32 index, u8 yOffset);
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
void ov80_0222F4F0(SysTask *param0, void *param1);
void ov80_0222F53C(SysTask *param0, void *param1);
void ov80_0222F5D0(FrontierMenuManager *menuManager, BOOL anchorRight);
void ov80_0222F5EC(FrontierMenuManager *menuManager, BOOL anchorBottom);

s32 ov80_0222F4D0(void **arg0) {
#if defined(SDK_PORT) || defined(NONMATCHING)
    if (TextPrinterCheckActive(((FrontierScriptManager *)(*arg0))->printerID) == 0) {
#else
    if (TextPrinterCheckActive(*(u8 *)((u8 *)(*arg0) + 0x50)) == 0) {
#endif
        TextFlags_SetCanTouchSpeedUpPrint(0);
        return 1;
    }
    return 0;
}

void ov80_0222F4F0(SysTask *param0, void *param1) {
    UnkStruct_ov104_0223319C *v0 = param1;

    v0->unk_08++;

    if (v0->unk_08 > v0->unk_09) {
        v0->unk_08 = 0;
        v0->unk_0A--;

        if (v0->unk_0A < 0) {
            SysTask_Destroy(param0);
            MI_CpuClear8(v0, sizeof(UnkStruct_ov104_0223319C));
            return;
        }

        v0->unk_04 = -v0->unk_04;
        v0->unk_06 = -v0->unk_06;
    }
}

void ov80_0222F53C(SysTask *param0, void *param1) {
    UnkStruct_ov104_022331E8 *v0 = param1;

    if (v0->unk_08 <= 0) {
        if (v0->unk_0A == 1) {
            G2_SetWnd0InsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3, 1);
            G2_SetWndOutsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, 1);
            G2_SetWnd0Position(v0->unk_04, v0->unk_05, v0->unk_06, v0->unk_07);
            GX_SetVisibleWnd(GX_WNDMASK_W0);
        } else {
            GX_SetVisibleWnd(GX_WNDMASK_NONE);
        }

        SysTask_Destroy(param0);
        MI_CpuClear8(v0, sizeof(UnkStruct_ov104_022331E8));
        return;
    } else {
        v0->unk_08--;
    }
}

void ov80_0222F5D0(FrontierMenuManager *menuManager, BOOL anchorRight) {
    menuManager->anchorRight = anchorRight;
}

void ov80_0222F5EC(FrontierMenuManager *menuManager, BOOL anchorBottom) {
    menuManager->anchorBottom = anchorBottom;
}
