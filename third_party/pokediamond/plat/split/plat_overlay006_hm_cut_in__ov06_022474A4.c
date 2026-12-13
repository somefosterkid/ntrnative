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

void CutIn_LoadBirdSpriteResources(HMCutIn *cutIn)
{
    int i;
    NARC *narc = CutIn_GetCutInNarc();

    for (i = 0; i < 4; i++) {
        if (cutIn->charSource[i] == NULL) {
            cutIn->charSource[i] = SpriteResourceCollection_AddTilesFrom(cutIn->charLocation, narc, 7, FALSE, 0, NNS_G2D_VRAM_TYPE_2DMAIN, HEAP_ID_FIELD1);
            break;
        }
    }

    GF_ASSERT(i < 4);

    for (i = 0; i < 4; i++) {
        if (cutIn->cellSource[i] == NULL) {
            cutIn->cellSource[i] = SpriteResourceCollection_AddFrom(cutIn->cellLocation, narc, 8, FALSE, 0, SPRITE_RESOURCE_CELL, HEAP_ID_FIELD1);
            break;
        }
    }

    GF_ASSERT(i < 4);
    NARC_dtor(narc);
}

void CutIn_LoadBgPalette(NARC *narc, u32 memberIndex, NNSG2dPaletteData **paletteData)
{
    void *nclrFile = NARC_AllocAndReadWholeMember(narc, memberIndex, HEAP_ID_FIELD1);

    NNS_G2dGetUnpackedPaletteData(nclrFile, paletteData);

    Bg_LoadPalette(BG_LAYER_MAIN_3, (*paletteData)->pRawData, PALETTE_SIZE_BYTES, 32 * 12);
    Heap_Free(nclrFile);
}

void CutIn_LoadBgPatternChar(BgConfig *bgConfig, NARC *narc, u32 memberIndex, NNSG2dCharacterData **charData)
{
    void *ncgrFile = NARC_AllocAndReadWholeMember(narc, memberIndex, HEAP_ID_FIELD1);
    NNS_G2dGetUnpackedCharacterData(ncgrFile, charData);

    Bg_LoadTiles(bgConfig, BG_LAYER_MAIN_3, (*charData)->pRawData, (*charData)->szByte, 0);
    Heap_Free(ncgrFile);
}

void CutIn_LoadBgPatternPalette(BgConfig *bgConfig, NARC *narc, u32 memberIndex, NNSG2dScreenData **screenData)
{
    void *nscrFile;

    Bg_SetOffset(bgConfig, BG_LAYER_MAIN_3, 0, 0);
    Bg_SetOffset(bgConfig, BG_LAYER_MAIN_3, 3, 0);

    nscrFile = NARC_AllocAndReadWholeMember(narc, memberIndex, HEAP_ID_FIELD1);
    NNS_G2dGetUnpackedScreenData(nscrFile, screenData);

    Bg_LoadTilemapBuffer(bgConfig, BG_LAYER_MAIN_3, (void *)(*screenData)->rawData, (*screenData)->szByte);
    Bg_ChangeTilemapRectPalette(bgConfig, BG_LAYER_MAIN_3, 0, 0, 32, 32, 12);
    Bg_CopyTilemapBufferToVRAM(bgConfig, BG_LAYER_MAIN_3);
    Heap_Free(nscrFile);
}

void CutIn_ClearTileMapBG3(BgConfig *bgConfig)
{
    Bg_ClearTilemap(bgConfig, BG_LAYER_MAIN_3);
}

void CutIn_InitWindow(HMCutIn *cutIn)
{
    CutIn_CreateWindowTask(cutIn);
    cutIn->updateWindow = FALSE;

    CutIn_ClearWindowMask(cutIn);
    CutIn_InitPlaneMasks(cutIn);
    CutIn_SetWindowMask(cutIn);

    cutIn->updateWindow = TRUE;
}

void CutIn_SetWindowMask(HMCutIn *cutIn)
{
    cutIn->window = (GX_WNDMASK_W0);
}

void CutIn_ClearWindowMask(HMCutIn *cutIn)
{
    cutIn->window = GX_WNDMASK_NONE;
}

void CutIn_InitPlaneMasks(HMCutIn *cutIn)
{
    cutIn->planeMaskInside = (GX_WND_PLANEMASK_BG3) | GX_WND_PLANEMASK_OBJ;
    cutIn->effectInside = 0;
    cutIn->planeMaskOutside = (GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ) & (~(GX_WND_PLANEMASK_BG3));
    cutIn->effectOutside = 1;
}

void CutIn_InitPlaneMasksForFly(HMCutIn *cutIn)
{
    cutIn->planeMaskOutside = (GX_WND_PLANEMASK_OBJ | GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3) & (~(GX_WND_PLANEMASK_BG3));
    cutIn->effectOutside = 1;
}

void CutIn_SetWindowSize(HMCutIn *cutIn, fx32 x1, fx32 y1, fx32 x2, fx32 y2)
{
    cutIn->windowX1 = x1;
    cutIn->windowX2 = x2;
    cutIn->windowY1 = y1;
    cutIn->windowY2 = y2;
}

void CutIn_CreateWindowTask(HMCutIn *cutIn)
{
    GF_ASSERT(cutIn->windowTask == NULL);
    cutIn->windowTask = SysTask_ExecuteOnVBlank(SysTask_CutIn_ShowWindow, cutIn, 0x81);
}

void CutIn_DeleteWindowTask(HMCutIn *cutIn)
{
    GF_ASSERT(cutIn->windowTask != NULL);

    SysTask_Done(cutIn->windowTask);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
}

void SysTask_CutIn_ShowWindow(SysTask *task, void *hmCutInPtr)
{
    HMCutIn *cutIn = hmCutInPtr;

    if (cutIn->updateWindow == 0) {
        return;
    }

    GX_SetVisibleWnd(cutIn->window);
    G2_SetWnd0InsidePlane(cutIn->planeMaskInside, cutIn->effectInside);
    G2_SetWndOutsidePlane(cutIn->planeMaskOutside, cutIn->effectOutside);
    G2_SetWnd0Position(cutIn->windowX1 / FX32_ONE, cutIn->windowY1 / FX32_ONE, cutIn->windowX2 / FX32_ONE, cutIn->windowY2 / FX32_ONE);
}

void CutIn_BuildPokemonSpriteTemplate(HMCutIn *cutIn, PokemonSpriteTemplate *spriteTemplate)
{
    Pokemon_BuildSpriteTemplate(spriteTemplate, cutIn->mon, 2);
}

void *CutIn_GetPokemonSpriteSource(Pokemon *mon, PokemonSpriteTemplate *spriteTemplate, enum HeapID heapID)
{
    void *spriteSource = Heap_Alloc(HEAP_ID_FIELD1, (32 * 10) * 10);

    GF_ASSERT(spriteSource != NULL);

    int personality = Pokemon_GetValue(mon, MON_DATA_PERSONALITY, NULL);
    CharacterSprite_LoadPokemonSprite(spriteTemplate->narcID, spriteTemplate->character, heapID, spriteSource, personality, FALSE, 2, spriteTemplate->spindaSpots);

    return spriteSource;
}

void *CutIn_GetPokemonPaletteSource(PokemonSpriteTemplate *spriteTemplate, enum HeapID heapID)
{
    void *paletteSource = CharacterSprite_LoadPalette(spriteTemplate->narcID, spriteTemplate->palette, heapID);
    return paletteSource;
}

SpriteResource *CutIn_GetParticleCharResource(HMCutIn *cutIn, NARC *narc)
{
    SpriteResource *spriteResource = SpriteResourceCollection_AddTilesFrom(cutIn->charLocation, narc, 5, FALSE, 3, NNS_G2D_VRAM_TYPE_2DMAIN, HEAP_ID_FIELD1);
    return spriteResource;
}

void CutIn_LoadPokemonChar(HMCutIn *cutIn, void *pokemonSpriteSource)
{
    u32 imageLocationInSource;
    SpriteResource *charResource;
    const NNSG2dImageProxy *imageProxy;

    charResource = SpriteResourceCollection_Find(cutIn->charLocation, 3);
    imageProxy = SpriteTransfer_GetImageProxy(charResource);
    imageLocationInSource = NNS_G2dGetImageLocation(imageProxy, NNS_G2D_VRAM_TYPE_2DMAIN);

    DC_FlushRange((void *)pokemonSpriteSource, (32 * 10) * 10);
    GX_LoadOBJ(pokemonSpriteSource, imageLocationInSource, (32 * 10) * 10);
}

SpriteResource *CutIn_GetPlayerMalePlttResource(HMCutIn *cutIn, NARC *narc)
{
    SpriteResource *spriteResource = SpriteResourceCollection_AddPaletteFrom(cutIn->paletteLocation, narc, 3, FALSE, 2, NNS_G2D_VRAM_TYPE_2DMAIN, 1, HEAP_ID_FIELD1);
    return spriteResource;
}

void CutIn_LoadPokemonSpritePalette(HMCutIn *cutIn, void *paletteSource)
{
    u32 plttLocationInSource;
    SpriteResource *plttResource;
    SpriteResource *charResource;
    NNSG2dImageProxy *imageProxy;
    const NNSG2dImagePaletteProxy *plttProxy;

    charResource = SpriteResourceCollection_Find(cutIn->charLocation, 3);
    imageProxy = SpriteTransfer_GetImageProxy(charResource);
    plttResource = SpriteResourceCollection_Find(cutIn->paletteLocation, 2);
    plttProxy = SpriteTransfer_GetPaletteProxy(plttResource, imageProxy);
    plttLocationInSource = NNS_G2dGetImagePaletteLocation(plttProxy, NNS_G2D_VRAM_TYPE_2DMAIN);

    DC_FlushRange((void *)paletteSource, 32);
    GX_LoadOBJPltt(paletteSource, plttLocationInSource, 32);
}

void CutIn_UnloadPokemonSpriteResources(HMCutIn *cutIn)
{
    int i;
    SpriteResource *charResource = SpriteResourceCollection_Find(cutIn->charLocation, 3);

    SpriteTransfer_ResetCharTransfer(charResource);
    SpriteResourceCollection_Remove(cutIn->charLocation, charResource);

    for (i = 0; i < 4; i++) {
        if (cutIn->charSource[i] == charResource) {
            cutIn->charSource[i] = NULL;
            break;
        }
    }

    GF_ASSERT(i < 4);

    charResource = SpriteResourceCollection_Find(cutIn->paletteLocation, 2);
    SpriteTransfer_ResetPlttTransfer(charResource);
    SpriteResourceCollection_Remove(cutIn->paletteLocation, charResource);

    for (i = 0; i < 3; i++) {
        if (cutIn->paletteSource[i] == charResource) {
            cutIn->paletteSource[i] = NULL;
            break;
        }
    }

    GF_ASSERT(i < 3);
    charResource = SpriteResourceCollection_Find(cutIn->cellLocation, 3);

    SpriteResource_ReleaseData(charResource);
    SpriteResourceCollection_Remove(cutIn->cellLocation, charResource);

    for (i = 0; i < 4; i++) {
        if (cutIn->cellSource[i] == charResource) {
            cutIn->cellSource[i] = NULL;
            break;
        }
    }

    GF_ASSERT(i < 4);
}

Sprite *CutIn_InitPokemonSprite(HMCutIn *cutIn, const VecFx32 *position)
{
    Sprite *monSprite = CreateSprite(cutIn, position, 3, 2, 3, RESOURCE_NONE, 0, 129);
    return monSprite;
}

extern const WindParticleAnimConfig sWindParticleAnimConfigs[13];

void CreateWindParticleAnims(HMCutIn *cutIn, int allowWindParticles)
{
    int i, v1, v2;
    VecFx32 v3, v4;

    cutIn->windParticlesAnimState = 2;

    for (i = 0; i < 13; i++) {
        v3.x = sWindParticleAnimConfigs[i].initialX;
        v3.y = sWindParticleAnimConfigs[i].initialY;
        v3.z = 0;
        v4.x = sWindParticleAnimConfigs[i].movementDeltaX;
        v4.y = 0;
        v4.z = 0;
        v2 = sWindParticleAnimConfigs[i].spriteListPriority;
        v1 = sWindParticleAnimConfigs[i].animID;

        WindParticle_RunAnimFuncs(cutIn, &v3, &v4, v2, v1, allowWindParticles);
        v3.x += (FX32_ONE * 256);
        WindParticle_RunAnimFuncs(cutIn, &v3, &v4, v2, v1, allowWindParticles);
    }
}

void WindParticle_RunAnimFuncs(HMCutIn *cutIn, const VecFx32 *initialPos, const VecFx32 *movementDelta, int spriteListPriority, int param4, BOOL allowWindParticles)
{
    OverworldAnimManager *v0;
    WindParticleAnimData animData;

    animData.spriteListPriority = spriteListPriority;
    animData.allowWindParticles = allowWindParticles;
    animData.cutIn = cutIn;
    animData.movementDelta = *movementDelta;

    v0 = OverworldAnimManagerList_InitManager(cutIn->unk_244, &sWindParticleAnimFuncs, initialPos, param4, &animData, 132);
}

int WindParticleAnim_SetUpSprite(OverworldAnimManager *animMan, void *windParticleAnimEnv)
{
    VecFx32 position;
    WindParticleAnimEnv *env = windParticleAnimEnv;
    const WindParticleAnimData *animData = OverworldAnimManager_GetUserData(animMan);

    env->data = *animData;
    env->animID = OverworldAnimManager_GetUserInt(animMan);

    OverworldAnimManager_GetPosition(animMan, &position);

    env->sprite = WindParticle_CreateSprite(env->data.cutIn, &position, env->data.spriteListPriority, env->animID);
    Sprite_SetDrawFlag(env->sprite, FALSE);

    return 1;
}

void WindParticleAnim_DeleteSprite(OverworldAnimManager *animMan, void *windParticleAnimEnv)
{
    WindParticleAnimEnv *env = windParticleAnimEnv;
    Sprite_Delete(env->sprite);
}

void WindParticleAnim_AnimateParticle(OverworldAnimManager *animMan, void *windParticleAnimEnv)
{
    VecFx32 newPos;
    WindParticleAnimEnv *env = windParticleAnimEnv;

    OverworldAnimManager_GetPosition(animMan, &newPos);

    newPos.x += env->data.movementDelta.x;
    newPos.x %= (FX32_ONE * 512);

    OverworldAnimManager_SetPosition(animMan, &newPos);
    Sprite_SetPosition(env->sprite, &newPos);

    if (env->data.allowWindParticles == TRUE) {
        HMCutIn *v2 = env->data.cutIn;

        if (v2->windParticlesAnimState == 2) {
            BOOL drawFlag = FALSE;
            fx32 v4 = v2->windowY1, v5 = v2->windowY2;

            if ((newPos.y - (FX32_ONE * 2)) >= v4
                && (newPos.y - (FX32_ONE * 2)) <= v5
                && (newPos.y + (FX32_ONE * 2)) >= v4
                && (newPos.y + (FX32_ONE * 2)) <= v5) {
                drawFlag = TRUE;
            }

            Sprite_SetDrawFlag(env->sprite, drawFlag);
        } else if (v2->windParticlesAnimState == 1) {
            Sprite_SetDrawFlag(env->sprite, FALSE);
        }
    }
}

void WindParticleAnim_DoNothing(OverworldAnimManager *animMan, void *windParticleAnimEnv)
{
    WindParticleAnimEnv *env = windParticleAnimEnv;
}

extern const OverworldAnimManagerFuncs sWindParticleAnimFuncs;

void Fly_CreateTasks(HMCutIn *cutIn)
{
    VecFx32 position = { 0, 0, 0 };
    HMCutIn *CutIn = cutIn;

    cutIn->unk_250 = OverworldAnimManagerList_InitManager(cutIn->unk_244, &sFlyAwayFuncs, &position, 0, &CutIn, 130);
}

int Fly_GetTaskEnvSubState(HMCutIn *cutIn)
{
    FlyTaskEnv *taskEnv = OverworldAnimManager_GetFuncsContext(cutIn->unk_250);
    return taskEnv->subState;
}

void FlyAway_SetTasksDone(HMCutIn *cutIn)
{
    FlyTaskEnv *env = OverworldAnimManager_GetFuncsContext(cutIn->unk_250);

    if (env->unk_60) {
        OverworldAnimManager_Finish(env->unk_60);
    }

    if (env->task) {
        ov5_021F0EFC(env->task);
    }

    OverworldAnimManager_Finish(cutIn->unk_250);
}

BOOL FlyAway_InitBirdSprite(OverworldAnimManager *param0, void *taskEnv)
{
    VecFx32 position;
    FlyTaskEnv *flyTaskEnv = taskEnv;
    const HMCutInContainer *cutInContainer = OverworldAnimManager_GetUserData(param0);

    flyTaskEnv->cutInContainer = *cutInContainer;
    OverworldAnimManager_GetPosition(param0, &position);
    flyTaskEnv->birdSprite = Fly_CreateBirdSprite(flyTaskEnv->cutInContainer.cutIn, &position, 0, 0);

    return 1;
}

void FlyAway_DeleteBirdSprite(OverworldAnimManager *param0, void *taskEnv)
{
    FlyTaskEnv *flyTaskEnv = taskEnv;
    Sprite_Delete(flyTaskEnv->birdSprite);
}

void FlyAway_Main(OverworldAnimManager *param0, void *taskEnv)
{
    FlyTaskEnv *flyTaskEnv = taskEnv;
    const FlyAwayTaskFunc *taskFuncs;
    taskFuncs = sFlyAwayAnimFuncsComplex[flyTaskEnv->stage];

    while (taskFuncs[flyTaskEnv->state](flyTaskEnv) == 1) {}
}

void FlyAway_DoNothing(OverworldAnimManager *param0, void *taskEnv)
{
    FlyTaskEnv *flyTaskEnv = taskEnv;
}

extern const OverworldAnimManagerFuncs sFlyAwayFuncs;

extern const FlyAwayTaskFunc *const sFlyAwayAnimFuncsComplex[3];

int HMFlyUnused_HideBird(FlyTaskEnv *flyTaskEnv)
{
    flyTaskEnv->subState = 0;
    Sprite_SetDrawFlag(flyTaskEnv->birdSprite, FALSE);
    return 0;
}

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
