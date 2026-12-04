#include "global.h"
#include "overlay_80_frontier_anim.h"
#include "sprite_resources_header.h"
#include "overlay_80_unk_struct_ov104_0223_c634.h"
#include "constants/heap.h"
#include "gf_gfx_planes.h"
#include "bg_window.h"
#include "struct_defs/resdat_narc_structs.h"
#include "palette.h"
#include "sprite.h"
#include "overlay_41_sprite_resource_collection.h"
#include "sprite_system.h"
#include "camera.h"
#include "library/spl_particle.h"
#include "library/spl_resource.h"
#include "library/spl_emitter.h"
#include "library/spl_texture.h"
#include "library/spl_manager.h"
#include "particle_system.h"
#include "frontier_graphics.h"
#include "screen_scroll_manager.h"
#include "overlay_80_unk_struct_ov104_0223f174.h"

struct BattleFrontier;

struct CameraPerspective;

struct CameraPositionHistory;


struct FrontierGraphics;

struct FrontierParticleSystem;

struct G3DPipelineBuffers;

struct SelectedPaletteData;

struct ParticleSystem;





struct SPLEmitter;


struct SPLParticle;




struct ScreenScrollManager;

struct SpriteResourcesHeader;

struct SpriteResourcesHeaderList;

struct SysTask;

struct SysTaskQueue;

struct UnkStruct_ov104_0223EBD0_t;

struct UnkStruct_ov104_0223F174_t;

struct UnkStruct_ov42_022299C0;

struct Window;

typedef struct BattleFrontier BattleFrontier;

void ToggleBgLayer(u8 bgLayer, u8 enable);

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


typedef struct UnkStruct_ov104_0223EBD0_t UnkStruct_ov104_0223EBD0;

typedef struct {
    ScreenScrollManager *screenScrollMgr;
    SysTask *unk_04;
    u32 unk_08;
} UnkStruct_ov104_0223F094;

void ov80_0223AC24(int param0, u32 param1, u32 param2, BOOL *param3, u32 param4);

UnkStruct_ov104_0223F174 *ov80_0223B544(void *param0, UnkStruct_ov104_0223F1B4 *param1, enum HeapID heapID);

void StartBrightnessTransition(u16 stepCount, s16 targetBrightness, s16 startBrightness, int planeMask, u32 screenSelect);

BOOL IsBrightnessTransitionActive(u32 screenSelect);

SysTask * SysTask_CreateOnMainQueue(SysTaskFunc func, void *data, u32 priority);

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

u32 ov80_0222D63C(s32 param0, s32 param1);

void ov80_0222C7B0(s16 localID, UnkStruct_ov104_0223C634 *object, const FrontierAnimCmd *animCmd, struct UnkStruct_ov42_022299C0 *param3, u8 *movementCount, enum HeapID heapID);

void ov80_0222D644(SysTask *param0, void *param1);

BOOL ov80_0222D968(UnkStruct_ov104_02231148 *param0);

s32 ov80_0223B424(void *, s32);
s32 ov80_0223B440(void *, u8, u8, u16, s32, s16, void *, s32, s32);
s32 ov80_0222DC14(UnkStruct_ov104_02231148 *arg0);

BOOL ov80_0222D968(UnkStruct_ov104_02231148 *param0) {
    UnkStruct_ov104_0223F1B4 v0;

    switch (param0->unk_04) {
    case 0:
        ov80_0223AC24(1, 16, -16, &param0->unk_0C, 2);
        param0->unk_04++;
        break;
    case 1:
        if (param0->unk_0C == 0) {
            break;
        }

        MI_CpuClear8(&v0, sizeof(UnkStruct_ov104_0223F1B4));

        param0->unk_10 = 0;
        param0->unk_24 = Heap_Alloc(HEAP_ID_101, sizeof(UnkStruct_ov104_022313FC));
        param0->unk_24->unk_604 = 1;
        param0->unk_24->unk_600 = ov80_0223B544(&reg_G2_BG2PA, &v0, HEAP_ID_101);

        int v1;

        for (v1 = 0; v1 < (192 / 2); v1++) {
            param0->unk_24->unk_00[v1].unk_00 = (v1 * 2);
            param0->unk_24->unk_00[v1].unk_02 = param0->unk_24->unk_00[v1].unk_00 + 2;
            param0->unk_24->unk_00[v1].unk_04 = ((((192 / 2) / 2) - v1) + 1) % 8;
            param0->unk_24->unk_00[v1].unk_06 = ((((192 / 2) / 2) - v1) + 1) / 4;
            param0->unk_24->unk_00[v1].unk_08 = 0;
            param0->unk_24->unk_00[v1].unk_0A = 0;
            param0->unk_24->unk_00[v1].unk_0C = ov80_0222D63C(0, 0);
        }

        StartBrightnessTransition(40, -16, 0, GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ, (1 << SCREEN_MAIN));
        SysTask_CreateOnMainQueue(ov80_0222D644, param0, 0x1000);

        param0->unk_04++;
        break;
    case 2:
        if (IsBrightnessTransitionActive(1 << SCREEN_MAIN) == 0) {
            break;
        }

        param0->unk_10 = 1;

        ToggleBgLayer(GF_BG_LYR_MAIN_3, 0);
        BgSetPosTextAndCommit(param0->unk_00->bgConfig, 3, BG_POS_OP_SET_X, 0);
        BgSetPosTextAndCommit(param0->unk_00->bgConfig, 3, BG_POS_OP_SET_Y, 0);

        param0->unk_04++;
        break;
    default:
        return 0;
    }

    return 1;
}

BOOL ov80_0222DAAC(UnkStruct_ov104_02231148 *param0);

BOOL ov80_0222DAAC(UnkStruct_ov104_02231148 *param0) {
    UnkStruct_ov104_0223F1B4 v0;

    switch (param0->unk_04) {
    case 0:
        ov80_0223AC24(1, 16, -16, &param0->unk_0C, 2);
        param0->unk_04++;
        break;
    case 1:
        if (param0->unk_0C == 0) {
            break;
        }

        MI_CpuClear8(&v0, sizeof(UnkStruct_ov104_0223F1B4));

        param0->unk_10 = 0;
        param0->unk_24 = Heap_Alloc(HEAP_ID_101, sizeof(UnkStruct_ov104_022313FC));
        param0->unk_24->unk_604 = 2;
        param0->unk_24->unk_600 = ov80_0223B544(&reg_G2_BG2PA, &v0, HEAP_ID_101);

        int v1;

        for (v1 = 0; v1 < (192 / 2); v1++) {
            param0->unk_24->unk_00[v1].unk_00 = (v1 * 2);
            param0->unk_24->unk_00[v1].unk_02 = param0->unk_24->unk_00[v1].unk_00 + 2;
            param0->unk_24->unk_00[v1].unk_04 = ((((192 / 2) / 2) - v1) / 8) + 1;

            if (v1 % 2) {
                param0->unk_24->unk_00[v1].unk_04 *= -1;
            }

            if (v1 < ((192 / 2) / 2)) {
                param0->unk_24->unk_00[v1].unk_06 = v1;
            } else {
                param0->unk_24->unk_00[v1].unk_06 = (192 / 2) - v1;
            }

            param0->unk_24->unk_00[v1].unk_08 = 0;
            param0->unk_24->unk_00[v1].unk_0A = 0;
            param0->unk_24->unk_00[v1].unk_0C = ov80_0222D63C(0, 0);
        }

        StartBrightnessTransition(40, -16, 0, GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ, (1 << SCREEN_MAIN));
        SysTask_CreateOnMainQueue(ov80_0222D644, param0, 0x1000);

        param0->unk_04++;
        break;
    case 2:
        if (IsBrightnessTransitionActive(1 << SCREEN_MAIN) == 0) {
            break;
        }

        param0->unk_10 = 1;

        ToggleBgLayer(GF_BG_LYR_MAIN_3, 0);
        BgSetPosTextAndCommit(param0->unk_00->bgConfig, 3, BG_POS_OP_SET_X, 0);
        BgSetPosTextAndCommit(param0->unk_00->bgConfig, 3, BG_POS_OP_SET_Y, 0);

        param0->unk_04++;
        break;
    default:
        return 0;
    }

    return 1;
}

s32 ov80_0222DC14(UnkStruct_ov104_02231148 *arg0) {
    s32 v0;

    v0 = arg0->unk_04;
    switch (v0) {
    case 0:
        ov80_0223B424(&arg0->unk_18, 0x65);
        arg0->unk_04 = arg0->unk_04 + 1;
        break;
    case 1:
        ov80_0223B440(&arg0->unk_18, 0, 0xBF, 0x2AA, 0x12000, 0x190, (void *)REG_BG3OFS_ADDR, 0, 4);
        arg0->unk_04 = arg0->unk_04 + 1;
        break;
    }
    return 1;
}
