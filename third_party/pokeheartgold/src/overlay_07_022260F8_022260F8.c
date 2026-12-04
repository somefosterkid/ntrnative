#include "global.h"
#include "library/spl_particle.h"
#include "library/spl_resource.h"
#include "library/spl_emitter.h"
#include "library/spl_texture.h"
#include "library/spl_manager.h"

#include "particle_system.h"

#include "battle/battler_sprite_context.h"

#include "heap.h"
#include "sprite_system.h"
#include "overlay_07_battle_anim_system.h"
#include "filesystem_files_def.h"
#include "overlay_07_battle_anim_funcs.h"

struct CustomBgScrollContext;

struct Pokepic;

struct PokemonSpriteTransforms;

struct SPLEmitter;

struct SPLParticle;

typedef struct Background {
    void *tilemapBuffer;
    u32 bufferSize;
    u32 baseTile;
    int hOffset;
    int vOffset;
    u8 mode;
    u8 size;
    u8 colorMode;
    u8 tileSize;
    u16 rotation;
    u16 unk22;
    int xScale;
    int yScale;
    int centerX;
    int centerY;
} Background;

typedef struct BgConfig {
    enum HeapID heapID;
    u16 scrollScheduled;
    u16 bufferTransferScheduled;
    struct Background bgs[8];
} BgConfig;

typedef struct SpriteAnimFrame {
    s8 spriteFrame;
    u8 frameDelay;
    s8 xOffset;
    s8 yOffset;
} SpriteAnimFrame;

typedef struct Pokepic Pokepic;

typedef struct PokemonSpriteTransforms PokemonSpriteTransforms;

typedef void(PokemonSpriteCallback)(Pokepic *, PokemonSpriteTransforms *);

typedef struct PokepicTemplate {
    u16 narcID;
    u16 charDataID;
    u16 palDataID;
    u16 species;
    u8 isAnimated;
    u8 filler_9[3];
    u32 personality;
} PokepicTemplate;

struct PokemonSpriteTransforms {
    s16 xCenter;
    s16 yCenter;
    int zCenter;
    s16 xOffset;
    s16 yOffset;
    int zOffset;
    s16 scaleX;
    s16 scaleY;
    u16 rotationX;
    u16 rotationY;
    u16 rotationZ;
    u16 padding_1A;
    s16 xPivot;
    s16 yPivot;
    u8 drawXOffset;
    u8 drawYOffset;
    u8 drawWidth;
    u8 drawHeight;
    u8 fadeInitAlpha;
    u8 fadeTargetAlpha;
    u8 fadeDelayCounter;
    u8 fadeDelayLength;
    u32 fadeTargetColor;
    u32 diffuseR : 5;
    u32 diffuseG : 5;
    u32 diffuseB : 5;
    u32 ambientR : 5;
    u32 ambientG : 5;
    u32 ambientB : 5;
    u32 padding_2C_30 : 2;
    u32 hide : 1;
    u32 partialDraw : 1;
    u32 alpha : 5;
    u32 padding_30_07 : 1;
    u32 padding_30_08 : 1;
    u32 flipH : 1;
    u32 flipV : 1;
    u32 hide2 : 1;
    u32 fadeActive : 1;
    u32 mosaicIntensity : 4;
    u32 padding_30_17 : 15;
};

typedef struct PokemonSpriteShadow {
    u16 plttSlot : 2;
    u16 shouldFollowX : 1;
    u16 shouldFollowY : 1;
    u16 isAffine : 1;
    u16 size : 2;
    u16 padding_00 : 9;
    s8 height;
    u8 padding_03;
    s16 x;
    s16 y;
    s16 xOffset;
    s16 yOffset;
} PokemonSpriteShadow;

struct Pokepic {
    u32 active : 1;
    u32 polygonId : 6;
    u32 needReloadChar : 1;
    u32 needReloadPltt : 1;
    u32 filler_00_09 : 23;
    PokepicTemplate template;
    PokepicTemplate templateBak;
    struct { s16 xCenter; s16 yCenter; int zCenter; s16 xOffset; s16 yOffset; int zOffset; s16 affineWidth; s16 affineHeight; u16 rotX; u16 rotY; u16 rotZ; u16 unk_1A; s16 xPivot; s16 yPivot; u8 xOffset2; u8 yOffset2; u8 width; u8 height; u8 fadeCur; u8 fadeEnd; u8 fadeDelayCounter; u8 fadeDelayLength; u32 fadeTargetColor; u32 diffuseR : 5; u32 diffuseG : 5; u32 diffuseB : 5; u32 ambientR : 5; u32 ambientG : 5; u32 ambientB : 5; u32 filler_2C_30 : 2; u32 hasVanished : 1; u32 visible : 1; u32 alpha : 5; u32 unk_30_07 : 1; u32 unk_30_08 : 1; u32 hflip : 1; u32 vflip : 1; u32 dontDraw : 1; u32 fadeActive : 1; u32 mosaic : 4; u32 filler_30_11 : 15; } drawParam;
    u8 animActive;
    u8 whichAnim;
    u8 animStepDelay;
    u8 whichAnimStep;
    u8 animLoopTimers[10];
    u8 filler_66[2];
    PokemonSpriteCallback *callback;
    PokemonSpriteShadow shadow;
    PokemonSpriteShadow shadowBak;
    SpriteAnimFrame animScript[10];
};

typedef struct CameraAngle {
    u16 x;
    u16 y;
    u16 z;
    u16 padding_06;
} CameraAngle;

typedef struct CameraLookAt {
    VecFx32 position;
    VecFx32 target;
    VecFx32 up;
} CameraLookAt;

typedef struct CameraPerspectiveProjection {
    fx32 sinFovY;
    fx32 cosFovY;
    fx32 aspectRatio;
    fx32 nearClip;
    fx32 farClip;
} CameraPerspectiveProjection;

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

typedef struct Camera {
    CameraPerspectiveProjection perspective;
    CameraLookAt lookAt;
    fx32 distance;
    CameraAngle angle;
    u8 projection;
    u16 fovY;
    VecFx32 prevTargetPos;
    const VecFx32 *targetPos;
    BOOL trackTargetX;
    BOOL trackTargetY;
    BOOL trackTargetZ;
    CameraPositionHistory *history;
} Camera;


void sub_020154C4(ParticleSystem *particleSystem, SPLEmitter *emitter);

enum TaskState {
    TASK_STATE_ACTIVE = 0,
    TASK_STATE_INACTIVE,
};

typedef struct CustomBgScrollContext CustomBgScrollContext;

void ov07_0221C448(BattleAnimSystem *system, SysTask *task);

typedef struct BufferManager {
    void *buffers[2];
    u8 writeBuffer;
    u8 mode;
    u8 padding[2];
} BufferManager;

typedef struct ValueLerpContext {
    s32 value;
    s32 data[4];
} ValueLerpContext;

typedef void (*VBlankDMAFunc)(void *);

typedef struct VBlankDMAController {
    SysTask *onVBlankTask;
    SysTask *postVBlankTask;
    BOOL doDMA;
    BOOL swapBuffers;
    VBlankDMAFunc dmaFunc;
    VBlankDMAFunc swapBufferFunc;
    void *param;
} VBlankDMAController;

struct CustomBgScrollContext {
    VBlankDMAController dmaController;
    BufferManager *bufferManager;
    u32 buffer1[192];
    u32 buffer2[192];
    void *offsetReg;
};

BOOL ov07_022222B4(XYTransformContext *ctx);

fx32 GF_SinDeg(u16 degrees);

void ov07_02232508(void *ptr);

typedef struct EmitterAnimationContext {
    int emitterID;
    s16 startDelay;
    s16 frames;
    int radius;
    Point2D offset;
    int mode;
    int startBattler;
    int endBattler;
    int frame;
    int skipFrames;
    int maxFrames;
    int timer;
    int angle;
    BOOL curve;
    ParticleSystem *particleSys;
    SPLEmitter *emitter;
    BattleAnimScriptFuncCommon common;
    BattleAnimSpriteInfo unk_58[4];
    XYTransformContext transforms[2];
    ValueLerpContext unused;
} EmitterAnimationContext;

BOOL ov07_022260DC(SPLEmitter *emitter);

static void ov07_022260F8(SysTask *task, void *param);

static void ov07_022260F8(SysTask *task, void *param) {
    EmitterAnimationContext *ctx = param;
    BOOL emitterActive = ov07_022260DC(ctx->emitter);

    if (ctx->timer < ctx->startDelay) {
        ctx->timer++;
        return;
    }

    if (ov07_022222B4(&ctx->transforms[0]) == 0 && emitterActive == 0) {
        sub_020154C4(ctx->particleSys, ctx->emitter);
        ov07_0221C448(ctx->common.battleAnimSys, task);
        ov07_02232508(ctx);
        ctx = 0L;
        return;
    } else {
        if ((ctx->skipFrames > ctx->frame || ctx->maxFrames < ctx->frame) && ctx->maxFrames != 0xFF) {
            return;
        }

        SPL_SetEmitterPositionX(ctx->emitter, ((ctx->transforms[0].x) * 172));
        SPL_SetEmitterPositionY(ctx->emitter, ((ctx->transforms[0].y) * 172));

        if (ctx->curve) {
            ctx->angle += 360 / (ctx->frames);
            SPL_SetEmitterPositionY(ctx->emitter, ((ctx->transforms[0].y) * 172) + GF_SinDeg(ctx->angle));
        }
    }
}

SysTask *ov07_0221C410(BattleAnimSystem *system, SysTaskFunc func, void *param);

u16 ov07_0221C468(BattleAnimSystem *system);

void ov07_02222268(XYTransformContext *ctx, s16 sx, s16 ex, s16 sy, s16 ey, u16 steps);

void ov07_022223F0(ValueLerpContext *ctx, s32 start, s32 end, u32 steps);

void ov07_02231B90(BattleAnimSystem *system, int battler, VecFx32 *pos);

void ov07_02231FE4(BattleAnimSystem *system, BattleAnimScriptFuncCommon *common);

void ov07_0222600C(BattleAnimSystem *system, EmitterAnimationContext *ctx);

void ov07_022261B4(BattleAnimSystem *system);

void ov07_022261B4(BattleAnimSystem *system) {
    EmitterAnimationContext *ctx = ov07_022324D8(system, sizeof(EmitterAnimationContext));

    ov07_02231FE4(system, &ctx->common);
    ov07_0222600C(system, ctx);

    int dir = ov07_02222004(system, ov07_0221C468(system));

    VecFx32 startPos, endPos;
    ov07_02231B90(system, ctx->startBattler, &startPos);
    ov07_02231B90(system, ctx->endBattler, &endPos);

    ov07_02222268(
        &ctx->transforms[0],
        ((startPos.x) / 172),
        ((endPos.x) / 172) + (ctx->offset.x * dir),
        ((startPos.y) / 172),
        ((endPos.y) / 172) + (ctx->offset.y * dir),
        ctx->frames);

    if (dir > 0) {
        ov07_022223F0(&ctx->unused, (((20) * 0xFFFF) / 360) * dir, (((130) * 0xFFFF) / 360) * dir, 10);
    } else {
        ov07_022223F0(&ctx->unused, (((90) * 0xFFFF) / 360) * dir, (((130) * 0xFFFF) / 360) * dir, 10);
    }

    for (int i = 0; i < ctx->skipFrames; i++) {
        ov07_022222B4(&ctx->transforms[0]);
    }

    if (ctx->maxFrames != 0xFF) {
        ctx->frame = ctx->maxFrames + 1;
    }

    SPL_SetEmitterPositionX(ctx->emitter, ((ctx->transforms[0].x) * 172));
    SPL_SetEmitterPositionY(ctx->emitter, ((ctx->transforms[0].y) * 172));

    ov07_0221C410(ctx->common.battleAnimSys, ov07_022260F8, ctx);
}

u16 ov07_0221C470(BattleAnimSystem *system);

ParticleSystem *ov07_0221C478(BattleAnimSystem *system);

s32 ov07_0221C4A8(BattleAnimSystem *system, int index);

void ov07_02231DD0(VecFx32 *pos);

void ov07_022262E8(BattleAnimSystem *system);

void ov07_022262E8(BattleAnimSystem *system) {
    EmitterAnimationContext *ctx = ov07_022324D8(system, sizeof(EmitterAnimationContext));
    ov07_02231FE4(system, &ctx->common);

    ctx->emitterID = ov07_0221C4A8(system, 0);
    ctx->mode = ov07_0221C4A8(system, 1);

    int type = ov07_0221C4A8(system, 2);

    ctx->frames = ov07_0221C4A8(system, 3);
    ctx->startDelay = ov07_0221C4A8(system, 4);
    ctx->timer = 0;

    int params = ov07_0221C4A8(system, 5);

    ctx->frame = 0;
    ctx->skipFrames = ((params & 0xFFFF0000) >> 16);
    ctx->maxFrames = ((params) & 0x0000FFFF);

    if (ctx->skipFrames == 0) {
        ctx->skipFrames = 0;
    }

    if (ctx->maxFrames == 0) {
        ctx->maxFrames = 0xFF;
    }

    ctx->emitter = ov07_0221C494(system, ctx->emitterID);
    ctx->particleSys = ov07_0221C478(system);

    if (ctx->mode == 0) {
        ctx->startBattler = ov07_0221C468(system);
        ctx->endBattler = ov07_0221C468(system);
    } else {
        ctx->startBattler = ov07_0221C470(system);
        ctx->endBattler = ov07_0221C470(system);
    }

    if (ctx->emitter == 0L) {
        ((0) ? (void)0 : GF_AssertFail());
    }

    VecFx32 startPos, endPos;
    ov07_02231B90(system, ctx->startBattler, &startPos);
    ov07_02231B90(system, ctx->endBattler, &endPos);

    if (type == 0) {
        ov07_02231DD0(&startPos);
        startPos.x = endPos.x;
    } else {
        ov07_02231DD0(&endPos);
        endPos.x = startPos.x;
    }

    ov07_02222268(
        &ctx->transforms[0],
        ((startPos.x) / 172),
        ((endPos.x) / 172),
        ((startPos.y) / 172),
        ((endPos.y) / 172),
        ctx->frames);

    for (int i = 0; i < ctx->skipFrames; i++) {
        ov07_022222B4(&ctx->transforms[0]);
    }

    if (ctx->maxFrames != 0xFF) {
        ctx->frame = ctx->maxFrames + 1;
    }

    SPL_SetEmitterPositionX(ctx->emitter, ((ctx->transforms[0].x) * 172));
    SPL_SetEmitterPositionY(ctx->emitter, ((ctx->transforms[0].y) * 172));

    ov07_0221C410(ctx->common.battleAnimSys, ov07_022260F8, ctx);
}

BOOL ov07_02222384(XYTransformContext *ctx, XYTransformContext *revs);

static void ov07_0222647C(SysTask *task, void *param);

static void ov07_0222647C(SysTask *task, void *param) {
    EmitterAnimationContext *ctx = param;
    BOOL emitterActive = ov07_022260DC(ctx->emitter);

    if (ov07_02222384(&ctx->transforms[0], &ctx->transforms[1]) == 0 && emitterActive == 0) {
        sub_020154C4(ctx->particleSys, ctx->emitter);
        ov07_0221C448(ctx->common.battleAnimSys, task);
        ov07_02232508(ctx);
        ctx = 0L;
        return;
    } else {
        SPL_SetEmitterPositionX(ctx->emitter, ((ctx->transforms[0].x) * 172));
        SPL_SetEmitterPositionY(ctx->emitter, ((ctx->transforms[0].y) * 172));
    }
}

void ov07_02222338(XYTransformContext *linear, XYTransformContext *revs, s16 sx, s16 ex, s16 sy, s16 ey, u16 frames, fx32 arcRadius);

void ov07_022264E0(BattleAnimSystem *system);

void ov07_022264E0(BattleAnimSystem *system) {
    EmitterAnimationContext *ctx = ov07_022324D8(system, sizeof(EmitterAnimationContext));

    ov07_02231FE4(system, &ctx->common);
    ov07_0222600C(system, ctx);

    int dir = ov07_02222004(system, ov07_0221C468(system));

    VecFx32 startPos, endPos;
    ov07_02231B90(system, ctx->startBattler, &startPos);
    ov07_02231B90(system, ctx->endBattler, &endPos);
    ov07_02222338(
        &ctx->transforms[0],
        &ctx->transforms[1],
        ((startPos.x) / 172),
        ((endPos.x) / 172) + (ctx->offset.x * dir),
        ((startPos.y) / 172),
        ((endPos.y) / 172) + (ctx->offset.y * dir),
        ctx->frames,
        ctx->radius * -((fx32)0x0000000000001000L));

    if (dir > 0) {
        ov07_022223F0(&ctx->unused, (((20) * 0xFFFF) / 360) * dir, (((130) * 0xFFFF) / 360) * dir, 10);
    } else {
        ov07_022223F0(&ctx->unused, (((90) * 0xFFFF) / 360) * dir, (((130) * 0xFFFF) / 360) * dir, 10);
    }

    for (int i = 0; i < ctx->skipFrames; i++) {
        ov07_02222384(&ctx->transforms[0], &ctx->transforms[1]);
    }

    if (ctx->maxFrames != 0xFF) {
        ctx->frame = ctx->maxFrames + 1;
    }

    SPL_SetEmitterPositionX(ctx->emitter, ((ctx->transforms[0].x) * 172));
    SPL_SetEmitterPositionY(ctx->emitter, ((ctx->transforms[0].y) * 172));

    ov07_0221C410(ctx->common.battleAnimSys, ov07_0222647C, ctx);
}

BOOL ov07_02222180(XYTransformContext *ctx);

typedef struct EmitterRevolutionContext {
    int emitterID;
    int sx;
    int sy;
    int ex;
    int ey;
    int rx;
    int ry;
    int frames;
    int mode;
    int battler;
    int unused0[3];
    ParticleSystem *particleSys;
    SPLEmitter *emitter;
    BattleAnimScriptFuncCommon common;
    XYTransformContext revs;
    VecFx32 sLotoId;
    VecFx32 battlerPos;
} EmitterRevolutionContext;

static void ov07_02226628(SysTask *task, void *param);

static void ov07_02226628(SysTask *task, void *param) {
    EmitterRevolutionContext *ctx = param;
    BOOL emitterActive = ov07_022260DC(ctx->emitter);

    if (ov07_02222180(&ctx->revs) == 0 && emitterActive == 0) {
        sub_020154C4(ctx->particleSys, ctx->emitter);
        ov07_0221C448(ctx->common.battleAnimSys, task);
        Heap_Free(ctx);
    } else {
        VecFx32 emitterPos;
        emitterPos.x = ctx->battlerPos.x + ((ctx->revs.x) * 172);
        emitterPos.y = ctx->battlerPos.y + ((ctx->revs.y) * 172);

        SPL_SetEmitterPositionX(ctx->emitter, emitterPos.x);
        SPL_SetEmitterPositionY(ctx->emitter, emitterPos.y);
    }
}

void ov07_022220FC(XYTransformContext *ctx, u16 sx, u16 ex, u16 sy, u16 ey, fx32 rx, fx32 ry, int steps);

void ov07_02226698(BattleAnimSystem *system);

void ov07_02226698(BattleAnimSystem *system) {
    EmitterRevolutionContext *ctx = ov07_022324D8(system, sizeof(EmitterRevolutionContext));
    ov07_02231FE4(system, &ctx->common);

    ctx->emitterID = ov07_0221C4A8(system, 0);
    ctx->sx = ov07_0221C4A8(system, 1);
    ctx->ex = ov07_0221C4A8(system, 2);
    ctx->sy = ov07_0221C4A8(system, 3);
    ctx->ey = ov07_0221C4A8(system, 4);
    ctx->rx = ov07_0221C4A8(system, 5);
    ctx->ry = ov07_0221C4A8(system, 6);
    ctx->frames = ov07_0221C4A8(system, 7);
    ctx->mode = ov07_0221C4A8(system, 8);

    if (ctx->mode == 0) {
        ctx->battler = ov07_0221C468(system);
    } else {
        ctx->battler = ov07_0221C470(system);
    }

    ov07_02231B90(system, ctx->battler, &ctx->battlerPos);

    ctx->emitter = ov07_0221C494(system, ctx->emitterID);
    ctx->particleSys = ov07_0221C488(system, ov07_0221C4A8(system, 9));

    ov07_022220FC(
        &ctx->revs,
        (((ctx->sx) * 0xFFFF) / 360),
        (((ctx->ex) * 0xFFFF) / 360),
        (((ctx->sy) * 0xFFFF) / 360),
        (((ctx->ey) * 0xFFFF) / 360),
        ctx->rx * ((fx32)0x0000000000001000L),
        ctx->ry * ((fx32)0x0000000000001000L),
        ctx->frames);

    ov07_02222180(&ctx->revs);

    VecFx32 startPos;
    startPos.x = ctx->battlerPos.x + ((ctx->revs.x) * 172);
    startPos.y = ctx->battlerPos.y + ((ctx->revs.y) * 172);

    SPL_SetEmitterPositionX(ctx->emitter, startPos.x);
    SPL_SetEmitterPositionY(ctx->emitter, startPos.y);

    ov07_0221C410(ctx->common.battleAnimSys, ov07_02226628, ctx);
}

typedef struct OffsetAndAnimateSpriteContext {
    BattleAnimScriptFuncCommon common;
    ManagedSprite *sprite;
} OffsetAndAnimateSpriteContext;

static void ov07_02226804(SysTask *task, void *param);

static void ov07_02226804(SysTask *task, void *param) {
    OffsetAndAnimateSpriteContext *ctx = param;

    if (!ManagedSprite_IsAnimated(ctx->sprite)) {
        Sprite_DeleteAndFreeResources(ctx->sprite);
        ov07_0221C448(ctx->common.battleAnimSys, task);
        Heap_Free(ctx);
        return;
    }

    ManagedSprite_TickFrame(ctx->sprite);
    SpriteSystem_DrawSprites(ctx->common.primarySpriteManager);
}

void ov07_02226838(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite);

void ov07_02226838(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite) {
    OffsetAndAnimateSpriteContext *ctx = ov07_022324D8(system, sizeof(OffsetAndAnimateSpriteContext));
    ov07_02231FE4(system, &ctx->common);

    ctx->sprite = sprite;

    s16 x = ov07_0221C4A8(system, 0);
    s16 y = ov07_0221C4A8(system, 1);
    ManagedSprite_OffsetPositionXY(sprite, x, y);

    ov07_0221C410(ctx->common.battleAnimSys, ov07_02226804, ctx);
}
