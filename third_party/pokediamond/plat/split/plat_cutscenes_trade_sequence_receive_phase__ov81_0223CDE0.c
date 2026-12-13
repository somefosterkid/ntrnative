#include <nitro.h>
#include <string.h>

#include "struct_defs/sprite_animation_frame.h"

#include "cutscenes/trade_sequence/3d_scene.h"
#include "cutscenes/trade_sequence/main.h"

#include "bg_window.h"
#include "enums.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "narc.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "text.h"
#include "unk_0202419C.h"

#include "res/text/bank/trade.h"

#define BALL_GRAVITY        -1920
#define BALL_ROTATION_SPEED 384
#define BALL_FLOOR_Y        (int)0xffff5000

#define BALL_INITIAL_ROTATION_SPEED 4096
#define BALL_FADE_IN_DURATION       20

#define BALL_REST_Y 77824

typedef struct TradeReceivePhase {
    TradeSequenceData *sequenceData;
    int subStepCounter;
    int timer;
    BOOL fanfarePlaying;
    PokemonSpriteManager *spriteManager;
    PokemonSprite *pokemonSprite;
    SpriteAnimFrame animFrames[10];
    Sprite *sprites[2];
    SpriteAnimResources animResources;
    BgConfig *bgConfig;
    Window window;
    String *string0;
    String *string1;
    Trade3DScene *scene;
    Trade3DModel *model;
    SysTask *task0;
    SysTask *task1;
    NARC *pokeDataNarc;
} TradeReceivePhase;

typedef struct BrightnessAnimState {
    TradeReceivePhase *phase;
    fx32 currentValue;
    fx32 targetValue;
    fx32 step;
    int framesRemaining;
} BrightnessAnimState;

typedef struct BallOpenState {
    SysTask **taskHandle;
    int subState;
    void *phase;
    int timer;
    Trade3DScene *scene;
    Trade3DModel *model;
    fx32 currentAlpha;
    fx32 alphaStep;
    int alphaFrames;
    VecFx32 position;
    fx32 velocityY;
    VecFx16 rotation;
    fx16 rotationSpeed;
    fx16 rotationSpeedStep;
    fx16 targetRotationSpeed;
    int rotationTransitionFrames;
} BallOpenState;

void TradeReceivePhase_Tick(TradeReceivePhase *trPhase);
int TradeReceivePhase_InitGraphics(TradeReceivePhase *trPhase, int *unused);
int TradeReceivePhase_Animate(TradeReceivePhase *trPhase, int *subStepCounter);
int TradeReceivePhase_RevealPokemon(TradeReceivePhase *trPhase, int *subStepCounter);
int TradeReceivePhase_ShowMessage(TradeReceivePhase *trPhase, int *subStepCounter);
BOOL TradeReceivePhase_IsTimerAndFanfareDone(TradeReceivePhase *trPhase, int timerTarget);
void TradeReceivePhase_Init3DScene(TradeReceivePhase *trPhase);
PokemonSprite *TradeReceivePhase_CreatePokemonSprite(TradeReceivePhase *trPhase);
void TradeReceivePhase_CreateBallSprites(TradeReceivePhase *trPhase);
void TradeReceivePhase_DeleteBallSprites(TradeReceivePhase *trPhase);
void BrightnessAnimState_Start(TradeReceivePhase *trPhase, int startValue, int targetValue, int duration);
BOOL TradeReceivePhase_IsBrightnessAnimDone(TradeReceivePhase *trPhase);
void TradeReceivePhase_FreeBrightnessAnimState(TradeReceivePhase *trPhase);
void BrightnessAnimState_Task(SysTask *unused, void *param);
void BallOpenState_Start(TradeReceivePhase *trPhase, SysTask **task);
void BallOpenState_Free(SysTask *task);
void BallOpenState_UpdateRotation(BallOpenState *boState);
void BallOpenState_SetRotationTarget(BallOpenState *boState, fx32 targetSpeed, int duration);
void BallOpenState_Task(SysTask *task, void *param);

void *TradeReceivePhase_New(TradeSequenceData *sequenceData);

void TradeReceivePhase_Free(void *param);

BOOL TradeReceivePhase_Run(void *param, int *state);

void TradeReceivePhase_Tick(TradeReceivePhase *trPhase);

int TradeReceivePhase_InitGraphics(TradeReceivePhase *trPhase, int *unused);

int TradeReceivePhase_Animate(TradeReceivePhase *trPhase, int *subStepCounter);

int TradeReceivePhase_RevealPokemon(TradeReceivePhase *trPhase, int *subStepCounter);

int TradeReceivePhase_ShowMessage(TradeReceivePhase *trPhase, int *subStepCounter);

BOOL TradeReceivePhase_IsTimerAndFanfareDone(TradeReceivePhase *trPhase, int timerTarget);

void TradeReceivePhase_Init3DScene(TradeReceivePhase *trPhase);

PokemonSprite *TradeReceivePhase_CreatePokemonSprite(TradeReceivePhase *trPhase);

void TradeReceivePhase_CreateBallSprites(TradeReceivePhase *trPhase);

void TradeReceivePhase_DeleteBallSprites(TradeReceivePhase *trPhase);

void BrightnessAnimState_Start(TradeReceivePhase *trPhase, int startValue, int targetValue, int duration);

BOOL TradeReceivePhase_IsBrightnessAnimDone(TradeReceivePhase *trPhase);

void TradeReceivePhase_FreeBrightnessAnimState(TradeReceivePhase *trPhase);

void BrightnessAnimState_Task(SysTask *unused, void *param);

void BallOpenState_Start(TradeReceivePhase *trPhase, SysTask **task);

void BallOpenState_Free(SysTask *task)
{
    if (task) {
        BallOpenState *boState = SysTask_GetParam(task);

        *(boState->taskHandle) = NULL;
        Heap_Free(boState);
        SysTask_Done(task);
    }
}

void BallOpenState_UpdateRotation(BallOpenState *boState)
{
    if (boState->rotationTransitionFrames) {
        boState->rotationSpeed += boState->rotationSpeedStep;

        if (--(boState->rotationTransitionFrames) == 0) {
            boState->rotationSpeed = boState->targetRotationSpeed;
        }
    }

    boState->rotation.y += boState->rotationSpeed;
    Trade3DModel_SetRotation(boState->model, &(boState->rotation));
}

void BallOpenState_SetRotationTarget(BallOpenState *boState, fx32 targetSpeed, int duration)
{
    if (duration) {
        boState->rotationSpeedStep = (targetSpeed - boState->rotationSpeed) / duration;
        boState->rotationTransitionFrames = duration;
    }
}

void BallOpenState_Task(SysTask *task, void *param)
{
    BallOpenState *boState = param;

    BallOpenState_UpdateRotation(boState);

    switch (boState->subState) {
    case 0:
        if (boState->alphaFrames) {
            boState->currentAlpha += boState->alphaStep;
            boState->alphaFrames--;
            Trade3DModel_SetAlpha(boState->model, boState->currentAlpha >> 12);
        } else {
            Trade3DModel_SetAlpha(boState->model, 31);
            boState->subState++;
        }
        break;
    case 1:
        BallOpenState_SetRotationTarget(boState, BALL_ROTATION_SPEED, 30);
        boState->timer = 0;
        boState->subState++;
        break;
    case 2:
        if (++(boState->timer) > 10) {
            boState->velocityY = 0;
            boState->subState++;
        }
        break;
    case 3:
        boState->position.y += boState->velocityY;
        boState->velocityY += BALL_GRAVITY;

        Trade3DModel_SetPosition(boState->model, &(boState->position));

        if (boState->position.y < BALL_FLOOR_Y) {
            Sound_PlayEffect(SEQ_SE_DP_KON_sseq);
            boState->velocityY *= -1;

            BrightnessAnimState_Start(boState->phase, 0, 16, 8);
            boState->subState++;
        }
        break;
    case 4:
        boState->position.y += boState->velocityY;

        if (boState->position.y >= BALL_REST_Y) {
            boState->position.y = BALL_REST_Y;
        }

        Trade3DModel_SetPosition(boState->model, &(boState->position));

        if (boState->position.y == BALL_REST_Y) {
            boState->subState++;
        }
        break;
    case 5:
        if (TradeReceivePhase_IsBrightnessAnimDone(boState->phase)) {
            BallOpenState_Free(task);
        }
    }
}
