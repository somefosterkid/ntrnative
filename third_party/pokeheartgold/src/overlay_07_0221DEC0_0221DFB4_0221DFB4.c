#include "global.h"

#include "battle/battler_sprite_context.h"
#include "sprite_resources_header.h"
#include "overlay_07_battle_anim_system.h"
#include "overlay_07_battle_bg_switch.h"
#include "constants/heap.h"
#include "gf_gfx_planes.h"
#include "filesystem_files_def.h"
#include "struct_defs/resdat_narc_structs.h"
#include "bg_window.h"
#include "palette.h"
#include "pokepic.h"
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
#include "overlay_07_bg_scroll_context.h"
#include "sav_chatot.h"
#include "overlay_73_wifi_battle_tower_app_state.h"
#include "overlay_07_battle_anim_context.h"
#include "overlay_07_battle_bg_anim.h"
#include "overlay_07_battle_anim_tracking.h"
#include "gf_gfx_loader.h"
#include "overlay_07.h"

struct BattleAnimSystem;

struct CustomBgScrollContext;

struct Pokepic;

struct PokepicDrawParam;

struct SPLEmitter;

struct SPLParticle;

struct SpriteList;

struct SysTask;

struct SysTaskQueue;

void SetBgPriority(u8 bgLayer, u8 priority);

void ToggleBgLayer(u8 bgLayer, u8 enable);

void BlendPalette(const u16 *src, u16 *dest, u16 size, u8 fraction, u16 target);

typedef struct SpriteAnimFrame {
    s8 spriteFrame;
    u8 frameDelay;
    s8 xOffset;
    s8 yOffset;
} SpriteAnimFrame;

typedef void(PokemonSpriteCallback)(Pokepic *, PokepicDrawParam *);

typedef struct SpriteResourcesHeaderList {
    SpriteResourcesHeader *headers;
    int length;
} SpriteResourcesHeaderList;

typedef struct BattleBackgroundReference {
    int narcID;
    int tilesNarcMemberIdx;
    int paletteNarcMemberIdx;
    int tilemapNarcMemberIdx;
    int paletteDestStart;
    int paletteSrcSize;
} BattleBackgroundReference;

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



enum TaskState {
    TASK_STATE_ACTIVE = 0,
    TASK_STATE_INACTIVE,
};


enum BattleAnimSystemArc {
    BATTLE_ANIM_SYSTEM_ARC_BATT_BG = 0,
    BATTLE_ANIM_SYSTEM_ARC_BATT_OBJ,
    BATTLE_ANIM_SYSTEM_ARC_WECHAR,
    BATTLE_ANIM_SYSTEM_ARC_WEPLTT,
    BATTLE_ANIM_SYSTEM_ARC_WECELL,
    BATTLE_ANIM_SYSTEM_ARC_WECELLANM,

    BATTLE_ANIM_SYSTEM_ARC_COUNT,
};


typedef struct BattleAnimScriptLoop {
    u32 *startPos;
    u8 curIteration;
    u8 maxIterations;
    BOOL isActive;
} BattleAnimScriptLoop;

typedef struct PokemonSpriteDrawContext {
    struct BattleAnimSystem *battleAnimSys;
    SpriteManager *spriteManager;
    ManagedSprite *sprite;
    BOOL active;
} PokemonSpriteDrawContext;


void ov07_0221EB98(BattleAnimSystem *system, enum GFBgLayer bgLayer);

int ov07_0221FB04(BattleAnimSystem *system, int bg);

SysTask *SysTask_ExecuteOnVBlank(SysTaskFunc callback, void *param, u32 priority);

void Heap_Free(void *ptr);



static inline void inline_ov61_0222C3B0_sub_1(UnkStruct_ov61_0222C3B0 *param0);

static inline void inline_ov61_0222C3B0_sub(SysTask *param0, void *param1);

static inline void inline_ov61_0222C3B0(UnkStruct_ov61_0222C3B0 *param0, NARC *param1, int param2, enum HeapID heapID) {
    NNSG2dPaletteData *v0;
    void *v1;

    MI_CpuClear8(param0, sizeof(UnkStruct_ov61_0222C3B0));

    v1 = GfGfxLoader_GetPlttDataFromOpenNarc(param1, param2, &v0, heapID);

    MI_CpuCopy16(&((u16 *)(v0->pRawData))[0 * 16], param0->unk_08, 4 * 0x20);
    MI_CpuCopy16(&((u16 *)(v0->pRawData))[0 * 16], param0->unk_88, 4 * 0x20);
    Heap_Free(v1);
    inline_ov61_0222C3B0_sub_1(param0);

    param0->unk_04 = 1;
    param0->unk_00 = SysTask_ExecuteOnVBlank(inline_ov61_0222C3B0_sub, param0, 20);
}

static inline void inline_ov61_0222C3B0_sub_1(UnkStruct_ov61_0222C3B0 *param0) {
    int v0, v1, v2, v3, v4, v5;
    v1 = 0;

    for (v0 = 0; v0 < 4 - 1; v0++) {
        v2 = v0 + 1;
        v3 = 0;
        v5 = 0;
        do {
            ((v1 < (((16 << 8) / 0x300 + 2) * (4 - 1))) ? (void)0 : GF_AssertFail());
            for (v4 = 1; v4 < 1 + 15; v4++) {
                BlendPalette(&param0->unk_08[v0][v4], &param0->unk_88[v1][v4], 1, v3 >> 8, param0->unk_08[v2][v4]);
            }
            v1++;
            if (v5 == 1) {
                break;
            }
            v3 += 0x300;
            if (v3 >= (16 << 8)) {
                v3 = (16 << 8);
                v5 = 1;
            }
        } while (1);
    }
    DC_FlushRange(param0->unk_88, (((16 << 8) / 0x300 + 2) * (4 - 1)) * 16 * sizeof(u16));
}

static inline void inline_ov61_0222C3B0_sub(SysTask *param0, void *param1) {
    UnkStruct_ov61_0222C3B0 *v0 = param1;

    if (v0->unk_04 == 0) {
        return;
    }

    v0->unk_32B ^= 1;

    if (v0->unk_32B & 1) {
        return;
    }

    GX_LoadBGPltt((const void *)v0->unk_88[v0->unk_328], 0 * 0x20, 1 * 0x20);
    GXS_LoadBGPltt((const void *)v0->unk_88[v0->unk_328], 0 * 0x20, 1 * 0x20);

    if (v0->unk_32A == 0) {
        v0->unk_328++;
        if (v0->unk_328 >= (((16 << 8) / 0x300 + 2) * (4 - 1))) {
            v0->unk_328 = (((16 << 8) / 0x300 + 2) * (4 - 1)) - 2;
            v0->unk_32A ^= 1;
        }
    } else {
        v0->unk_328--;
        if (v0->unk_328 < 0) {
            v0->unk_328 = 1;
            v0->unk_32A ^= 1;
        }
    }
}

void ov07_0221DE04(BattleBgSwitch *bgSwitch, BattleAnimSystem *system, enum GFBgLayer bgLayer, int bgID);

void ov07_0221DEC0(BattleBgSwitch *bgSwitch);

BOOL ov07_0221DFB4(SysTask *task, BattleBgSwitch *bgSwitch);

BOOL ov07_0221DFB4(SysTask *task, BattleBgSwitch *bgSwitch) {
    switch (bgSwitch->state) {
    case 0:

        ov07_0221EB98(bgSwitch->battleAnimSystem, GF_BG_LYR_MAIN_2);

        int effectPrio = ov07_0221FB04(bgSwitch->battleAnimSystem, 2);
        int basePrio = ov07_0221FB04(bgSwitch->battleAnimSystem, 1);

        SetBgPriority(GF_BG_LYR_MAIN_3, effectPrio);
        SetBgPriority(GF_BG_LYR_MAIN_2, effectPrio);
        ToggleBgLayer(GF_BG_LYR_MAIN_2, 1);

        bgSwitch->state++;
        break;

    case 1:
        SetBgControlParam(bgSwitch->battleAnimSystem->bgConfig, GF_BG_LYR_MAIN_3, GF_BG_CNT_SET_CHAR_BASE, GX_BG_CHARBASE_0x0c000);

        if (ov07_0221BFC0(bgSwitch->battleAnimSystem) != 1) {
            SetBgControlParam(bgSwitch->battleAnimSystem->bgConfig, GF_BG_LYR_MAIN_3, GF_BG_CNT_SET_COLOR_MODE, GX_BG_COLORMODE_16);
        }

        ov07_0221DE04(bgSwitch, bgSwitch->battleAnimSystem, GF_BG_LYR_MAIN_3, bgSwitch->bgID);

        G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG3, bgSwitch->blendCoeffB, bgSwitch->blendCoeffA);
        ov07_0221DEC0(bgSwitch);

        bgSwitch->state++;

    case 2: {

        int blendCoeffsDone = 0;

        if (bgSwitch->blendCoeffA < bgSwitch->targetBlendCoeffA) {
            bgSwitch->blendCoeffA += 2;
        } else {
            blendCoeffsDone++;
        }

        if (bgSwitch->blendCoeffB > bgSwitch->targetBlendCoeffB) {
            bgSwitch->blendCoeffB -= 2;
        } else {
            blendCoeffsDone++;
        }

        if (blendCoeffsDone == 2) {
            bgSwitch->blendCoeffA = bgSwitch->targetBlendCoeffA;
            bgSwitch->blendCoeffB = bgSwitch->targetBlendCoeffB;
            bgSwitch->state++;
        }

        G2_ChangeBlendAlpha(bgSwitch->blendCoeffB, bgSwitch->blendCoeffA);

        if (bgSwitch->state != 2) {
            return 0;
        }
    } break;

    default:
        return 0;
    }

    return 1;
}
