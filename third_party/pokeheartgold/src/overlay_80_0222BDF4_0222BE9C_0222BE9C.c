#include "global.h"
#include "overlay_80_frontier_anim.h"
#include "overlay_80_unk_struct_ov104_0223_c634.h"
#include "constants/heap.h"
#include "bg_window.h"
#include "pm_string.h"
#include "msgdata.h"
#include "frontier/frontier_script_context.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_menu_manager.h"

struct BattleFrontier;


struct FrontierMenuManager;

struct FrontierScriptContext;

struct FrontierScriptManager;

struct ListMenu2D;

struct MsgData;

struct String;

struct MessageFormat;

struct SysTask;

struct SysTaskQueue;

struct UnkStruct_ov63_0222D77C_t;

struct Window;

typedef struct BattleFrontier BattleFrontier;

typedef struct ListMenu2D ListMenu2D;

u16 *ov80_0222BE24(FrontierScriptContext *ctx, u16 varID);

typedef struct UnkStruct_ov63_0222D77C_t UnkStruct_ov63_0222D77C;


void ov80_0222C7B0(s16 localID, UnkStruct_ov104_0223C634 *object, const FrontierAnimCmd *animCmd, UnkStruct_ov63_0222D77C *param3, u8 *movementCount, enum HeapID heapID);

u16 ov80_0222BE9C(FrontierScriptContext *ctx, u16 varID);

u16 ov80_0222BE9C(FrontierScriptContext *ctx, u16 varID) {
    u16 *var = ov80_0222BE24(ctx, varID);

    if (var == NULL) {
        return varID;
    }

    return *var;
}
