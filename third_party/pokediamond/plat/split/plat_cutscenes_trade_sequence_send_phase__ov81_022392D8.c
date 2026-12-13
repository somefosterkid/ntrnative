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

void TradeSendPhase_Init3DScene(TradeSendPhase *tsPhase)
{
    NNSGfdTexKey texKey;
    NNSGfdPlttKey plttKey;

    NNS_G3dInit();

    G3X_InitMtxStack();
    G3X_SetShading(GX_SHADING_TOON);
    G3X_AntiAlias(1);

    G3X_AlphaTest(0, 0);
    G3X_AlphaBlend(1);
    G3X_SetClearColor(GX_RGB(0, 0, 0), 0, 0x7fff, 63, 0);
    G3_SwapBuffers(GX_SORTMODE_AUTO, GX_BUFFERMODE_W);
    G3_ViewPort(0, 0, 255, 191);

    NNS_GfdInitFrmTexVramManager(1, 1);
    NNS_GfdInitFrmPlttVramManager(0x4000, 1);

    texKey = NNS_GfdAllocTexVram(0x4000, 0, 0);
    plttKey = NNS_GfdAllocPlttVram(0x80, 0, NNS_GFD_ALLOC_FROM_LOW);

    PokemonSpriteManager_SetCharBaseAddrAndSize(tsPhase->spriteManager, NNS_GfdGetTexKeyAddr(texKey), NNS_GfdGetTexKeySize(texKey));
    PokemonSpriteManager_SetPlttBaseAddrAndSize(tsPhase->spriteManager, NNS_GfdGetPlttKeyAddr(plttKey), NNS_GfdGetPlttKeySize(plttKey));
}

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
