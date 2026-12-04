#include "global.h"

#include "battle/battler_sprite_context.h"
#include "overlay_07_battle_anim_funcs.h"
#include "sprite_resources_header.h"
#include "overlay_07_battle_anim_system.h"
#include "constants/heap.h"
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
#include "overlay_07_battle_anim_common.h"
#include "sav_chatot.h"
#include "overlay_07_battle_anim_context.h"
#include "overlay_07_battle_bg_anim.h"
#include "overlay_07_battle_anim_tracking.h"
#include "overlay_07.h"

struct BattleAnimContext;

struct BattleAnimScriptFuncCommon;

struct BattleAnimScriptLoop;

struct BattleAnimSpriteInfo;

struct BattleAnimSystem;

struct BattleBackgroundReference;

struct BattleBgAnim;

struct BgConfig;

struct BgTrackingTask;

struct BgWaveStrip;

struct CameraPerspective;

struct CameraPositionHistory;

struct SOUND_CHATOT;

struct CustomBgScrollContext;

struct ManagedSprite;

struct MoveBattlerX2Context;

struct SelectedPaletteData;

struct ParticleSystem;

struct Point2D;

struct Pokepic;

struct PokemonSpriteDrawContext;

struct PokepicShadow;

struct PokemonSpriteTrackingTask;

struct PokepicDrawParam;





struct SPLEmitter;


struct SPLParticle;




struct SpriteAnimFrame;

struct SpriteManager;

struct SpriteResourcesHeader;

struct SpriteResourcesHeaderList;

struct SpriteSystem;

struct SpriteTrackingTask;

struct SysTask;

struct SysTaskQueue;

struct WaveAnimContext;

struct XYTransformContext;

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


int ov07_0223197C(BattleAnimSystem *system, int battler);

void ov07_02231FA0(Pokepic *sprite, Point2D *pos);

void Heap_Free(void *ptr);

typedef struct MoveBattlerX2Context {
    int unused0;
    int sLotoId;
    int frames;
    BattleAnimSpriteInfo spriteInfo;
    BattleAnimScriptFuncCommon common;
    XYTransformContext pos;
    BattleAnimSystem *battleAnimSys;
    s16 offset;
} MoveBattlerX2Context;

void ov07_02224B14(SysTask *task, void *param);

void ov07_02224BAC(BattleAnimSystem *system);

void ov07_02224BAC(BattleAnimSystem *system) {
    MoveBattlerX2Context *ctx = ov07_022324D8(system, sizeof(MoveBattlerX2Context));

    ctx->battleAnimSys = system;
    ctx->frames = ov07_0221C4A8(system, 0);
    ctx->offset = ov07_0221C4A8(system, 1);
    int target = ov07_0221C4A8(system, 2);
    ov07_02231FE4(system, &ctx->common);

    int battler = 0xFF;

    switch (target) {
    case ((1 << 1) | (1 << 8)):
        battler = ov07_0221C468(system);
        break;
    case ((1 << 2) | (1 << 8)):
        if (ov07_0221FAB0(system) == 1) {
            battler = ov07_0223197C(system, ov07_0221C468(system));
        }
        break;
    case ((1 << 3) | (1 << 8)):
        battler = ov07_0221C470(system);
        break;
    case ((1 << 4) | (1 << 8)):
        if (ov07_0221FAB0(system) == 1) {
            battler = ov07_0223197C(system, ov07_0221C470(system));
        }
        break;
    default:
        GF_AssertFail();
        break;
    }

    if (battler == 0xFF) {
        Heap_Free(ctx);
        return;
    }

    ctx->spriteInfo.monSprite = ov07_0221FA48(system, battler);
    ov07_02231FA0(ctx->spriteInfo.monSprite, &ctx->spriteInfo.pos);

    int dir = ov07_02222004(system, battler);
    if (dir <= 0) {
        ctx->offset *= -1;
    }

    ov07_0221BFC0(system);

    SysTask *task = ov07_0221C410(ctx->battleAnimSys, ov07_02224B14, ctx);
    ov07_02224B14(task, ctx);
}
