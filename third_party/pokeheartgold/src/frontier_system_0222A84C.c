#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "heap.h"
#include "pm_string.h"
#include "message_format.h"
#include "msgdata.h"
#include "frontier/frontier_script_context.h"
#include "frontier/frontier_script_manager.h"

struct BattleFrontier;
typedef struct BattleFrontier BattleFrontier;
void FrontierSystem_deadstripped_0222AA3C(FrontierScriptManager *scriptMan, u16 scene, u32 *null1, void *null2);
void ov80_0222AA40(u8 **script, MsgData **msgLoader, int scene, enum HeapID heapID);
void ov80_02239C54(BattleFrontier *param0);
void ov80_0222AA0C(FrontierScriptManager *scriptMan, FrontierScriptContext *ctx);
extern const FrontierScrCmdFunc gFrontierCommandTable[];
extern const u32 ov80_0223B9CC;
BOOL ov80_0222A9DC(FrontierScriptManager *scriptMan, FrontierScriptContext *ctx);
void ov80_0222AB14(FrontierScriptContext *ctx, int offsetID);

FrontierScriptManager *FrontierSystem_Create(BattleFrontier *frontier, enum HeapID heapID, int scene);
BOOL FrontierSystem_Main(FrontierScriptManager *scriptMan);
void ov80_0222A920(FrontierScriptManager *scriptMan);
void FrontierSystem_AddTask(FrontierScriptManager *scriptMan, int scene, int offsetID);

FrontierScriptManager *FrontierSystem_Create(BattleFrontier *frontier, enum HeapID heapID, int scene) {
    FrontierScriptManager *scriptMan = Heap_Alloc(heapID, sizeof(FrontierScriptManager));
    MI_CpuClear8(scriptMan, sizeof(FrontierScriptManager));

    scriptMan->frontier = frontier;
    scriptMan->heapID = heapID;
    scriptMan->scene = scene;

    ov80_0222AA40(&scriptMan->script, &scriptMan->msgLoader, scene, heapID);

    scriptMan->strTemplate = MessageFormat_New_Custom(8, 64, heapID);
    scriptMan->string = String_New(1024, heapID);
    scriptMan->fmtString = String_New(1024, heapID);

    FrontierSystem_deadstripped_0222AA3C(scriptMan, scene, 0L, 0L);

    return scriptMan;
}

BOOL FrontierSystem_Main(FrontierScriptManager *scriptMan) {
    if (scriptMan->numSetContexts == 0) {
        return 1;
    }

    if (scriptMan->unk_38 == 0) {
        for (int i = 0; i < ((int)(sizeof(scriptMan->ctx) / sizeof(*(scriptMan->ctx)))); i++) {
            FrontierScriptContext *ctx = scriptMan->ctx[i];

            if (ctx != 0L) {
                if (!FrontierScriptContext_Run(ctx)) {
                    ov80_0222AA0C(scriptMan, ctx);
                    scriptMan->ctx[i] = 0L;
                    scriptMan->numSetContexts--;
                }
            }
        }

        ov80_02239C54(scriptMan->frontier);
    }

    return scriptMan->numSetContexts == 0;
}

void ov80_0222A920(FrontierScriptManager *scriptMan) {
    ((scriptMan->numSetContexts == 0) ? (void)0 : GF_AssertFail());

    MessageFormat_Delete(scriptMan->strTemplate);
    String_Delete(scriptMan->string);
    String_Delete(scriptMan->fmtString);
    Heap_Free(scriptMan->script);
    DestroyMsgData(scriptMan->msgLoader);

    Heap_Free(scriptMan);
}

void FrontierSystem_AddTask(FrontierScriptManager *scriptMan, int scene, int offsetID) {
    FrontierScriptContext *ctx = Heap_Alloc(scriptMan->heapID, sizeof(FrontierScriptContext));
    MI_CpuClear8(ctx, sizeof(FrontierScriptContext));

    FrontierScriptContext_Init(ctx, gFrontierCommandTable, ov80_0223B9CC);

    ctx->frontierSystem = scriptMan;

    if (scene == 0xffff || scriptMan->scene == scene) {
        ctx->scripts = scriptMan->script;
        ctx->msgLoader = scriptMan->msgLoader;
    } else {
        ov80_0222AA40(&ctx->scripts, &ctx->msgLoader, scene, scriptMan->heapID);
    }

    FrontierScriptContext_Start(ctx, ctx->scripts);
    ov80_0222AB14(ctx, offsetID);
    ov80_0222A9DC(scriptMan, ctx);
}
