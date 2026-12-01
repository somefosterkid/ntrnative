#include "global.h"

#include "frontier_launch.h"
#include "constants/heap.h"
#include "filesystem_files_def.h"
#include "frontier/frontier_script_manager.h"
#include "sprite_system.h"
#include "frontier/frontier_menu_manager.h"
#include "overlay_45_unk_struct_ov66_02234798.h"
#include "frontier_graphics.h"

struct BattleFrontier;

struct BgConfig;

struct FrontierMenuManager;

struct FrontierParticleSystem;

struct FrontierScriptContext;

struct FrontierScriptManager;

struct G3DPipelineBuffers;

struct ManagedSprite;

struct ListMenu2D;

struct MsgData;

struct PaletteData;

struct SpriteManager;

struct SpriteSystem;

struct String;

struct MessageFormat;

struct SysTask;

struct SysTaskQueue;

struct UnkStruct_ov63_0222AE60_t;

struct UnkStruct_ov63_0222BB38_t;

struct UnkStruct_ov63_0222BCE8_t;

struct UnkStruct_ov63_0222BE18_t;

struct UnkStruct_ov63_0222BEC0_t;

struct UnkStruct_ov63_0222D1C0_t;

struct UnkStruct_ov63_0222D77C_t;

struct UnkStruct_ov63_0222D848_t;

typedef struct BattleFrontier BattleFrontier;

NARC *NARC_New(enum NarcId narcID, enum HeapID heapID);

void NARC_Delete(NARC *narc);

typedef struct ListMenu2D ListMenu2D;

enum TaskState {
    TASK_STATE_ACTIVE = 0,
    TASK_STATE_INACTIVE,
};

u16 FrontierScript_ReadVar(FrontierScriptContext *ctx);

typedef struct UnkStruct_ov63_0222BE18_t UnkStruct_ov63_0222BE18;

typedef struct UnkStruct_ov63_0222AE60_t UnkStruct_ov63_0222AE60;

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

typedef struct {
    UnkStruct_ov63_0222AE60 *unk_00;
    UnkStruct_ov63_0222CE44 *unk_04;
    u16 unk_08;
    u8 unk_0A;
    u8 unk_0B;
} UnkStruct_ov63_0222CD2C;

typedef struct UnkStruct_ov63_0222D77C_t UnkStruct_ov63_0222D77C;

typedef struct UnkStruct_ov63_0222BCE8_t UnkStruct_ov63_0222BCE8;

typedef struct {
    s16 unk_00;
    s16 unk_02;
} UnkStruct_ov63_0222D160;

typedef struct UnkStruct_ov63_0222D1C0_t UnkStruct_ov63_0222D1C0;

typedef struct UnkStruct_ov63_0222D848_t UnkStruct_ov63_0222D848;

typedef struct FrontierParticleSystem FrontierParticleSystem;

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

typedef struct {
    ManagedSprite *unk_00[8];
    u16 unk_20[8];
    u32 unk_30;
    u16 unk_34[8];
} UnkStruct_ov104_0223D3B0_1;

typedef struct G3DPipelineBuffers G3DPipelineBuffers;

void ov80_0223962C(FrontierGraphics *param0, u16 param1);

u32 FrontierScriptContext_ReadWord(FrontierScriptContext *ctx);

void ov80_02239AF8(SpriteSystem *param0, SpriteManager *param1, NARC *param2, PaletteData *param3, u16 param4);


BOOL FrtCmd_042(FrontierScriptContext *ctx);

BOOL FrtCmd_042(FrontierScriptContext *ctx) {
    FrontierScriptManager *v0 = ctx->frontierSystem;
    FrontierGraphics *v1 = sub_0209680C(v0->frontier);
    const u8 *currScriptPtr;
    s32 offset = FrontierScriptContext_ReadWord(ctx);
    u16 v4;
    NARC *narc;

    currScriptPtr = ctx->scriptPtr;
    ctx->scriptPtr = (u8 *)(ctx->scriptPtr + offset);
    narc = NARC_New((enum NarcId)184, v0->heapID);

    while (TRUE) {
        v4 = FrontierScript_ReadVar(ctx);

        if (v4 == 0xFD13) {
            break;
        }

        ov80_02239AF8(v1->spriteSystem, v1->spriteMan, narc, v1->plttData, v4);
        ov80_0223962C(v1, v4);
    }

    NARC_Delete(narc);
    ctx->scriptPtr = currScriptPtr;

    return FALSE;
}
