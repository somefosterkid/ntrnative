#include "global.h"
#include "library/spl_emitter.h"
#include "particle_system.h"
#include "sys_task.h"
#include "overlay_07_battle_bg_switch.h"
#include "battle/battler_sprite_context.h"
#include "overlay_07_battle_anim_context.h"
#include "overlay_07_battle_anim_system.h"
#include "battle/battle.h"
#include "overlay_07_battle_bg_anim.h"
#include "overlay_07_battle_anim_tracking.h"
#include "overlay_73_wifi_battle_tower_app_state.h"

struct BattleAnimContext;

struct BattleAnimScriptLoop;

struct BattleAnimSystem;

struct BattleBackgroundReference;

struct BattleBgAnim;

struct BattleBgSwitch;

struct BattleMonOBJData;

struct BattleSystem;

struct BgConfig;

struct BgTrackingTask;

struct SOUND_CHATOT;

struct ManagedSprite;

struct NARC;

struct PaletteData;

struct ParticleSystem;

struct Pokepic;

struct PokemonSpriteData;

struct PokemonSpriteDrawContext;

struct PokepicShadow;

struct PokepicTemplate;

struct PokepicDrawParam;

struct SPLEmitter;

struct SpriteAnimFrame;

struct SpriteManager;

struct SpriteSystem;

struct SpriteTemplate;

struct SpriteTrackingTask;

struct SysTask;

struct SysTaskQueue;

enum BgLayer {
    BG_LAYER_MAIN_0 = 0,
    BG_LAYER_MAIN_1,
    BG_LAYER_MAIN_2,
    BG_LAYER_MAIN_3,
    BG_LAYER_SUB_0,
    BG_LAYER_SUB_1,
    BG_LAYER_SUB_2,
    BG_LAYER_SUB_3,

    BG_LAYER_MAX,
};

void BlendPalette(const u16 *src, u16 *dest, u16 size, u8 fraction, u16 target);

typedef struct SpriteAnimFrame {
    s8 spriteFrame;
    u8 frameDelay;
    s8 xOffset;
    s8 yOffset;
} SpriteAnimFrame;

typedef void(PokemonSpriteCallback)(Pokepic *, PokepicDrawParam *);


enum SpriteResourceType {
    SPRITE_RESOURCE_CHAR = 0,
    SPRITE_RESOURCE_PLTT,
    SPRITE_RESOURCE_CELL,
    SPRITE_RESOURCE_ANIM,
    SPRITE_RESOURCE_MULTI_CELL,
    SPRITE_RESOURCE_MULTI_ANIM,
    SPRITE_RESOURCE_MAX,
};

typedef struct BattleBackgroundReference {
    int narcID;
    int tilesNarcMemberIdx;
    int paletteNarcMemberIdx;
    int tilemapNarcMemberIdx;
    int paletteDestStart;
    int paletteSrcSize;
} BattleBackgroundReference;

typedef struct BattleMonOBJData BattleMonOBJData;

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

SysTask *SysTask_ExecuteOnVBlank(SysTaskFunc callback, void *param, u32 priority);


void Heap_Free(void *ptr);

void *GfGfxLoader_GetPlttDataFromOpenNarc(NARC *narc, u32 narcMemberIdx, NNSG2dPaletteData **outPaletteData, enum HeapID heapID);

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

void ov07_0221DE04(BattleBgSwitch *bgSwitch, BattleAnimSystem *system, enum BgLayer bgLayer, int bgID);

void ov07_0221EC7C(BattleAnimSystem *system, enum BgLayer bgLayer);

void ov07_0221FB30(BattleAnimSystem *system, enum BgLayer layer);

BattleMonOBJData *ov07_0221FDFC(BattleSystem *battleSys, enum HeapID heapID);

BattleAnimSystem *ov07_0221BEDC(enum HeapID heapID);

BattleAnimSystem *ov07_0221BEDC(enum HeapID heapID) {
    int i;
    BattleAnimSystem *system = Heap_Alloc(heapID, sizeof(BattleAnimSystem));

    if (system == NULL) {
        GF_ASSERT(system != NULL);
        return NULL;
    }

    memset(system, 0, sizeof(BattleAnimSystem));

    system->heapID = heapID;
    system->isContest = FALSE;
    system->context = Heap_Alloc(system->heapID, sizeof(BattleAnimContext));
    system->arcs[BATTLE_ANIM_SYSTEM_ARC_BATT_BG] = NARC_New(NARC_a_0_0_7, heapID);
    system->arcs[BATTLE_ANIM_SYSTEM_ARC_BATT_OBJ] = NARC_New(NARC_a_0_0_8, heapID);
    system->arcs[BATTLE_ANIM_SYSTEM_ARC_WECHAR] = NARC_New(NARC_a_0_2_2, heapID);
    system->arcs[BATTLE_ANIM_SYSTEM_ARC_WEPLTT] = NARC_New(NARC_a_0_2_3, heapID);
    system->arcs[BATTLE_ANIM_SYSTEM_ARC_WECELL] = NARC_New(NARC_a_0_2_4, heapID);
    system->arcs[BATTLE_ANIM_SYSTEM_ARC_WECELLANM] = NARC_New(NARC_a_0_2_5, heapID);

    if (system->context == NULL) {
        GF_ASSERT(system->context != NULL);
        return NULL;
    }

    memset(system->context, 0, sizeof(BattleAnimContext));

    system->isActive = FALSE;
    system->scriptPtr = NULL;

    for (i = 0; i < 4; i++) {
        system->spriteManagers[i] = NULL;
    }

    for (i = 0; i < (4 + 1); i++) {
        system->spriteTrackingTasks[i] = NULL;
    }

    system->bgTrackingTask = NULL;
    system->isActive = TRUE;

    return system;
}
