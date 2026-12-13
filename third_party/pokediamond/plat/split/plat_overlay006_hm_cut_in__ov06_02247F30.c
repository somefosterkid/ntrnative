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

BOOL HMCutIn_UnloadMonSprite(HMCutIn *cutIn);

BOOL HMCutIn_LoadBirdSprite(HMCutIn *cutIn);

BOOL HMCutIn_WaitResourceTransfer(HMCutIn *cutIn);

BOOL HMCutIn_InitFlyTasks(HMCutIn *cutIn);

BOOL HMCutIn_PlayerAnimBackToDefault(HMCutIn *cutIn);

BOOL HMCutIn_PrepareDescent(HMCutIn *cutIn);

BOOL HMCutIn_PlaySwooshSound(HMCutIn *cutIn);

BOOL HMCutIn_SlideOutWindow(HMCutIn *cutIn);

BOOL HMCutIn_FadeOut(HMCutIn *cutIn);

BOOL HMCutIn_CheckFadeOutComplete(HMCutIn *cutIn);

extern const CutInTaskFunc sCutInTaskFuncsFly[23];

void CutIn_CreateResourceTransferTask(HMCutIn *cutIn);

void CutIn_CreateBirdResourceTransferTask(HMCutIn *cutIn);

void CutIn_DeleteResourceTransferTask(HMCutIn *cutIn);

void SysTask_CutIn_TransferResources(SysTask *dummyTask, void *hmCutInPtr);

void SysTask_CutIn_FreeResources(SysTask *task, void *hmCutInPtr);

void SysTask_CutIn_TransferBirdResource(SysTask *task, void *hmCutInPtr);

void SysTask_CutIn_FinalizeBirdSpriteTransfer(SysTask *task, void *hmCutInPtr);

void CutIn_InitSpriteResources(HMCutIn *cutIn);

void CutIn_DeleteSprites(HMCutIn *cutIn);

NARC *CutIn_GetCutInNarc(void);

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

int FlyPickUpPlayer_DescendToCenter(FlyTaskEnv *env)
{
    VecFx32 newPos;
    Sprite *birdSprite = env->birdSprite;

    env->pathParam -= env->pathDelta;

    if (env->pathParam < 0) {
        env->pathParam = 0;
    }

    if (env->pathDelta > 0x800) {
        env->pathDelta -= 0x1800;
    }

    if (env->pathDelta < FX32_ONE) {
        env->pathDelta = FX32_ONE;
    }

    env->pathOffset.x = CalcCosineDegrees_Wraparound(315) * (env->pathParam / FX32_ONE);
    env->pathOffset.y = CalcSineDegrees_Wraparound(env->angleParam / FX32_ONE) * (env->pathParam / FX32_ONE);

    if (env->angleParam / FX32_ONE < 270) {
        env->angleParam += FX32_CONST(4);
    }

    env->birdScale.x += env->scaleDelta;

    if (env->birdScale.x > 0x1800) {
        env->birdScale.x = 0x1800;
    }

    env->birdScale.y += env->scaleDelta;

    if (env->birdScale.y > 0x1800) {
        env->birdScale.y = 0x1800;
    }

    Sprite_SetAffineScale(birdSprite, &env->birdScale);
    env->birdRotation += FX32_CONST(8);

    if (env->birdRotation / FX32_ONE > 360) {
        env->birdRotation = FX32_CONST(360);
    }

    Sprite_SetAffineZRotation(birdSprite, CalcAngleRotationIdx_Wraparound(env->birdRotation / FX32_ONE));

    newPos.x = env->birdStartPos.x + env->pathOffset.x;
    newPos.y = env->birdStartPos.y + env->pathOffset.y;

    Sprite_SetPosition(birdSprite, &newPos);

    if (env->pathParam == 0) {
        env->descendCount = 0;
        env->state++;
    } else {
        env->descendCount++;
    }

    if (env->descendCount == 12) {
        FlyPickUpPlayer_SetUpPlayerAnimEnv(env->unk_60);
    }

    Sprite *playerSprite = env->cutInContainer.cutIn->playerSprite;
    const VecFx32 *playerScale = Sprite_GetAffineScale(playerSprite);
    VecFx32 newPlayerScale = *playerScale;

    newPlayerScale.x += 0x80;

    if (newPlayerScale.x > 0x1400) {
        newPlayerScale.x = 0x1400;
    }

    newPlayerScale.y += 0x80;

    if (newPlayerScale.y > 0x1400) {
        newPlayerScale.y = 0x1400;
    }

    Sprite_SetAffineScale(playerSprite, &newPlayerScale);

    return 0;
}

int FlyPickUpPlayer_PrepareForTakeoff(FlyTaskEnv *flyTaskEnv)
{
    Sprite *playerSprite = flyTaskEnv->cutInContainer.cutIn->playerSprite;

    Sprite_SetAnim(playerSprite, 3);

    const VecFx32 *spritePos = Sprite_GetPosition(playerSprite);
    fx32 playerY = spritePos->y;
    spritePos = Sprite_GetPosition(flyTaskEnv->birdSprite);
    fx32 birdY = spritePos->y;
    flyTaskEnv->playerOffsetY = playerY - birdY;

    FlyPickUpPlayer_TransferPlayerAnimEnv(flyTaskEnv->unk_60);
    ov5_021F0F10(flyTaskEnv->task, 2, 0, 12);

    flyTaskEnv->scaleDelta = FX32_CONST(1. / 16);
    flyTaskEnv->angleParam = FX32_CONST(128);
    flyTaskEnv->pathParam = 0;
    flyTaskEnv->pathDelta = FX32_CONST(0.5);
    flyTaskEnv->subState = 3;
    flyTaskEnv->state++;

    return 1;
}

int FlyPickUpPlayer_AscendToBottomLeft(FlyTaskEnv *env)
{
    // update bird sprite
    VecFx32 nextBirdPosition;
    Sprite *birdSprite = env->birdSprite;

    env->pathParam += env->pathDelta;
    env->pathDelta += 0x1000;

    if (env->pathDelta > FX32_ONE * 16) {
        env->pathDelta = FX32_ONE * 16;
    }

    env->pathOffset.x = CalcCosineDegrees_Wraparound(env->angleParam / FX32_ONE) * (env->pathParam / FX32_ONE);
    env->pathOffset.y = CalcSineDegrees_Wraparound(128) * (env->pathParam / FX32_ONE);

    if (env->angleParam < FX32_ONE * 135) {
        env->angleParam += 0x1000;
    }

    env->birdScale.x += env->scaleDelta;

    if (env->birdScale.x > 0x2000) {
        env->birdScale.x = 0x2000;
    }

    env->birdScale.y += env->scaleDelta;

    if (env->birdScale.y > 0x2000) {
        env->birdScale.y = 0x2000;
    }

    Sprite_SetAffineScale(birdSprite, &env->birdScale);

    nextBirdPosition.x = env->birdStartPos.x + env->pathOffset.x;
    nextBirdPosition.y = env->birdStartPos.y + env->pathOffset.y;

    Sprite_SetPosition(birdSprite, &nextBirdPosition);

    // update player sprite
    Sprite *playerSprite = env->cutInContainer.cutIn->playerSprite;
    const VecFx32 *playerScale_ = Sprite_GetAffineScale(playerSprite);
    VecFx32 nextPlayerPosition = nextBirdPosition;
    VecFx32 newPlayerScale = *playerScale_;

    env->playerOffsetY -= 0x1000;

    nextPlayerPosition.y += env->playerOffsetY;
    Sprite_SetPosition(playerSprite, &nextPlayerPosition);
    newPlayerScale.x += 0x100;

    if (newPlayerScale.x > 0x2000) {
        newPlayerScale.x = 0x2000;
    }

    newPlayerScale.y += 0x100;

    if (newPlayerScale.y > 0x2000) {
        newPlayerScale.y = 0x2000;
    }

    Sprite_SetAffineScale(playerSprite, &newPlayerScale);

    // check for animation end
    if (nextBirdPosition.y / FX32_ONE >= 240) {
        env->subState = 2;
        env->state++;
    }

    return 0;
}

int FlyPickUpPlayer_DoNothing(FlyTaskEnv *env)
{
    return 0;
}

extern const FlyAwayTaskFunc sFlyPickUpPlayerFuncs[4];

OverworldAnimManager *PushPlayerUp(OverworldAnimManagerList *param0, Sprite *sprite)
{
    OverworldAnimManager *v0;
    HMCutInWithPlayer1 cutInWithPlayer;
    VecFx32 initialPos = { 0, 0, 0 };

    cutInWithPlayer.playerSprite = sprite;
    v0 = OverworldAnimManagerList_InitManager(param0, &sPushPlayerFuncs, &initialPos, 0, &cutInWithPlayer, 129);

    return v0;
}

void FlyPickUpPlayer_TransferPlayerAnimEnv(OverworldAnimManager *param0)
{
    PlayerAnimEnv *v0 = OverworldAnimManager_GetFuncsContext(param0);
    v0->state = 0;
}

void FlyPickUpPlayer_SetUpPlayerAnimEnv(OverworldAnimManager *param0)
{
    VecFx32 playerSpritePosPtr;
    const VecFx32 *playerSpritePos;
    PlayerAnimEnv *env = OverworldAnimManager_GetFuncsContext(param0);

    env->state = 1;
    env->animationPartFinished = FALSE;
    env->positionDeltaIdx = 0;
    env->_ = FALSE;
    env->position.x = 0;
    env->position.y = 0;
    env->position.z = 0;
    playerSpritePos = Sprite_GetPosition(env->playerSprite);
    playerSpritePosPtr = *playerSpritePos;

    OverworldAnimManager_SetPosition(param0, &playerSpritePosPtr);
    Sprite_SetAnim(env->playerSprite, 5);
}

void FlyLanding_SetUpPlayerAnimEnv(OverworldAnimManager *param0)
{
    VecFx32 spritePosition;
    PlayerAnimEnv *env = OverworldAnimManager_GetFuncsContext(param0);

    env->state = 2;
    env->animationPartFinished = FALSE;
    env->positionDeltaIdx = 0;
    env->_ = FALSE;
    env->position.x = 0;
    env->position.y = 0;
    env->position.z = 0;

    FlyLanding_SetVectorToSpritePosition(env->playerSprite, &spritePosition);

    OverworldAnimManager_SetPosition(param0, &spritePosition);
    Sprite_SetAnim(env->playerSprite, 4);
}

int PushPlayer_LoadPlayerAnimationEnv(OverworldAnimManager *param0, void *playerAnimEnv)
{
    PlayerAnimEnv *env = playerAnimEnv;
    const HMCutInWithPlayer1 *data = OverworldAnimManager_GetUserData(param0);

    env->cutIn = data->cutIn;
    env->playerSprite = data->playerSprite;

    return 1;
}

extern const fx32 PushPlayer_MoveUpSignificantlyYDeltas[12];

extern const fx32 PushPlayer_MoveUpSlightlyYDeltas[4];

void PushPlayer_MoveUpSignificantly(OverworldAnimManager *param0, PlayerAnimEnv *env)
{
    VecFx32 newPos;

    if (env->animationPartFinished == FALSE) {
        env->position.y = PushPlayer_MoveUpSignificantlyYDeltas[env->positionDeltaIdx];
        OverworldAnimManager_GetPosition(param0, &newPos);
        newPos.y += env->position.y;
        Sprite_SetPosition(env->playerSprite, &newPos);
        env->positionDeltaIdx++;

        if (env->positionDeltaIdx >= 12) {
            env->positionDeltaIdx = 0;
            env->_ = TRUE;
            env->animationPartFinished++; // setting the flag to 1 = TRUE
        }
    }
}

void PushPlayer_MoveUpSlightly(OverworldAnimManager *param0, PlayerAnimEnv *env)
{
    VecFx32 newPos;

    if (env->animationPartFinished == FALSE) {
        env->position.y = PushPlayer_MoveUpSlightlyYDeltas[env->positionDeltaIdx];
        OverworldAnimManager_GetPosition(param0, &newPos);
        newPos.y += env->position.y;
        Sprite_SetPosition(env->playerSprite, &newPos);
        env->positionDeltaIdx++;

        if (env->positionDeltaIdx >= 4) {
            env->positionDeltaIdx = 0;
            env->_ = TRUE;
            env->animationPartFinished++; // setting the flag to 1 = TRUE
        }
    }
}

void PushPlayer_MoveSpriteUp(OverworldAnimManager *param0, void *playerAnimEnv)
{
    PlayerAnimEnv *env = playerAnimEnv;

    switch (env->state) {
    case 1: // for fly away
        PushPlayer_MoveUpSignificantly(param0, env);
        break;
    case 2: // for fly landing
        PushPlayer_MoveUpSlightly(param0, env);
        break;
    }
}

extern const OverworldAnimManagerFuncs sPushPlayerFuncs;

// unused
extern const OverworldAnimManagerFuncs s_;

SysTask *FieldTask_FlyLanding_InitTask(FieldSystem *fieldSystem, int playerGender)
{
    FlyLandingEnv *taskEnv = FlyLanding_AllocFromHeapAtEnd(HEAP_ID_FIELD1, sizeof(FlyLandingEnv));

    taskEnv->playerGender = playerGender;
    taskEnv->fieldSystem = fieldSystem;

    SysTask *task = SysTask_Start(SysTask_FlyLanding, taskEnv, 133);
    return task;
}

BOOL FlyLanding_IsAnimFinished(SysTask *sysTask)
{
    FlyLandingEnv *env = SysTask_GetParam(sysTask);
    return env->animationFinished;
}

void FlyLanding_SetTaskDone(SysTask *sysTask)
{
    FlyLandingEnv *env = SysTask_GetParam(sysTask);
    Heap_Free(env);
    SysTask_Done(sysTask);
}

void SysTask_FlyLanding(SysTask *task, void *taskEnv)
{
    FlyLandingEnv *flyLandingTaskEnv = taskEnv;

    while (sFlyLandingFuncs[flyLandingTaskEnv->state](flyLandingTaskEnv) == TRUE) {}

    if (flyLandingTaskEnv->animationInProgress) {
        if (flyLandingTaskEnv->unk_1D4 != NULL) {
            OverworldAnimManagerList_Render(flyLandingTaskEnv->unk_1D4);
        }

        if (flyLandingTaskEnv->unk_18.spriteList != NULL) {
            SpriteList_Update(flyLandingTaskEnv->unk_18.spriteList);
        }
    }
}

BOOL FlyLanding_HidePlayerMapObj(FlyLandingEnv *taskEnv)
{
    HidePlayerMapObj(taskEnv->fieldSystem, TRUE);
    taskEnv->state++;
    return FALSE;
}

BOOL FlyLanding_LoadResources(FlyLandingEnv *taskEnv)
{
    taskEnv->unk_1D4 = OverworldAnimManagerList_New(HEAP_ID_FIELD1, 32);
    FlyLanding_InitResourceData(&taskEnv->unk_18, 32, 2, 2, 2, 1, 4, 3, 4, 2);

    {
        NARC *narc = FlyLanding_GetCutInNarc();

        FlyLanding_LoadCharResources(&taskEnv->unk_18, narc, 7, 0);
        FlyLanding_LoadPaletteResources(&taskEnv->unk_18, narc, 3, 0);
        FlyLanding_LoadCellResources(&taskEnv->unk_18, narc, 8, 0);

        FlyLanding_RequestCharResources(&taskEnv->unk_18, 0);
        FlyLanding_FreeSpaceForPaletteResources(&taskEnv->unk_18, 0);
        FlyLanding_ReleaseCharResources(&taskEnv->unk_18, 0);
        FlyLanding_ReleasePaletteResources(&taskEnv->unk_18, 0);

        if (taskEnv->playerGender == 0) {
            FlyLanding_LoadCharResources(&taskEnv->unk_18, narc, 13, 2);
            FlyLanding_LoadCellResources(&taskEnv->unk_18, narc, 14, 2);
            FlyLanding_LoadAnimResources(&taskEnv->unk_18, narc, 15, 1);

            FlyLanding_RequestCharResources(&taskEnv->unk_18, 2);
            FlyLanding_ReleaseCharResources(&taskEnv->unk_18, 2);
        } else {
            FlyLanding_LoadCharResources(&taskEnv->unk_18, narc, 16, 2);
            FlyLanding_LoadPaletteResources(&taskEnv->unk_18, narc, 4, 1);
            FlyLanding_LoadCellResources(&taskEnv->unk_18, narc, 17, 2);
            FlyLanding_LoadAnimResources(&taskEnv->unk_18, narc, 18, 1);

            FlyLanding_RequestCharResources(&taskEnv->unk_18, 2);
            FlyLanding_FreeSpaceForPaletteResources(&taskEnv->unk_18, 1);
            FlyLanding_ReleaseCharResources(&taskEnv->unk_18, 2);
            FlyLanding_ReleasePaletteResources(&taskEnv->unk_18, 1);
        }

        NARC_dtor(narc);
    }

    taskEnv->state++;
    return FALSE;
}

BOOL FlyLanding_InitAnimTasks(FlyLandingEnv *env)
{
    env->playerSprite = FlyLanding_InitPlayerSprite(&env->unk_18, env->playerGender);
    Sprite_SetDrawFlag(env->playerSprite, TRUE);

    env->unk_1D8 = CreateFlyLandingAnimTasks(env->fieldSystem, env->unk_1D4, &env->unk_18, env->playerSprite);
    FlyLanding_InitEnv(env->unk_1D8);

    env->state++;
    env->animationInProgress = TRUE;

    return FALSE;
}

BOOL FlyLanding_EndTaskIfAnimationEnded(FlyLandingEnv *env)
{
    if (FlyLanding_HasAnimationEnded(env->unk_1D8) != 2) {
        return FALSE;
    }

    FlyLanding_SetTasksDone(env->unk_1D8);
    env->state++;

    return FALSE;
}

BOOL FlyLanding_CleanupResources(FlyLandingEnv *env)
{
    OverworldAnimManagerList_FinishAndFree(env->unk_1D4);
    FlyLanding_ReleaseResources(&env->unk_18);

    env->animationInProgress = FALSE;
    env->animationFinished = TRUE;
    env->state++;

    return FALSE;
}

BOOL FlyLanding_DoNothing(FlyLandingEnv *env)
{
    return FALSE;
}

extern BOOL (*const sFlyLandingFuncs[6])(FlyLandingEnv *);

void *FlyLanding_AllocFromHeapAtEnd(enum HeapID heapID, int size)
{
    void *ptr = Heap_AllocAtEnd(heapID, size);

    GF_ASSERT(ptr != NULL);
    memset(ptr, 0, size);

    return ptr;
}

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
