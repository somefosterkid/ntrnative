#include <nitro.h>
#include <string.h>

#include "struct_defs/sprite_animation_frame.h"

#include "cutscenes/trade_sequence/3d_scene.h"
#include "cutscenes/trade_sequence/main.h"

#include "bg_window.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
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

typedef struct TradeSendPhase {
    TradeSequenceData *sequenceData;
    int subStepCounter;
    int timer;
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
} TradeSendPhase;

typedef struct BrightnessAnimState {
    TradeSendPhase *phase;
    fx32 currentValue;
    fx32 targetValue;
    fx32 step;
    int framesRemaining;
} BrightnessAnimState;

typedef struct BallBounceState {
    TradeSendPhase *phase;
    Trade3DModel *model;
    VecFx32 position;
    VecFx16 rotation;
    fx32 velocityY;
    int bounceCount;
    BOOL settled;
    int settleTimer;
    fx16 spinSpeed;
} BallBounceState;

void TradeSendPhase_Tick(TradeSendPhase *tsPhase);
int TradeSendPhase_InitGraphics(TradeSendPhase *tsPhase, int *unused);
int TradeSendPhase_RevealSprite(TradeSendPhase *tsPhase, int *subStepCounter);
int TradeSendPhase_ShowPokemonInfo(TradeSendPhase *tsPhase, int *subStepCounter);
int TradeSendPhase_ThrowBall(TradeSendPhase *tsPhase, int *subStepCounter);
void TradeSendPhase_Init3DScene(TradeSendPhase *tsPhase);
PokemonSprite *TradeSendPhase_CreatePokemonSprite(TradeSendPhase *tsPhase);
void TradeSendPhase_CreateBallSprites(TradeSendPhase *tsPhase);
void TradeSendPhase_DeleteBallSprites(TradeSendPhase *tsPhase);
void BrightnessAnimState_Start(TradeSendPhase *tsPhase, int startValue, int targetValue, int duration);
BOOL TradeSendPhase_IsBrightnessAnimDone(TradeSendPhase *tsPhase);
void TradeSendPhase_FreeBrightnessAnimState(TradeSendPhase *tsPhase);
void BrightnessAnimState_Task(SysTask *task, void *param);
void BallBounceState_Start(TradeSendPhase *tsPhase);
BOOL TradeSendPhase_IsBallBounceDone(TradeSendPhase *tsPhase);
int TradeSendPhase_GetBounceCount(TradeSendPhase *tsPhase);
void BallBounceState_Free(TradeSendPhase *tsPhase);
void BallBounceState_Task(SysTask *task, void *param);

void *TradeSendPhase_New(TradeSequenceData *sequenceData);

void TradeSendPhase_Free(void *param);

BOOL TradeSendPhase_Run(void *param, int *state);

void TradeSendPhase_Tick(TradeSendPhase *tsPhase);

int TradeSendPhase_InitGraphics(TradeSendPhase *tsPhase, int *unused);

int TradeSendPhase_RevealSprite(TradeSendPhase *tsPhase, int *subStepCounter);

int TradeSendPhase_ShowPokemonInfo(TradeSendPhase *tsPhase, int *subStepCounter);

int TradeSendPhase_ThrowBall(TradeSendPhase *tsPhase, int *subStepCounter);

void TradeSendPhase_Init3DScene(TradeSendPhase *tsPhase);

PokemonSprite *TradeSendPhase_CreatePokemonSprite(TradeSendPhase *tsPhase);

void TradeSendPhase_CreateBallSprites(TradeSendPhase *tsPhase);

void TradeSendPhase_DeleteBallSprites(TradeSendPhase *tsPhase);

void BrightnessAnimState_Start(TradeSendPhase *tsPhase, int startValue, int targetValue, int duration);

BOOL TradeSendPhase_IsBrightnessAnimDone(TradeSendPhase *tsPhase);

void TradeSendPhase_FreeBrightnessAnimState(TradeSendPhase *tsPhase);

void BrightnessAnimState_Task(SysTask *task, void *param);

void BallBounceState_Start(TradeSendPhase *tsPhase);

BOOL TradeSendPhase_IsBallBounceDone(TradeSendPhase *tsPhase);

int TradeSendPhase_GetBounceCount(TradeSendPhase *tsPhase);

void BallBounceState_Free(TradeSendPhase *tsPhase);

void BallBounceState_Task(SysTask *task, void *param)
{
    BallBounceState *bbState = param;

    if (bbState->settled == 0) {
        bbState->position.y += bbState->velocityY;

        if (bbState->velocityY >= 0) {
            bbState->velocityY += -1920;
        } else {
            bbState->velocityY += -1920;

            if (bbState->position.y <= -16384) {
                bbState->position.y = -16384;
                bbState->velocityY = -((bbState->velocityY * 44) / 100);

                if (bbState->velocityY < 4000) {
                    bbState->settled = 1;
                }

                Sound_PlayEffect(SEQ_SE_DP_KON_sseq);
                bbState->bounceCount++;

                switch (bbState->bounceCount) {
                case 1:
                    bbState->spinSpeed = 176;
                    break;
                case 3:
                    bbState->spinSpeed += 80;
                    break;
                }
            }
        }
    }

    bbState->rotation.x += bbState->spinSpeed;
    bbState->rotation.z -= bbState->spinSpeed;

    Trade3DModel_SetRotation(bbState->model, &(bbState->rotation));

    bbState->position.x += (bbState->spinSpeed * 5);
    bbState->position.z += (bbState->spinSpeed * 5);

    Trade3DModel_SetPosition(bbState->model, &(bbState->position));

    if (bbState->settled) {
        bbState->spinSpeed -= 14;

        if (++(bbState->settleTimer) > 30) {
            BallBounceState_Free(bbState->phase);
        }
    }
}
