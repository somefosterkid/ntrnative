#include "global.h"
#include "overlay_80_frontier_anim.h"
#include "overlay_80_unk_struct_ov104_0223_c634.h"
#include "sys_task.h"
#include "constants/heap.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_menu_manager.h"

struct BattleFrontier;

struct BgConfig;


struct FrontierMenuManager;

struct FrontierScriptContext;

struct FrontierScriptManager;

struct ListMenu2D;

struct MsgData;

struct String;

struct MessageFormat;

struct UnkStruct_ov63_0222D77C_t;

struct Window;

typedef struct BattleFrontier BattleFrontier;

typedef struct ListMenu2D ListMenu2D;

typedef struct UnkStruct_ov63_0222D77C_t UnkStruct_ov63_0222D77C;

void FrontierScriptContext_Pause(FrontierScriptContext *ctx, FrontierShouldResumeScriptFunc shouldResume);


extern void ov80_0222E5B0(FrontierMenuManager *menuManager);

extern BOOL ov80_0222C33C(FrontierScriptContext *ctx);

void ov80_0222C7B0(s16 localID, UnkStruct_ov104_0223C634 *object, const FrontierAnimCmd *animCmd, UnkStruct_ov63_0222D77C *param3, u8 *movementCount, enum HeapID heapID);

BOOL FrtCmd_025(FrontierScriptContext *ctx);

BOOL FrtCmd_025(FrontierScriptContext *ctx) {
    FrontierScriptManager *scriptMan = ctx->frontierSystem;

    ov80_0222E5B0(scriptMan->menuMan);
    FrontierScriptContext_Pause(ctx, ov80_0222C33C);

    return TRUE;
}
