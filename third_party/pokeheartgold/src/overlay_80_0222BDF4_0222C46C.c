#include "global.h"
#include "frontier_graphics.h"
#include "constants/heap.h"
#include "bg_window.h"
#include "overlay_42.h"
#include "palette.h"
#include "pm_string.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "frontier/frontier_script_manager.h"

s32 ov80_0222EEAC(void *);

s32 FrtCmd_030(void **arg0);

struct BattleFrontier;
struct FrontierMenuManager;
struct FrontierParticleSystem;
struct FrontierScriptContext;
struct FrontierScriptManager;
struct G3DPipelineBuffers;
struct Menu;
struct MsgData;
struct MessageFormat;
struct UnkStruct_ov63_0222BCE8_t;
struct UnkStruct_ov63_0222BE18_t;
struct UnkStruct_ov63_0222D1C0_t;
struct UnkStruct_ov42_022299C0;
struct UnkStruct_ov63_0222D848_t;
typedef struct BattleFrontier BattleFrontier;
typedef struct Menu Menu;
Menu *CreateYesNoMenu(BgConfig *bgConfig, const WindowTemplate *winTemplate, u16 borderTileStart, u8 borderPalette, u8 cursorStart, u32 heapID);
typedef struct FrontierMenuManager FrontierMenuManager;
typedef struct UnkStruct_ov63_0222BE18_t UnkStruct_ov63_0222BE18;
typedef struct UnkStruct_ov63_0222BCE8_t UnkStruct_ov63_0222BCE8;
typedef struct UnkStruct_ov63_0222D1C0_t UnkStruct_ov63_0222D1C0;
typedef struct UnkStruct_ov63_0222D848_t UnkStruct_ov63_0222D848;
typedef struct FrontierParticleSystem FrontierParticleSystem;
typedef struct G3DPipelineBuffers G3DPipelineBuffers;
void FrontierScriptContext_Pause(FrontierScriptContext *ctx, FrontierShouldResumeScriptFunc shouldResume);
u16 FrontierScriptContext_ReadHalfWord(FrontierScriptContext *ctx);
BOOL ov80_0222C4D0(FrontierScriptContext *ctx);
extern const WindowTemplate ov80_0223B9D0;
BOOL FrtCmd_031(FrontierScriptContext *ctx);

s32 FrtCmd_030(void **arg0) {
#if defined(SDK_PORT) || defined(NONMATCHING)
    ov80_0222EEAC(((FrontierScriptManager *)(*arg0))->menuMan);
#else
    ov80_0222EEAC(*(void **)((u8 *)(*arg0) + 0x60));
#endif
    return 1;
}

BOOL FrtCmd_031(FrontierScriptContext *ctx) {
    FrontierScriptManager *scriptMan = ctx->frontierSystem;
    FrontierGraphics *graphics = FrontierSystem_GetFrontierMap(scriptMan);
    u16 destVarID = FrontierScriptContext_ReadHalfWord(ctx);
    u8 cursorStart = (*(ctx->scriptPtr++));

    scriptMan->menu = CreateYesNoMenu(graphics->bgConfig, &ov80_0223B9D0, ((1024 - ((6 * 3) + ((2 * 2) * 3))) - (3 * 3)), 12, cursorStart, scriptMan->heapID);
    ctx->data[0] = destVarID;
    FrontierScriptContext_Pause(ctx, ov80_0222C4D0);
    return 1;
}
