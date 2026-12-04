#include "global.h"
#include "frontier_graphics.h"

#include "frontier_launch.h"

#include "constants/heap.h"

#include "bag_cursor.h"
#include "bg_window.h"
#include "options.h"
#include "overlay_42.h"
#include "palette.h"
#include "party.h"
#include "pm_string.h"
#include "pokemon_types_def.h"
#include "save.h"
#include "seal_case.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "overlay_80_field_frontier_dto.h"
#include "frontier/frontier_script_manager.h"

struct BattleFrontier;
struct FrontierMenuManager;
struct FrontierParticleSystem;
struct FrontierScriptContext;
struct FrontierScriptManager;
struct G3DPipelineBuffers;
struct JournalEntry;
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
typedef struct FrontierMenuManager FrontierMenuManager;
u16 FrontierScript_ReadVar(FrontierScriptContext *ctx);
typedef struct UnkStruct_ov63_0222BE18_t UnkStruct_ov63_0222BE18;
typedef struct UnkStruct_ov63_0222BCE8_t UnkStruct_ov63_0222BCE8;
typedef struct UnkStruct_ov63_0222D1C0_t UnkStruct_ov63_0222D1C0;
typedef struct UnkStruct_ov63_0222D848_t UnkStruct_ov63_0222D848;
typedef struct FrontierParticleSystem FrontierParticleSystem;
typedef struct G3DPipelineBuffers G3DPipelineBuffers;
typedef struct JournalEntry JournalEntry;
u16 FrontierScriptContext_ReadHalfWord(FrontierScriptContext *ctx);
void ov80_0222F030(FrontierGraphics *param0, Pokemon *param1, enum HeapID heapID, int param3, int param4, int param5, int param6, int param7, int param8, u16 param9);

BOOL FrtCmd_069(FrontierScriptContext *ctx);

BOOL FrtCmd_069(FrontierScriptContext *ctx) {
    Party *party;
    Pokemon *mon;
    FieldFrontierDTO *fieldData;
    FrontierGraphics *v3 = FrontierSystem_GetFrontierMap(ctx->frontierSystem);
    u16 slot = FrontierScript_ReadVar(ctx);
    u16 x = FrontierScript_ReadVar(ctx);
    u16 y = FrontierScript_ReadVar(ctx);
    u16 v7 = FrontierScriptContext_ReadHalfWord(ctx);
    u16 blendFraction = FrontierScriptContext_ReadHalfWord(ctx);
    u16 blendTarget = FrontierScriptContext_ReadHalfWord(ctx);

    fieldData = Frontier_GetLaunchArgs(ctx->frontierSystem->frontier);
    party = SaveArray_Party_Get(fieldData->saveData);
    mon = Party_GetMonByIndex(party, slot);
    blendFraction = 8;
    blendTarget = ((GXRgb)(((0) << (0)) | ((0) << (5)) | ((0) << (10))));

    ov80_0222F030(v3, mon, HEAP_ID_FIELD2, v7, x, y, 0, 0, blendFraction, blendTarget);
    return 0;
}
