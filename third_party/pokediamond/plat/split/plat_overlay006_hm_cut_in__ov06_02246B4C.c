#include "overlay006/hm_cut_in.h"

#include <nitro/fx/fx.h>
#include <nitro/fx/fx_const.h>
#include <nitro/types.h>

#include "constants/heap.h"

#include "struct_decls/map_object.h"

#include "field/field_system.h"
#include "overlay005/ov5_021F0EB0.h"

#include "bg_window.h"
#include "character_sprite.h"
#include "field_message.h"
#include "fx_util.h"
#include "gx_layers.h"
#include "heap.h"
#include "map_object.h"
#include "math_util.h"
#include "narc.h"
#include "overworld_anim_manager.h"
#include "palette.h"
#include "player_avatar.h"
#include "pokemon.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "sys_task.h"
#include "sys_task_manager.h"

typedef struct HMCutIn {
    int state;
    int isFinished;
    int subState;
    int playerGender;
    BOOL updateSprites;
    int windParticlesAnimState; // 2 = active; 1 = inactive
    BOOL screenFaded;
    BOOL forceDrawPlayerSprite;
    u32 _1; // assigned, but never used
    u16 bg0Priority;
    u16 bg3Priority;
    int _2; // unused
    BOOL updateWindow;
    u32 window;
    u32 planeMaskInside;
    BOOL effectInside;
    u32 planeMaskOutside;
    BOOL effectOutside;
    fx32 windowX1;
    fx32 windowX2;
    fx32 windowY1;
    fx32 windowY2;
    fx32 windowDelta;
    fx32 pokemonSpriteDeltaX;
    Pokemon *mon;
    FieldSystem *fieldSystem;
    NNSG2dScreenData *g2dScreenData;
    NNSG2dCharacterData *g2dCharData;
    NNSG2dPaletteData *g2dPaletteData;
    SpriteList *spriteList;
    G2dRenderer g2dRenderer;
    SpriteResourceCollection *charLocation;
    SpriteResourceCollection *paletteLocation;
    SpriteResourceCollection *cellLocation;
    SpriteResourceCollection *animLocation;
    SpriteResource *charSource[4];
    SpriteResource *paletteSource[3];
    SpriteResource *cellSource[4];
    SpriteResource *animSource[2];
    OverworldAnimManagerList *unk_244;
    Sprite *playerSprite;
    Sprite *pokemonSprite;
    OverworldAnimManager *unk_250;
    OverworldAnimManager *unk_254;
    PokemonSpriteTemplate pokemonSpriteTemplate;
    BOOL resourcesLoaded;
    BOOL resourceSourcesFreed;
    void *pokemonCharSource;
    void *pokemonPaletteSource;
    SysTask *resourceTransferTask;
    SysTask *windowTask;
} HMCutIn;

typedef struct ResourceLocation {
    u32 resourceId;
    u32 memberIdx;
} ResourceLocation;

typedef struct HMCutInContainer {
    HMCutIn *cutIn;
} HMCutInContainer;

typedef struct FlyTaskEnv {
    u8 stage;
    u8 state;
    u8 subState;
    u8 _1;
    int descendCount;
    VecFx32 birdStartPos;
    VecFx32 pathOffset;
    VecFx32 _2;
    VecFx32 birdScale;
    fx32 birdRotation;
    fx32 _3;
    fx32 angleParam;
    fx32 _4;
    fx32 pathParam;
    fx32 pathDelta;
    fx32 scaleDelta;
    fx32 playerOffsetY;
    Sprite *birdSprite;
    HMCutInContainer cutInContainer;
    OverworldAnimManager *unk_60;
    SysTask *task;
} FlyTaskEnv;

typedef struct HMCutInWithPlayer1 {
    HMCutIn *cutIn;
    Sprite *playerSprite;
} HMCutInWithPlayer1;

typedef struct PlayerAnimEnv {
    int state;
    BOOL animationPartFinished;
    BOOL _; // set, but never read
    int positionDeltaIdx;
    VecFx32 position;
    HMCutIn *cutIn;
    Sprite *playerSprite;
} PlayerAnimEnv;

typedef struct SpriteResourceWithLocation {
    s16 resourceId;
    s16 memberIdx;
    SpriteResource *spriteResource;
} SpriteResourceWithLocation;

typedef struct FlyResources {
    u8 resource1Count;
    u8 resource2Count;
    u8 resource3Count;
    u8 resource4Count;
    s8 resource1ID;
    s8 resource2ID;
    s8 resource3ID;
    s8 resource4ID;
    SpriteList *spriteList;
    G2dRenderer g2dRenderer;
    SpriteResourceCollection *charLocation;
    SpriteResourceCollection *paletteLocation;
    SpriteResourceCollection *cellLocation;
    SpriteResourceCollection *animLocation;
    SpriteResourceWithLocation *charSourceWrapper; // array
    SpriteResourceWithLocation *paletteSourceWrapper; // array
    SpriteResourceWithLocation *cellSourceWrapper; // array
    SpriteResourceWithLocation *animSourceWrapper; // array
} FlyResources;

typedef struct FlyLandingEnv {
    int state;
    int animationFinished;
    int _1; // unused
    int playerGender;
    BOOL animationInProgress;
    FieldSystem *fieldSystem;
    FlyResources unk_18;
    Sprite *playerSprite;
    OverworldAnimManagerList *unk_1D4;
    OverworldAnimManager *unk_1D8;
    SysTask *_2; // unused
} FlyLandingEnv;

typedef struct FlyResourcesWithPlayer {
    OverworldAnimManagerList *unk_00;
    FieldSystem *fieldSystem;
    Sprite *playerSprite;
    FlyResources *resources;
} FlyResourcesWithPlayer;

typedef struct FlyLandingEnvExtended {
    u8 stage;
    u8 state;
    u8 hasEndedIfTwo; // by default 0; then set to 2, which shortcuts another function
    u8 _1; // unused
    int subState;
    VecFx32 position;
    VecFx32 pathOffset;
    VecFx32 _2; // unused
    VecFx32 scale;
    fx32 birdRotation;
    fx32 _3;
    fx32 angleParam;
    fx32 _4;
    fx32 pathParam;
    fx32 pathDelta;
    fx32 scaleDelta;
    fx32 playerOffsetY;
    FlyResourcesWithPlayer resourcesWithPlayer;
    Sprite *birdSprite;
    OverworldAnimManager *unk_6C;
    SysTask *task;
} FlyLandingEnvExtended;

typedef struct WindParticleAnimData {
    int spriteListPriority;
    BOOL allowWindParticles;
    HMCutIn *cutIn;
    VecFx32 movementDelta;
} WindParticleAnimData;

typedef struct WindParticleAnimEnv {
    int _;
    int animID;
    Sprite *sprite;
    WindParticleAnimData data;
} WindParticleAnimEnv;

typedef struct WindParticleAnimConfig {
    fx32 initialX;
    fx32 initialY;
    fx32 movementDeltaX;
    int spriteListPriority;
    int animID;
} WindParticleAnimConfig;

typedef struct _Unused {
    int camera;
    int unk_04;
    int unk_08;
    VecFx32 unk_0C;
    VecFx32 unk_18;
    fx32 unk_24;
    fx32 unk_28;
    MapObject *_;
    HMCutIn *cutIn;
} _Unused;

typedef struct HMCutInWithPlayer2 {
    Sprite *playerSprite;
    HMCutIn *cutIn;
} HMCutInWithPlayer2;

// General setup
HMCutIn *CreateHMCutIn(FieldSystem *fieldSystem);
void FreeHMCutIn(HMCutIn *cutIn);
void SysTask_CutIn(SysTask *cutInTask, void *hmCutInPtr);
void SysTask_CutInFly(SysTask *sysTask, void *cutInRef);

// Initial loading of resources
void CutIn_InitSpriteResources(HMCutIn *cutIn);
void CutIn_LoadSpriteResources(HMCutIn *cutIn, NARC *narc);
void CutIn_BuildPokemonSpriteTemplate(HMCutIn *cutIn, PokemonSpriteTemplate *spriteTemplate);
SpriteResource *CutIn_GetParticleCharResource(HMCutIn *cutIn, NARC *narc);
SpriteResource *CutIn_GetPlayerMalePlttResource(HMCutIn *cutIn, NARC *narc);
void *CutIn_GetPokemonSpriteSource(Pokemon *mon, PokemonSpriteTemplate *spriteTemplate, enum HeapID heapID);
void *CutIn_GetPokemonPaletteSource(PokemonSpriteTemplate *spriteTemplate, enum HeapID heapID);
Sprite *CutIn_InitPlayerSprite(HMCutIn *cutIn, const VecFx32 *position);
void CutIn_LoadBgPalette(NARC *narc, u32 memberIndex, NNSG2dPaletteData **paletteData);
void CutIn_LoadBgPatternChar(BgConfig *bgConfig, NARC *narc, u32 memberIndex, NNSG2dCharacterData **charData);
void CutIn_LoadBgPatternPalette(BgConfig *bgConfig, NARC *narc, u32 memberIndex, NNSG2dScreenData **screenData);
void CutIn_CreateResourceTransferTask(HMCutIn *cutIn);
Sprite *CutIn_InitPokemonSprite(HMCutIn *cutIn, const VecFx32 *position);
void CutIn_CreateBirdResourceTransferTask(HMCutIn *cutIn);
void CutIn_LoadBirdSpriteResources(HMCutIn *cutIn);
void CutIn_DeleteResourceTransferTask(HMCutIn *cutIn);
void SysTask_CutIn_TransferResources(SysTask *dummyTask, void *hmCutInPtr);
void CutIn_LoadPokemonChar(HMCutIn *cutIn, void *pokemonSpriteSource);
void CutIn_LoadPokemonSpritePalette(HMCutIn *cutIn, void *paletteSource);
void SysTask_CutIn_FreeResources(SysTask *task, void *hmCutInPtr);
void SysTask_CutIn_TransferBirdResource(SysTask *task, void *hmCutInPtr);
void SysTask_CutIn_FinalizeBirdSpriteTransfer(SysTask *task, void *hmCutInPtr);

// Cleanup
NARC *CutIn_GetCutInNarc(void);
void CutIn_DeleteSprites(HMCutIn *cutIn);
void CutIn_UnloadPokemonSpriteResources(HMCutIn *cutIn);
void CutIn_ClearTileMapBG3(BgConfig *bgConfig);
void CutIn_DeleteSpriteResources(HMCutIn *cutIn);
void CutIn_UpdateSpriteList(HMCutIn *cutIn);

// Cut-In window
void CutIn_InitWindow(HMCutIn *cutIn);
void CutIn_SetWindowMask(HMCutIn *cutIn);
void CutIn_ClearWindowMask(HMCutIn *cutIn);
void CutIn_InitPlaneMasks(HMCutIn *cutIn);
void CutIn_InitPlaneMasksForFly(HMCutIn *cutIn);
void CutIn_SetWindowSize(HMCutIn *cutIn, fx32 x1, fx32 y1, fx32 x2, fx32 y2);
void CutIn_CreateWindowTask(HMCutIn *cutIn);
void SysTask_CutIn_ShowWindow(SysTask *task, void *hmCutInPtr);
void CutIn_DeleteWindowTask(HMCutIn *cutIn);

// Wind particles
void CreateWindParticleAnims(HMCutIn *cutIn, int allowWindParticles);
Sprite *WindParticle_CreateSprite(HMCutIn *cutIn, const VecFx32 *position, int listPriority, int animID);
void WindParticle_RunAnimFuncs(HMCutIn *cutIn, const VecFx32 *initialPos, const VecFx32 *movementDelta, int spriteListPriority, int param4, BOOL allowWindParticles);

// Player sprite in cut-in
void CutIn_CreateDrawPlayerSpriteTasks(HMCutIn *cutIn);
void CutIn_StartPlayerAnim(Sprite *sprite);

// Fade-in/-out
void FadeOut(void);
void FadeIn(void);

// Fly
void Fly_CreateTasks(HMCutIn *cutIn);
Sprite *Fly_CreateBirdSprite(HMCutIn *cutIn, const VecFx32 *position, int priority, int dummy);
void Fly_InitBirdSpritePos(HMCutIn *cutIn);
void Fly_PrepareBirdForDescent(HMCutIn *cutIn);
int Fly_GetTaskEnvSubState(HMCutIn *cutIn);
void FlyPickUpPlayer_SetUpPlayerAnimEnv(OverworldAnimManager *param0);
void FlyPickUpPlayer_TransferPlayerAnimEnv(OverworldAnimManager *param0);
void FlyAway_SetTasksDone(HMCutIn *cutIn);
void SysTask_FlyLanding(SysTask *task, void *taskEnv);
void FlyLanding_SetUpPlayerAnimEnv(OverworldAnimManager *param0);

// Utils for Fly
OverworldAnimManager *PushPlayerUp(OverworldAnimManagerList *param0, Sprite *sprite);
void HidePlayerMapObj(FieldSystem *fieldSystem, BOOL hidden);
void HideAndStopPlayerMapObj(HMCutIn *cutIn, BOOL hidden);

// TODO
void CutIn_SetTaskUnk_254Done(HMCutIn *cutIn);

// Utilities
Sprite *CreateSprite(HMCutIn *cutIn, const VecFx32 *position, u32 charResourceID, u32 plttResourceID, u32 cellResourceID, u32 animResourceID, int headerPriority, int listPriority);
void *FlyLanding_AllocFromHeapAtEnd(enum HeapID heapID, int size);

typedef int (*CutInTaskFunc)(HMCutIn *);
extern const CutInTaskFunc sCutInTaskFuncs[];
extern const CutInTaskFunc sCutInTaskFuncsFly[];
extern const OverworldAnimManagerFuncs sWindParticleAnimFuncs;
extern const ResourceLocation sCutInWindParticleChar[1];
extern const ResourceLocation sCutInWindParticlePalette[1];
extern const ResourceLocation sCutInWindParticleCell[1];
extern const ResourceLocation sCutInWindParticleAnim[1];

typedef int (*FlyAwayTaskFunc)(FlyTaskEnv *);
extern const OverworldAnimManagerFuncs sPushPlayerFuncs;
extern const OverworldAnimManagerFuncs sFlyAwayFuncs;
extern const FlyAwayTaskFunc *const sFlyAwayAnimFuncsComplex[];
extern const FlyAwayTaskFunc sFlyTaskFuncsUnused[];
extern const FlyAwayTaskFunc sFlyAwayAscendFromPokeballFuncs[];
extern const FlyAwayTaskFunc sFlyPickUpPlayerFuncs[];
typedef int (*FlyLandingTaskFunc)(FlyLandingEnv *);
extern const FlyLandingTaskFunc sFlyLandingFuncs[];
extern int (*const *const FlyLandingAnimFuncCollections[])(FlyLandingEnvExtended *);
extern const OverworldAnimManagerFuncs sFlyLandingAnimWrapperFuncs;

void FlyLanding_InitResourceData(FlyResources *flyResources, int maxSpriteListElements, int resource1Count, int resource2Count, int resource3Count, int resource4Count, int resource1ID, int resource2ID, int resource3ID, int resource4ID);

void FlyLanding_ReleaseResources(FlyResources *flyResources);

void FlyLanding_LoadCharResources(FlyResources *flyResources, NARC *narc, int memberIdx, int resourceId);

void FlyLanding_RequestCharResources(FlyResources *flyResources, int resourceId);

void FlyLanding_ReleaseCharResources(FlyResources *flyResources, int resourceId);

void FlyLanding_LoadPaletteResources(FlyResources *flyResources, NARC *narc, int memberIdx, int resourceId);

void FlyLanding_FreeSpaceForPaletteResources(FlyResources *flyResources, int resourceId);

void FlyLanding_ReleasePaletteResources(FlyResources *flyResources, int resourceId);

void FlyLanding_LoadCellResources(FlyResources *flyResources, NARC *narc, int memberIdx, int resourceId);

void FlyLanding_LoadAnimResources(FlyResources *flyResources, NARC *narc, int memberIdx, int resourceId);

Sprite *FlyLanding_CreateSprite(FlyResources *flyResources, const VecFx32 *position, u32 charResourceID, u32 paletteResourceID, u32 cellResourceID, u32 animResourceID, int headerPriority, int listPriority);

void FlyLanding_SetVectorToSpritePosition(Sprite *sprite, VecFx32 *vectorToSet);

Sprite *FlyLanding_InitBirdSprite(FlyResources *param0);

Sprite *FlyLanding_InitPlayerSprite(FlyResources *flyResources, int playerGender);

OverworldAnimManager *CreateFlyLandingAnimTasks(FieldSystem *fieldSystem, OverworldAnimManagerList *param1, FlyResources *resources, Sprite *playerSprite);

/**
 * Returns 2 if the fly landing animation has ended, 0 otherwise
 */
int FlyLanding_HasAnimationEnded(OverworldAnimManager *param0);

int FlyLandingAnimWrapper_InitBirdSprite(OverworldAnimManager *param0, void *flyLandingEnvExtended);

void FlyLanding_SetTasksDone(OverworldAnimManager *param0);

void FlyLandingAnimWrapper_DeleteBirdSprite(OverworldAnimManager *param0, void *flyLandingEnvExtended);

void FlyLandingAnimWrapper_RunFlyLandingAnim(OverworldAnimManager *param0, void *flyLandingEnvExtended);

extern const OverworldAnimManagerFuncs sFlyLandingAnimWrapperFuncs;

int HideBirdSprite(FlyLandingEnvExtended *env);

extern int (*const HideBirdSpriteFuncCollection[1])(FlyLandingEnvExtended *);

void FlyLanding_InitEnv(OverworldAnimManager *param0);

int FlyLanding_SetUpSprites(FlyLandingEnvExtended *env);

int FlyLanding_SetUpEnv(FlyLandingEnvExtended *env);

int FlyLanding_FlyUpLeft(FlyLandingEnvExtended *env);

int FlyLandingAnim_HideBird(FlyLandingEnvExtended *env);

int FlyLandingAnim_PlayerHoldUpPokeballAndSetUpBirdSprite(FlyLandingEnvExtended *env);

int FlyLandingAnim_FlyIntoPokeball(FlyLandingEnvExtended *env);

int FlyLandingAnim_HidePlayerMapObjAndSprite(FlyLandingEnvExtended *env);

int FlyLandingAnim_DoNothing(FlyLandingEnvExtended *env);

extern int (*const FlyLandingAnimFuncCollection[8])(FlyLandingEnvExtended *);

extern int (*const *const FlyLandingAnimFuncCollections[2])(FlyLandingEnvExtended *);

NARC *FlyLanding_GetCutInNarc(void);

void FadeIn(void);

void FadeOut(void);

void HidePlayerMapObj(FieldSystem *fieldSystem, BOOL hidden);

SysTask *HMCutIn_StartTask(FieldSystem *fieldSystem, BOOL isFly, Pokemon *shownPokemon, int playerGender);

int HMCutIn_IsFinished(SysTask *cutInTask);

void HMCutIn_EndTask(SysTask *cutInTask);

HMCutIn *CreateHMCutIn(FieldSystem *fieldSystem);

void FreeHMCutIn(HMCutIn *cutIn);

void SysTask_CutIn(SysTask *cutInTask, void *hmCutInPtr);

BOOL CutIn_Init(HMCutIn *cutIn);

BOOL HMCutIn_InitSprites(HMCutIn *cutIn);

BOOL HMCutIn_InitWindowAndPlayerSprite(HMCutIn *cutIn);

BOOL HMCutIn_WindowExpandX(HMCutIn *cutIn);

BOOL HMCutIn_WindowExpandY(HMCutIn *cutIn);

BOOL HMCutIn_SlideInSpeedUp(HMCutIn *cutIn);

BOOL HMCutIn_SlideMonIn(HMCutIn *cutIn);

BOOL HMCutIn_SlideMonToCenter(HMCutIn *cutIn);

BOOL HMCutIn_SlideOutSpeedUp(HMCutIn *cutIn);

BOOL HMCutIn_SlideMonOut(HMCutIn *cutIn);

BOOL HMCutIn_WindowShrinkY(HMCutIn *cutIn);

BOOL HMCutIn_DeleteSprites(HMCutIn *cutIn);

BOOL HMCutIn_WindowTaskDone(HMCutIn *cutIn);

BOOL HMCutIn_Done(HMCutIn *cutIn);

extern const CutInTaskFunc sCutInTaskFuncs[14];

void SysTask_CutInFly(SysTask *sysTask, void *cutInRef);

// Identical to HMCutIn_InitSprites
BOOL CutIn_InitSpritesFly(HMCutIn *cutIn);

BOOL HMCutIn_UnloadMonSprite(HMCutIn *cutIn)
{
    CutIn_UnloadPokemonSpriteResources(cutIn);
    cutIn->state++;
    return FALSE;
}

BOOL HMCutIn_LoadBirdSprite(HMCutIn *cutIn)
{
    CutIn_LoadBirdSpriteResources(cutIn);
    CutIn_CreateBirdResourceTransferTask(cutIn);
    cutIn->state++;
    return FALSE;
}

BOOL HMCutIn_WaitResourceTransfer(HMCutIn *cutIn)
{
    if (cutIn->resourceSourcesFreed == FALSE) {
        return FALSE;
    }

    CutIn_DeleteResourceTransferTask(cutIn);

    cutIn->state++;
    return TRUE;
}

BOOL HMCutIn_InitFlyTasks(HMCutIn *cutIn)
{
    Fly_CreateTasks(cutIn);
    Fly_InitBirdSpritePos(cutIn);
    CutIn_InitPlaneMasksForFly(cutIn);
    HideAndStopPlayerMapObj(cutIn, TRUE);
    cutIn->state++;
    return FALSE;
}

BOOL HMCutIn_PlayerAnimBackToDefault(HMCutIn *cutIn)
{
    if (Fly_GetTaskEnvSubState(cutIn) != 2) {
        return FALSE;
    }

    Sprite_SetAnim(cutIn->playerSprite, 1);
    cutIn->state++;

    return FALSE;
}

BOOL HMCutIn_PrepareDescent(HMCutIn *cutIn)
{
    cutIn->subState++;

    if (cutIn->subState >= 20) {
        cutIn->subState = 0;
        cutIn->state++;

        Fly_PrepareBirdForDescent(cutIn);
    }

    return TRUE;
}

BOOL HMCutIn_PlaySwooshSound(HMCutIn *cutIn)
{
    if (Fly_GetTaskEnvSubState(cutIn) != 3) {
        return FALSE;
    }

    Sound_PlayEffect(SEQ_SE_DP_FW019_sseq);

    cutIn->windowDelta = FX32_CONST(0.5);
    cutIn->windParticlesAnimState = 2;
    cutIn->state++;

    return TRUE;
}

BOOL HMCutIn_SlideOutWindow(HMCutIn *cutIn)
{
    cutIn->updateWindow = FALSE;
    cutIn->windowY1 += cutIn->windowDelta;
    cutIn->windowY2 -= cutIn->windowDelta;
    cutIn->windowDelta += FX32_CONST(0.5);

    if (cutIn->windowDelta > FX32_CONST(16)) {
        cutIn->windowDelta = FX32_CONST(16);
    }

    if (cutIn->windowY1 >= FX32_CONST(96 - 1)) {
        cutIn->windowY1 = FX32_CONST(96 - 1);
    }

    if (cutIn->windowY2 <= FX32_CONST(96 + 1)) {
        cutIn->windowY2 = FX32_CONST(96 + 1);
    }

    CutIn_SetWindowSize(cutIn, cutIn->windowX1, cutIn->windowY1, cutIn->windowX2, cutIn->windowY2);
    cutIn->updateWindow = TRUE;

    if (cutIn->screenFaded == FALSE) {
        if (Fly_GetTaskEnvSubState(cutIn) == 4) {
            cutIn->screenFaded = TRUE;
            FadeOut();
        }
    }

    if ((cutIn->windowY1 == (FX32_ONE * (96 - 1))) && (cutIn->windowY2 == (FX32_ONE * (96 + 1)))) {
        CutIn_ClearTileMapBG3(cutIn->fieldSystem->bgConfig);
        cutIn->windParticlesAnimState = 1;
        CutIn_ClearWindowMask(cutIn);
        cutIn->state++;
    }

    return FALSE;
}

BOOL HMCutIn_FadeOut(HMCutIn *cutIn)
{
    if (cutIn->screenFaded == FALSE) {
        if (Fly_GetTaskEnvSubState(cutIn) == 4) {
            cutIn->screenFaded = TRUE;
            FadeOut();
        }
    }

    if (Fly_GetTaskEnvSubState(cutIn) != 2) {
        return FALSE;
    }

    if (cutIn->screenFaded == FALSE) {
        cutIn->screenFaded = TRUE;
        FadeOut();
    }

    FlyAway_SetTasksDone(cutIn);
    cutIn->state++;
    return FALSE;
}

BOOL HMCutIn_CheckFadeOutComplete(HMCutIn *cutIn)
{
    if (IsScreenFadeDone()) {
        cutIn->state++;
    }

    return FALSE;
}

extern const CutInTaskFunc sCutInTaskFuncsFly[23];

void CutIn_CreateResourceTransferTask(HMCutIn *cutIn)
{
    cutIn->resourcesLoaded = FALSE;
    cutIn->resourceSourcesFreed = FALSE;
    cutIn->resourceTransferTask = SysTask_ExecuteOnVBlank(SysTask_CutIn_TransferResources, cutIn, 0x80);
}

void CutIn_CreateBirdResourceTransferTask(HMCutIn *cutIn)
{
    cutIn->resourcesLoaded = FALSE;
    cutIn->resourceSourcesFreed = FALSE;
    cutIn->resourceTransferTask = SysTask_ExecuteOnVBlank(SysTask_CutIn_TransferBirdResource, cutIn, 0x80);
}

void CutIn_DeleteResourceTransferTask(HMCutIn *cutIn)
{
    if (cutIn->resourceTransferTask != NULL) {
        SysTask_Done(cutIn->resourceTransferTask);
        cutIn->resourceTransferTask = NULL;
    }
}

void SysTask_CutIn_TransferResources(SysTask *dummyTask, void *hmCutInPtr)
{
    int i;
    HMCutIn *cutIn = hmCutInPtr;

    if (cutIn->resourcesLoaded == FALSE) {
        for (i = 0; i < 4; i++) {
            if (cutIn->charSource[i] != NULL) {
                SpriteTransfer_RequestCharAtEnd(cutIn->charSource[i]);
            }
        }

        for (i = 0; i < 3; i++) {
            if (cutIn->paletteSource[i] != NULL) {
                SpriteTransfer_RequestPlttFreeSpace(cutIn->paletteSource[i]);
            }
        }

        if (cutIn->pokemonCharSource != NULL) {
            CutIn_LoadPokemonChar(cutIn, cutIn->pokemonCharSource);
        }

        if (cutIn->pokemonPaletteSource != NULL) {
            CutIn_LoadPokemonSpritePalette(cutIn, cutIn->pokemonPaletteSource);
        }

        cutIn->resourcesLoaded++; // setting the flag to 1 = TRUE
        SysTask_ExecuteAfterVBlank(SysTask_CutIn_FreeResources, cutIn, 0x80);
    }
}

void SysTask_CutIn_FreeResources(SysTask *task, void *hmCutInPtr)
{
    int i;
    HMCutIn *cutIn = hmCutInPtr;

    if (cutIn->resourcesLoaded == TRUE) {
        for (i = 0; i < 4; i++) {
            if (cutIn->charSource[i] != NULL) {
                SpriteResource_ReleaseData(cutIn->charSource[i]);
            }
        }

        for (i = 0; i < 3; i++) {
            if (cutIn->paletteSource[i] != NULL) {
                SpriteResource_ReleaseData(cutIn->paletteSource[i]);
            }
        }

        if (cutIn->pokemonCharSource != NULL) {
            Heap_Free(cutIn->pokemonCharSource);
            cutIn->pokemonCharSource = NULL;
        }

        if (cutIn->pokemonPaletteSource != NULL) {
            Heap_Free(cutIn->pokemonPaletteSource);
            cutIn->pokemonPaletteSource = NULL;
        }

        cutIn->resourceSourcesFreed = TRUE;
        SysTask_Done(task);
    }
}

void SysTask_CutIn_TransferBirdResource(SysTask *task, void *hmCutInPtr)
{
    HMCutIn *cutIn = hmCutInPtr;
    SpriteResource *charResource = SpriteResourceCollection_Find(cutIn->charLocation, 0);

    if (cutIn->resourcesLoaded == FALSE) {
        SpriteTransfer_RequestCharAtEnd(charResource);
        SysTask_ExecuteAfterVBlank(SysTask_CutIn_FinalizeBirdSpriteTransfer, cutIn, 0x80);
        cutIn->resourcesLoaded++; // setting the flag to 1 = TRUE
    }
}

void SysTask_CutIn_FinalizeBirdSpriteTransfer(SysTask *task, void *hmCutInPtr)
{
    HMCutIn *cutIn = hmCutInPtr;
    SpriteResource *charSource = SpriteResourceCollection_Find(cutIn->charLocation, 0);

    if (cutIn->resourcesLoaded == TRUE) {
        SpriteResource_ReleaseData(charSource);
        cutIn->resourceSourcesFreed = TRUE;
        SysTask_Done(task);
    }
}

void CutIn_InitSpriteResources(HMCutIn *cutIn)
{
    NARC *narc = CutIn_GetCutInNarc();

    CutIn_SetWindowSize(cutIn, FX32_ONE * 0, FX32_ONE * 192, FX32_ONE * 1, FX32_ONE * 192);
    CutIn_InitWindow(cutIn);

    cutIn->bg0Priority = Bg_GetPriority(cutIn->fieldSystem->bgConfig, BG_LAYER_MAIN_0);
    cutIn->bg3Priority = Bg_GetPriority(cutIn->fieldSystem->bgConfig, BG_LAYER_MAIN_3);

    G2_SetBG1Priority(1);
    G2_SetBG3Priority(0);

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG3, FALSE);

    CutIn_LoadBgPalette(narc, 2, &cutIn->g2dPaletteData);
    CutIn_LoadBgPatternChar(cutIn->fieldSystem->bgConfig, narc, 0, &cutIn->g2dCharData);
    CutIn_LoadBgPatternPalette(cutIn->fieldSystem->bgConfig, narc, 1, &cutIn->g2dScreenData);
    CutIn_LoadSpriteResources(cutIn, narc);

    NARC_dtor(narc);
    cutIn->unk_244 = OverworldAnimManagerList_New(HEAP_ID_FIELD1, 32);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG3, 1);
}

void CutIn_DeleteSprites(HMCutIn *cutIn)
{
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG3, 0);
    OverworldAnimManagerList_FinishAndFree(cutIn->unk_244);

    CutIn_ClearTileMapBG3(cutIn->fieldSystem->bgConfig);
    CutIn_DeleteSpriteResources(cutIn);

    G2_SetBG0Priority(cutIn->bg0Priority);
    G2_SetBG3Priority(cutIn->bg3Priority);

    FieldMessage_LoadTextPalettes(0, TRUE);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG3, 1);
}

NARC *CutIn_GetCutInNarc(void)
{
    return NARC_ctor(NARC_INDEX_DATA__FIELD_CUTIN, HEAP_ID_FIELD1);
}

void CutIn_LoadSpriteResources(HMCutIn *cutIn, NARC *narc);

void CutIn_DeleteSpriteResources(HMCutIn *cutIn);

void CutIn_UpdateSpriteList(HMCutIn *cutIn);

Sprite *CreateSprite(HMCutIn *cutIn, const VecFx32 *position, u32 charResourceID, u32 paletteResourceID, u32 cellResourceID, u32 animResourceID, int headerPriority, int listPriority);

Sprite *WindParticle_CreateSprite(HMCutIn *cutIn, const VecFx32 *position, int listPriority, int animID);

Sprite *CutIn_InitPlayerSprite(HMCutIn *cutIn, const VecFx32 *position);

void CutIn_StartPlayerAnim(Sprite *sprite);

Sprite *Fly_CreateBirdSprite(HMCutIn *cutIn, const VecFx32 *position, int priority, int dummy);

void CutIn_LoadBirdSpriteResources(HMCutIn *cutIn);

void CutIn_LoadBgPalette(NARC *narc, u32 memberIndex, NNSG2dPaletteData **paletteData);

void CutIn_LoadBgPatternChar(BgConfig *bgConfig, NARC *narc, u32 memberIndex, NNSG2dCharacterData **charData);

void CutIn_LoadBgPatternPalette(BgConfig *bgConfig, NARC *narc, u32 memberIndex, NNSG2dScreenData **screenData);

void CutIn_ClearTileMapBG3(BgConfig *bgConfig);

void CutIn_InitWindow(HMCutIn *cutIn);

void CutIn_SetWindowMask(HMCutIn *cutIn);

void CutIn_ClearWindowMask(HMCutIn *cutIn);

void CutIn_InitPlaneMasks(HMCutIn *cutIn);

void CutIn_InitPlaneMasksForFly(HMCutIn *cutIn);

void CutIn_SetWindowSize(HMCutIn *cutIn, fx32 x1, fx32 y1, fx32 x2, fx32 y2);

void CutIn_CreateWindowTask(HMCutIn *cutIn);

void CutIn_DeleteWindowTask(HMCutIn *cutIn);

void SysTask_CutIn_ShowWindow(SysTask *task, void *hmCutInPtr);

void CutIn_BuildPokemonSpriteTemplate(HMCutIn *cutIn, PokemonSpriteTemplate *spriteTemplate);

void *CutIn_GetPokemonSpriteSource(Pokemon *mon, PokemonSpriteTemplate *spriteTemplate, enum HeapID heapID);

void *CutIn_GetPokemonPaletteSource(PokemonSpriteTemplate *spriteTemplate, enum HeapID heapID);

SpriteResource *CutIn_GetParticleCharResource(HMCutIn *cutIn, NARC *narc);

void CutIn_LoadPokemonChar(HMCutIn *cutIn, void *pokemonSpriteSource);

SpriteResource *CutIn_GetPlayerMalePlttResource(HMCutIn *cutIn, NARC *narc);

void CutIn_LoadPokemonSpritePalette(HMCutIn *cutIn, void *paletteSource);

void CutIn_UnloadPokemonSpriteResources(HMCutIn *cutIn);

Sprite *CutIn_InitPokemonSprite(HMCutIn *cutIn, const VecFx32 *position);

extern const WindParticleAnimConfig sWindParticleAnimConfigs[13];

void CreateWindParticleAnims(HMCutIn *cutIn, int allowWindParticles);

void WindParticle_RunAnimFuncs(HMCutIn *cutIn, const VecFx32 *initialPos, const VecFx32 *movementDelta, int spriteListPriority, int param4, BOOL allowWindParticles);

int WindParticleAnim_SetUpSprite(OverworldAnimManager *animMan, void *windParticleAnimEnv);

void WindParticleAnim_DeleteSprite(OverworldAnimManager *animMan, void *windParticleAnimEnv);

void WindParticleAnim_AnimateParticle(OverworldAnimManager *animMan, void *windParticleAnimEnv);

void WindParticleAnim_DoNothing(OverworldAnimManager *animMan, void *windParticleAnimEnv);

extern const OverworldAnimManagerFuncs sWindParticleAnimFuncs;

void Fly_CreateTasks(HMCutIn *cutIn);

int Fly_GetTaskEnvSubState(HMCutIn *cutIn);

void FlyAway_SetTasksDone(HMCutIn *cutIn);

BOOL FlyAway_InitBirdSprite(OverworldAnimManager *param0, void *taskEnv);

void FlyAway_DeleteBirdSprite(OverworldAnimManager *param0, void *taskEnv);

void FlyAway_Main(OverworldAnimManager *param0, void *taskEnv);

void FlyAway_DoNothing(OverworldAnimManager *param0, void *taskEnv);

extern const OverworldAnimManagerFuncs sFlyAwayFuncs;

extern const FlyAwayTaskFunc *const sFlyAwayAnimFuncsComplex[3];

int HMFlyUnused_HideBird(FlyTaskEnv *flyTaskEnv);

extern const FlyAwayTaskFunc sFlyTaskFuncsUnused[1];

void Fly_InitBirdSpritePos(HMCutIn *cutIn);

int FlyAwayAscendFromPokeball_AscendAnim(FlyTaskEnv *env);

int FlyAwayAscendFromPokeball_DoNothing(FlyTaskEnv *env);

extern const FlyAwayTaskFunc sFlyAwayAscendFromPokeballFuncs[2];

void Fly_PrepareBirdForDescent(HMCutIn *cutIn);

int FlyPickUpPlayer_DescendToCenter(FlyTaskEnv *env);

int FlyPickUpPlayer_PrepareForTakeoff(FlyTaskEnv *flyTaskEnv);

int FlyPickUpPlayer_AscendToBottomLeft(FlyTaskEnv *env);

int FlyPickUpPlayer_DoNothing(FlyTaskEnv *env);

extern const FlyAwayTaskFunc sFlyPickUpPlayerFuncs[4];

OverworldAnimManager *PushPlayerUp(OverworldAnimManagerList *param0, Sprite *sprite);

void FlyPickUpPlayer_TransferPlayerAnimEnv(OverworldAnimManager *param0);

void FlyPickUpPlayer_SetUpPlayerAnimEnv(OverworldAnimManager *param0);

void FlyLanding_SetUpPlayerAnimEnv(OverworldAnimManager *param0);

int PushPlayer_LoadPlayerAnimationEnv(OverworldAnimManager *param0, void *playerAnimEnv);

extern const fx32 PushPlayer_MoveUpSignificantlyYDeltas[12];

extern const fx32 PushPlayer_MoveUpSlightlyYDeltas[4];

void PushPlayer_MoveUpSignificantly(OverworldAnimManager *param0, PlayerAnimEnv *env);

void PushPlayer_MoveUpSlightly(OverworldAnimManager *param0, PlayerAnimEnv *env);

void PushPlayer_MoveSpriteUp(OverworldAnimManager *param0, void *playerAnimEnv);

extern const OverworldAnimManagerFuncs sPushPlayerFuncs;

// unused
extern const OverworldAnimManagerFuncs s_;

SysTask *FieldTask_FlyLanding_InitTask(FieldSystem *fieldSystem, int playerGender);

BOOL FlyLanding_IsAnimFinished(SysTask *sysTask);

void FlyLanding_SetTaskDone(SysTask *sysTask);

void SysTask_FlyLanding(SysTask *task, void *taskEnv);

BOOL FlyLanding_HidePlayerMapObj(FlyLandingEnv *taskEnv);

BOOL FlyLanding_LoadResources(FlyLandingEnv *taskEnv);

BOOL FlyLanding_InitAnimTasks(FlyLandingEnv *env);

BOOL FlyLanding_EndTaskIfAnimationEnded(FlyLandingEnv *env);

BOOL FlyLanding_CleanupResources(FlyLandingEnv *env);

BOOL FlyLanding_DoNothing(FlyLandingEnv *env);

extern BOOL (*const sFlyLandingFuncs[6])(FlyLandingEnv *);

void *FlyLanding_AllocFromHeapAtEnd(enum HeapID heapID, int size);

void HideAndStopPlayerMapObj(HMCutIn *cutIn, BOOL hidden);

int ShowHidePlayerSprite_GetCutInFromContext(OverworldAnimManager *param0, void *hmCutInWithPlayer2);

void ShowHidePlayerSprite_ShowOrHide(OverworldAnimManager *param0, void *hmCutInWithPlayer2);

extern const OverworldAnimManagerFuncs sShowHidePlayerSpriteFuncs;

void CutIn_CreateDrawPlayerSpriteTasks(HMCutIn *cutIn);

void CutIn_SetTaskUnk_254Done(HMCutIn *cutIn);

extern const ResourceLocation sCutInWindParticleChar[1];

extern const ResourceLocation sCutInWindParticlePalette[1];

extern const ResourceLocation sCutInWindParticleCell[1];

extern const ResourceLocation sCutInWindParticleAnim[1];
