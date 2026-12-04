#include "global.h"

#include "filesystem.h"
#include "frontier/frontier_system.h"
#include "msgdata.h"
#include "frontier/frontier_script_context.h"
#include "frontier/frontier_script_manager.h"
#include "constants/heap.h"
#include "bg_window.h"
#include "heap.h"
#include "pm_string.h"
#include "sprite.h"
#include "sys_task.h"
#include "unk_0200A090.h"

struct FrontierScriptManager;
void FrontierSystem_deadstripped_0222AA3C(struct FrontierScriptManager *unused0, u16 unused1, u32 *unused2, void *unused3);

struct BattleFrontier;
struct FrontierMenuManager;
struct FrontierScriptContext;
struct FrontierScriptManager;
struct Menu;
struct MsgData;
struct MessageFormat;
typedef struct BattleFrontier BattleFrontier;
UnkStruct_ov104_0222E8C8 *ov80_0222AAD8(FrontierScriptManager *param0, enum HeapID heapID);
u32 FrontierScriptContext_ReadWord(FrontierScriptContext *ctx);
FrontierGraphics *sub_0209680C(BattleFrontier *frontier);
typedef struct ChooseStarterRotation {
    fx32 verticalOffset;
    fx32 verticalOffsetMultiplier;
    int frameCountMax;
    int frameCount;
} ChooseStarterRotation;
typedef struct ChooseStarterCursor {
    Sprite *sprite;
    SpriteResource *resources[6];
    VecFx32 position;
    SysTask *movementTask;
    ChooseStarterRotation starterRotation;
} ChooseStarterCursor;
UnkStruct_ov104_0222E8C8 *ov80_0222AAD8(FrontierScriptManager *param0, enum HeapID heapID);
void ov80_0222AAF8(FrontierScriptManager *param0, UnkStruct_ov104_0222E8C8 *param1);
void ov80_0222AB14(FrontierScriptContext *ctx, int offsetID);
u16 *ov80_0222AB2C(FrontierScriptManager *param0, int param1);

void FrontierSystem_deadstripped_0222AA3C(struct FrontierScriptManager *unused0, u16 unused1, u32 *unused2, void *unused3) {
}

s32 ov80_0222ACA0(s32, s32);

void ov80_0222AA40(void **arg0, MsgData **arg1, s32 arg2, enum HeapID arg3);

void ov80_0222AA40(void **arg0, MsgData **arg1, s32 arg2, enum HeapID heapID) {
    s32 file_id;
    s32 fileId;

    file_id = ov80_0222ACA0(arg2, 1);
    fileId = ov80_0222ACA0(arg2, 2);
    *arg0 = AllocAndReadWholeNarcMemberByIdPair(NARC_a_1_8_2, file_id, heapID);
    *arg1 = NewMsgDataFromNarc(MSGDATA_LOAD_LAZY, NARC_msgdata_msg, fileId, heapID);
}

void ov80_0222AA7C(FrontierScriptManager *scriptMan, u16 arg1, enum HeapID heapID) {
    MsgData *msgData;
    s32 fileId;
    s32 v1;
    s32 i;

    v1 = ov80_0222ACA0(scriptMan->scene, 2);
    fileId = ov80_0222ACA0(arg1, 2);
    if (v1 != fileId) {
        msgData = NewMsgDataFromNarc(MSGDATA_LOAD_LAZY, NARC_msgdata_msg, fileId, heapID);
        for (i = 0; i < 8; i++) {
            FrontierScriptContext *ctx = scriptMan->ctx[i];
            if ((ctx != NULL) && (ctx->msgLoader == scriptMan->msgLoader)) {
                ctx->msgLoader = msgData;
            }
        }
        DestroyMsgData(scriptMan->msgLoader);
        scriptMan->msgLoader = msgData;
    }
}

UnkStruct_ov104_0222E8C8 *ov80_0222AAD8(FrontierScriptManager *param0, enum HeapID heapID) {
    UnkStruct_ov104_0222E8C8 *v0 = Heap_Alloc(heapID, sizeof(UnkStruct_ov104_0222E8C8));
    *v0 = param0->unk_24;

    return v0;
}

void ov80_0222AAF8(FrontierScriptManager *param0, UnkStruct_ov104_0222E8C8 *param1) {
    param0->unk_24 = *param1;
    Heap_Free(param1);
}

void ov80_0222AB14(FrontierScriptContext *ctx, int offsetID) {
    ctx->scriptPtr += offsetID * 4;
    s32 offset = FrontierScriptContext_ReadWord(ctx);
    ctx->scriptPtr += offset;
}

u16 *ov80_0222AB2C(FrontierScriptManager *param0, int param1) {
    return &param0->unk_24.unk_00[param1];
}

FrontierGraphics *FrontierSystem_GetFrontierMap(FrontierScriptManager *system) {
    return sub_0209680C(system->frontier);
}
