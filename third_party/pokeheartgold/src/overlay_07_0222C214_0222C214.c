#include "global.h"

#include "battle/battler_sprite_context.h"
#include "overlay_07_battle_anim_funcs.h"
#include "sprite_system.h"
#include "overlay_07_battle_anim_system.h"
#include "filesystem_files_def.h"
#include "struct_defs/resdat_narc_structs.h"
#include "overlay_07_battle_anim_common.h"
#include "bg_window.h"
#include "pokepic.h"
#include "overlay_41_sprite_resource_collection.h"
#include "camera.h"
#include "library/spl_particle.h"
#include "library/spl_resource.h"
#include "library/spl_emitter.h"
#include "library/spl_texture.h"
#include "library/spl_manager.h"
#include "particle_system.h"
#include "overlay_07_bg_scroll_context.h"
#include "overlay_07_value_lerp_context.h"
#include "sav_chatot.h"
#include "overlay_07_battle_anim_context.h"
#include "overlay_07_battle_bg_anim.h"
#include "overlay_07_battle_anim_tracking.h"

struct KinesisSpoon;

struct ManagedSprite;

struct ValueLerpContext;

struct XYTransformContext;

enum XYTransformParam {
    XY_PARAM_STEPS = 0,
    XY_PARAM_STEP_SIZE,
    XY_PARAM_STEP_SIZE_X = 1,
    XY_PARAM_STEP_SIZE_Y,
    XY_PARAM_CUR_X,
    XY_PARAM_CUR_Y,

    XY_PARAM_SHAKE_COUNTER = 0,
    XY_PARAM_SHAKE_INTERVAL,
    XY_PARAM_SHAKE_REMAINING,
    XY_PARAM_SHAKE_CYCLE,
    XY_PARAM_SHAKE_EXTENT_X,
    XY_PARAM_SHAKE_EXTENT_Y,
    XY_PARAM_SHAKE_PREV_X,
    XY_PARAM_SHAKE_PREV_Y,

    XY_PARAM_REV_STEPS = 0,
    XY_PARAM_REV_CUR_X,
    XY_PARAM_REV_RADIUS_X,
    XY_PARAM_REV_CUR_Y,
    XY_PARAM_REV_RADIUS_Y,
    XY_PARAM_REV_STEP_SIZE_X,
    XY_PARAM_REV_STEP_SIZE_Y,
};

void ov07_0222212C(XYTransformContext *ctx, u16 sx, u16 ex, u16 sy, u16 ey, fx32 rx, fx32 ry, u16 stepSizeX);

BOOL ov07_02222180(XYTransformContext *ctx);

void ov07_02222494(ValueLerpContext *ctx, u16 start, u16 end, fx32 amplitude, u32 steps);

BOOL ov07_022224AC(ValueLerpContext *ctx);

typedef struct KinesisSpoon {
    ManagedSprite *sprite;
    XYTransformContext revs;
    ValueLerpContext cosWave;
    s16 revStepSizeX;
    s16 posX;
    s16 posY;
    int state;
    BOOL active;
} KinesisSpoon;

enum KinesisSpoonState {
    KINESIS_SPOON_STATE_INIT_REVS = 0,
    KINESIS_SPOON_STATE_REV,
    KINESIS_SPOON_STATE_DONE,
};

BOOL ov07_0222C214(KinesisSpoon *spoon);

BOOL ov07_0222C214(KinesisSpoon *spoon)
{
    if (spoon->active == 0 ) {
        return 1 ;
    }

    switch (spoon->state) {
    case KINESIS_SPOON_STATE_INIT_REVS:
    case KINESIS_SPOON_STATE_REV:
        if (ov07_02222180(&spoon->revs)) {
            ov07_022224AC(&spoon->cosWave);
            spoon->revs.data[XY_PARAM_REV_STEP_SIZE_X] = spoon->revStepSizeX + spoon->cosWave.value;
            ManagedSprite_SetPositionXY(spoon->sprite, spoon->posX + spoon->revs.x, spoon->posY + spoon->revs.y);
        } else {
            if (spoon->state < KINESIS_SPOON_STATE_REV) {
                if (spoon->state == KINESIS_SPOON_STATE_INIT_REVS) {
                    ov07_0222212C(
                        &spoon->revs,
                        spoon->revs.data[XY_PARAM_REV_CUR_X],
                        (((180) * 0xFFFF) / 360) ,
                        spoon->revs.data[XY_PARAM_REV_CUR_X],
                        (((180) * 0xFFFF) / 360) ,
                        spoon->revs.data[XY_PARAM_REV_RADIUS_X],
                        spoon->revs.data[XY_PARAM_REV_RADIUS_Y],
                        (((10) * 0xFFFF) / 360) );
                }

                ov07_02222494(
                    &spoon->cosWave,
                    (((0) * 0xFFFF) / 360) ,
                    (((360) * 0xFFFF) / 360) ,
                    -((fx32) 0x0000000000001000L) ,
                    spoon->revs.data[XY_PARAM_REV_STEPS]);
            }

            spoon->state++;
        }
        break;
    case KINESIS_SPOON_STATE_DONE:
        return 0 ;
    }

    return 1 ;
}

struct BattleAnimContext;

struct BattleAnimScriptLoop;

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

struct KinesisSpriteContext;

struct SelectedPaletteData;

struct ParticleSystem;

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

typedef struct KinesisSpriteContext {
    BattleAnimSystem *battleAnimSys;
    SpriteSystem *spriteSys;
    SpriteManager *spriteMan;
    KinesisSpoon spoon;
    KinesisSpoon extraSpoons[2 ];
    int state;
    int delay;
    int activeSpoon;
    int spoonAlpha;
} KinesisSpriteContext;

enum KinesisSpriteState {
    KINESIS_SPRITE_STATE_INIT = 0,
    KINESIS_SPRITE_STATE_FADE_IN_SPOONS,
    KINESIS_SPRITE_STATE_FIX_ALPHA,
    KINESIS_SPRITE_STATE_MOVE_SPOONS,
    KINESIS_SPRITE_STATE_ANIMATE_SPOON,
    KINESIS_SPRITE_STATE_FADE_OUT_SPOONS,
    KINESIS_SPRITE_STATE_CLEANUP,
};

void ov07_0222C1FC(ManagedSprite **sprite);

void ov07_0222C208(ManagedSprite **sprite, BOOL draw);

void ov07_0222C2D4(SysTask *task, void *param);

void ov07_0222C2D4(SysTask *task, void *param)
{
    KinesisSpriteContext *ctx = param;
    int i;

    switch (ctx->state) {
    case KINESIS_SPRITE_STATE_INIT:
        ov07_0222C214(&ctx->spoon);
        ctx->state++;
        break;
    case KINESIS_SPRITE_STATE_FADE_IN_SPOONS:
        ctx->spoonAlpha += 1 * 10 ;
        G2_ChangeBlendAlpha(
            ctx->spoonAlpha / 10 ,
            31 - (ctx->spoonAlpha / 10 ));

        if (ctx->spoonAlpha >= 31 * 10 ) {
            ManagedSprite_SetOamMode(ctx->spoon.sprite, GX_OAM_MODE_NORMAL);

            ctx->state++;
        }
        break;
    case KINESIS_SPRITE_STATE_FIX_ALPHA:
        G2_ChangeBlendAlpha(-1 , -1 );
        ctx->state++;
        break;
    case KINESIS_SPRITE_STATE_MOVE_SPOONS: {
        if (ctx->delay <= 0) {
            ctx->extraSpoons[ctx->activeSpoon].active = 1 ;
            ManagedSprite_SetDrawFlag(ctx->extraSpoons[ctx->activeSpoon].sprite, 1 );
            ctx->activeSpoon++;
            ctx->delay = 8 ;
        }

        if (ctx->activeSpoon < 2 ) {
            ctx->delay--;
        }

        BOOL anyActive = ov07_0222C214(&ctx->spoon);

        for (i = 0; i < 2 ; i++) {
            BOOL active = ov07_0222C214(&ctx->extraSpoons[i]);
            if (active == 0 ) {
                ov07_0222C208(&ctx->extraSpoons[i].sprite, 0 );
            }

            anyActive |= active;
        }

        if (anyActive == 0 ) {
            ctx->state++;
        }
        break;
    }
    case KINESIS_SPRITE_STATE_ANIMATE_SPOON:
        ManagedSprite_TickFrame(ctx->spoon.sprite);

        if (Sprite_IsAnimated(ctx->spoon.sprite->sprite) == 0 ) {
            ManagedSprite_SetOamMode(ctx->spoon.sprite, GX_OAM_MODE_XLU);
            ctx->state++;
        }
        break;
    case KINESIS_SPRITE_STATE_FADE_OUT_SPOONS:
        ctx->spoonAlpha -= 1 * 10 ;
        G2_ChangeBlendAlpha(
            ctx->spoonAlpha / 10 ,
            31 - (ctx->spoonAlpha / 10 ));

        if (ctx->spoonAlpha <= 0) {
            ctx->state++;
        }
        break;
    case KINESIS_SPRITE_STATE_CLEANUP:
        for (i = 0; i < 2 ; i++) {
            ov07_0222C1FC(&ctx->extraSpoons[i].sprite);
        }

        Sprite_DeleteAndFreeResources(ctx->spoon.sprite);
        ov07_0221C448(ctx->battleAnimSys, task);
        Heap_Free(ctx);

        return;
    }

    SpriteSystem_DrawSprites(ctx->spriteMan);
}
