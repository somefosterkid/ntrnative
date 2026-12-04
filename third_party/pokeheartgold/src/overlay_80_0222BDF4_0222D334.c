#include "global.h"
#include "overlay_80_frontier_anim.h"

#include "frontier_launch.h"
#include "sprite_resources_header.h"
#include "overlay_80_field_frontier_dto.h"
#include "overlay_80_unk_struct_ov104_0223_c634.h"
#include "constants/heap.h"
#include "bg_window.h"
#include "pm_string.h"
#include "msgdata.h"
#include "overlay_45_unk_struct_ov66_02234798.h"
#include "bag_cursor.h"
#include "save_vars_flags.h"
#include "frontier_graphics.h"
#include "screen_scroll_manager.h"
#include "sprite.h"
#include "overlay_41_sprite_resource_collection.h"
#include "camera.h"
#include "library/spl_particle.h"
#include "library/spl_resource.h"
#include "library/spl_emitter.h"
#include "library/spl_texture.h"
#include "library/spl_manager.h"
#include "particle_system.h"
#include "gf_gfx_planes.h"
#include "palette.h"
#include "struct_defs/resdat_narc_structs.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_menu_manager.h"
#include "overlay_80_unk_struct_ov104_0223f174.h"
#include "sprite_system.h"
#include "screen_fade.h"

struct BattleFrontier;
struct BgConfig;
struct CameraPositionHistory;
struct FieldFrontierDTO;
struct FrontierGraphics;
struct FrontierMenuManager;
struct FrontierParticleSystem;
struct FrontierScriptContext;
struct FrontierScriptManager;
struct G3DPipelineBuffers;
struct JournalEntry;
struct ListMenu2D;
struct MsgData;
struct PaletteData;
struct SelectedPaletteData;
struct ParticleSystem;
struct SPLEmitter;
struct SPLParticle;
struct SaveData;
struct ScreenScrollManager;
struct SpriteManager;
struct GF_2DGfxResObjList;
struct GF_2DGfxResHeader;
struct SpriteResourcesHeader;
struct SpriteResourcesHeaderList;
struct SpriteSystem;
struct String;
struct MessageFormat;
struct SysTask;
struct UnkStruct_ov104_0223EBD0_t;
struct UnkStruct_ov104_0223F174_t;
struct UnkStruct_ov42_022299C0;
struct SaveVarsFlags;
struct Window;
typedef struct BattleFrontier BattleFrontier;
u16 FrontierScript_ReadVar(FrontierScriptContext *ctx);
typedef struct JournalEntry JournalEntry;
u16 FrontierScriptContext_ReadHalfWord(FrontierScriptContext *ctx);
SaveVarsFlags *Save_VarsFlags_Get(SaveData *saveData);
u16 *Save_VarsFlags_GetVarAddr(SaveVarsFlags *varsFlags, u16 varID);
void ov80_0222C7B0(s16 localID, UnkStruct_ov104_0223C634 *object, const FrontierAnimCmd *animCmd, struct UnkStruct_ov42_022299C0 *param3, u8 *movementCount, enum HeapID heapID);
u16 *FrontierScript_ReadVarPtr(FrontierScriptContext *ctx);
typedef struct UnkStruct_ov104_0223EBD0_t UnkStruct_ov104_0223EBD0;
typedef struct {
    ScreenScrollManager *screenScrollMgr;
    SysTask *unk_04;
    u32 unk_08;
} UnkStruct_ov104_0223F094;
void ov80_0223AC24(int param0, u32 param1, u32 param2, BOOL *param3, u32 param4);
typedef struct {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
    s16 unk_08;
    s16 unk_0A;
    int unk_0C;
} UnkStruct_ov104_022313FC_sub1;
typedef struct {
    UnkStruct_ov104_022313FC_sub1 unk_00[96];
    UnkStruct_ov104_0223F174 *unk_600;
    int unk_604;
} UnkStruct_ov104_022313FC;
typedef struct {
    FrontierGraphics *unk_00;
    int unk_04;
    int unk_08;
    BOOL unk_0C;
    BOOL unk_10;
    void *unk_14;
    UnkStruct_ov104_0223F094 unk_18;
    UnkStruct_ov104_022313FC *unk_24;
    Window *unk_28;
    UnkStruct_ov104_0223EBD0 *unk_2C;
} UnkStruct_ov104_02231148;
BOOL ov104_022311BC(UnkStruct_ov104_02231148 *param0);
BOOL ov80_0222D404(UnkStruct_ov104_02231148 *param0);
BOOL ov104_02231720(UnkStruct_ov104_02231148 *param0);
BOOL ov104_02231864(UnkStruct_ov104_02231148 *param0);
BOOL ov104_022319CC(UnkStruct_ov104_02231148 *param0);
extern BOOL (*const ov80_0223B9EC[6])(UnkStruct_ov104_02231148 *);
void BG_ClearCharDataRange(u8 bgLayer, u32 size, u32 offset, enum HeapID heapID);
void BgClearTilemapBufferAndCommit(BgConfig *bgConfig, u8 bgLayer);
void AddWindowParameterized(BgConfig *bgConfig, Window *window, u8 bgLayer, u8 tilemapLeft, u8 tilemapTop, u8 width, u8 height, u8 palette, u16 baseTile);
void RemoveWindow(Window *window);
void ScheduleWindowCopyToVram(Window *window);
void ClearWindowTilemapAndCopyToVram(Window *window);
void FillWindowPixelBuffer(Window *window, u8 val);
void PaletteData_FillPaletteInBuffer(PaletteData *paletteData, enum PaletteBufferId bufferID, enum PaletteSelector selector, u16 fillVal, u16 start, u16 end);
typedef struct SpriteResourcesHeaderList {
    SpriteResourcesHeader *headers;
    int length;
} SpriteResourcesHeaderList;
typedef struct CameraPositionHistory {
    int historySize;
    int currentHistoryIndex;
    int nextHistoryIndex;
    int delay;
    BOOL delayReached;
    BOOL delayX;
    BOOL delayY;
    BOOL delayZ;
    VecFx32 *positions;
} CameraPositionHistory;
typedef struct FrontierParticleSystem {
    ParticleSystem *particleSys[8];
    u16 heapID;
} FrontierParticleSystem;
typedef struct G3DPipelineBuffers {
    enum HeapID heapID;
    void *paletteBuffer;
    void *textureBuffer;
} G3DPipelineBuffers;
UnkStruct_ov104_0223EBD0 *ov80_0223AF30(enum HeapID heapID);
void ov80_0223AF60(UnkStruct_ov104_0223EBD0 *param0);
void ov80_0223AF80(UnkStruct_ov104_0223EBD0 *param0, u8 param1, u8 param2, Window *param3, u8 param4);
BOOL ov80_0223AFC4(UnkStruct_ov104_0223EBD0 *param0);
BOOL ov80_0222D390(UnkStruct_ov104_02231148 *param0);
BOOL ov80_0223B1D4(UnkStruct_ov104_0223EBD0 *param0);

BOOL FrtCmd_061(FrontierScriptContext *ctx);
BOOL FrtCmd_062(FrontierScriptContext *ctx);
BOOL ov80_0222D390(UnkStruct_ov104_02231148 *param0);
BOOL ov80_0222D404(UnkStruct_ov104_02231148 *param0);
BOOL ov80_0222D520(UnkStruct_ov104_02231148 *param0);

BOOL FrtCmd_061(FrontierScriptContext *ctx) {
    u16 destVarID = FrontierScriptContext_ReadHalfWord(ctx);
    u16 value = FrontierScript_ReadVar(ctx);
    FieldFrontierDTO *fieldData = Frontier_GetLaunchArgs(ctx->frontierSystem->frontier);

    u16 *destVar = Save_VarsFlags_GetVarAddr(Save_VarsFlags_Get(fieldData->saveData), destVarID);
    *destVar = value;

    return 0;
}

BOOL FrtCmd_062(FrontierScriptContext *ctx) {
    u16 srcVarID = FrontierScriptContext_ReadHalfWord(ctx);
    u16 *dest = FrontierScript_ReadVarPtr(ctx);
    FieldFrontierDTO *fieldData = Frontier_GetLaunchArgs(ctx->frontierSystem->frontier);

    u16 *srcVar = Save_VarsFlags_GetVarAddr(Save_VarsFlags_Get(fieldData->saveData), srcVarID);
    *dest = *srcVar;

    return 0;
}

BOOL ov80_0222D390(UnkStruct_ov104_02231148 *param0) {
    switch (param0->unk_04) {
    case 0:
        ov80_0223AC24(1, 16, -16, &param0->unk_0C, 2);
        param0->unk_04++;
        break;
    case 1:
        if (param0->unk_0C == 0) {
            break;
        }

        ResetVisibleHardwareWindows(PM_LCD_TOP);
        ResetVisibleHardwareWindows(PM_LCD_BOTTOM);
        BeginNormalPaletteFade(FADE_BOTH_SCREENS, FADE_TYPE_UNK_32, FADE_TYPE_UNK_32, (((0) << 10) | ((0) << 5) | (0)), 12, 1, HEAP_ID_FIELD2);
        param0->unk_04++;
        break;
    default:
        if (IsPaletteFadeFinished() == 1) {
            return 0;
        }
        break;
    }

    return 1;
}

BOOL ov80_0222D404(UnkStruct_ov104_02231148 *param0) {
    switch (param0->unk_04) {
    case 0:
        ov80_0223AC24(1, 16, -16, &param0->unk_0C, 2);
        param0->unk_04++;
        break;
    case 1:
        if (param0->unk_0C == 0) {
            break;
        }

        param0->unk_28 = AllocWindows(HEAP_ID_FIELD2, 1);

        AddWindowParameterized(param0->unk_00->bgConfig, param0->unk_28, 1, 0, 0, 32, 32, 0, 0);
        PaletteData_FillPaletteInBuffer(param0->unk_00->plttData, PLTTBUF_MAIN_BG, PLTTSEL_BOTH, 0x0, 0, 16);
        FillWindowPixelBuffer(param0->unk_28, 0);
        ScheduleWindowCopyToVram(param0->unk_28);

        param0->unk_2C = ov80_0223AF30(HEAP_ID_FIELD2);
        param0->unk_04++;
    case 2:
        ov80_0223AF80(param0->unk_2C, 1, 1, param0->unk_28, 15);
        param0->unk_04++;
        break;
    case 3:
        BOOL v0 = ov80_0223AFC4(param0->unk_2C);

        ScheduleWindowCopyToVram(param0->unk_28);

        if (v0) {
            param0->unk_04++;
        }
        break;

    default:
        if (IsPaletteFadeFinished() == 1) {
            ov80_0223AF60(param0->unk_2C);

            ClearWindowTilemapAndCopyToVram(param0->unk_28);
            RemoveWindow(param0->unk_28);
            WindowArray_Delete(param0->unk_28, 1);

            sub_0200FBF4(PM_LCD_TOP, (((0) << 10) | ((0) << 5) | (0)));
            sub_0200FBF4(PM_LCD_BOTTOM, (((0) << 10) | ((0) << 5) | (0)));

            BG_ClearCharDataRange(GF_BG_LYR_MAIN_1, 32, 0, HEAP_ID_FIELD2);
            BgClearTilemapBufferAndCommit(param0->unk_00->bgConfig, 1);

            return 0;
        }
        break;
    }

    return 1;
}

BOOL ov80_0222D520(UnkStruct_ov104_02231148 *param0) {
    switch (param0->unk_04) {
    case 0:
        ov80_0223AC24(1, 16, -16, &param0->unk_0C, 2);
        param0->unk_04++;
        break;
    case 1:
        if (param0->unk_0C == 0) {
            break;
        }

        param0->unk_28 = AllocWindows(HEAP_ID_FIELD2, 1);

        AddWindowParameterized(param0->unk_00->bgConfig, param0->unk_28, 1, 0, 0, 32, 32, 0, 0);
        PaletteData_FillPaletteInBuffer(param0->unk_00->plttData, PLTTBUF_MAIN_BG, PLTTSEL_BOTH, 0x0, 0, 16);
        FillWindowPixelBuffer(param0->unk_28, 0);
        ScheduleWindowCopyToVram(param0->unk_28);

        param0->unk_2C = ov80_0223AF30(HEAP_ID_FIELD2);
        param0->unk_04++;
    case 2:
        ov80_0223AF80(param0->unk_2C, 1, 1, param0->unk_28, 15);
        param0->unk_04++;
        break;
    case 3:
        BOOL v0 = ov80_0223B1D4(param0->unk_2C);

        ScheduleWindowCopyToVram(param0->unk_28);

        if (v0) {
            param0->unk_04++;
        }
        break;

    default:
        if (IsPaletteFadeFinished() == 1) {
            ov80_0223AF60(param0->unk_2C);

            ClearWindowTilemapAndCopyToVram(param0->unk_28);
            RemoveWindow(param0->unk_28);
            WindowArray_Delete(param0->unk_28, 1);

            sub_0200FBF4(PM_LCD_TOP, (((0) << 10) | ((0) << 5) | (0)));
            sub_0200FBF4(PM_LCD_BOTTOM, (((0) << 10) | ((0) << 5) | (0)));

            BG_ClearCharDataRange(GF_BG_LYR_MAIN_1, 32, 0, HEAP_ID_FIELD2);
            BgClearTilemapBufferAndCommit(param0->unk_00->bgConfig, 1);

            return 0;
        }
        break;
    }

    return 1;
}
