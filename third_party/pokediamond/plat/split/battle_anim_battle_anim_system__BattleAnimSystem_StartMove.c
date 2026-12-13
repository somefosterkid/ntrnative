#include "battle_anim/battle_anim_system.h"

#include <nitro.h>
#include <stdlib.h>
#include <string.h>

#include "constants/battle.h"
#include "constants/battle/battle_anim.h"
#include "constants/graphics.h"
#include "generated/battle_terrains.h"
#include "generated/moves.h"

#include "struct_decls/battle_system.h"
#include "struct_defs/chatot_cry.h"
#include "struct_defs/move_animation.h"

#include "battle/battle_anim_battler_context.h"
#include "battle/battle_system.h"
#include "battle/pokemon_sprite_data.h"
#include "battle_anim/battle_anim_helpers.h"
#include "battle_anim/battle_anim_util.h"
#include "battle_anim/battle_particle_util.h"
#include "battle_anim/is_form_symmetrical.h"
#include "battle_anim/ov12_022380BC.h"
#include "battle_anim/script_func_tables.h"
#include "battle_anim/struct_ov12_02223764.h"
#include "battle_anim/struct_ov12_022380DC.h"
#include "global/utility.h"
#include "overlay017/ov17_022413D8.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "inlines.h"
#include "narc.h"
#include "palette.h"
#include "particle_system.h"
#include "pltt_transfer.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "sound.h"
#include "sound_playback.h"
#include "spl.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_system.h"
#include "sprite_util.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "vram_transfer.h"

#define BATTLE_ANIM_SCRIPT_RES_ID(MEMBER_IDX)  (MEMBER_IDX + 5000)
#define BATTLE_ANIM_SCRIPT_MAX_SFX_WAIT_FRAMES 90 // 3s

typedef struct BattleAnimSoundContext {
    u8 type;

    u8 unused01;
    u8 unused02;

    u8 applyInterval; // Number of frames/ticks between application
    u8 tickCount;

    // Pan
    int startPan;
    int endPan;
    int panStep;
    int curPan;

    u8 repeatCount; // Number of times to repeat the sound effect
    u16 effectID;

    u32 unused1C[7];

    BattleAnimSystem *system;
} BattleAnimSoundContext;

enum BattleAnimSoundTaskType {
    BATTLE_ANIM_SOUND_TASK_NONE = 0,
    BATTLE_ANIM_SOUND_TASK_PAN,
    BATTLE_ANIM_SOUND_TASK_PAN_2,
    BATTLE_ANIM_SOUND_TASK_PAN_3,
    BATTLE_ANIM_SOUND_TASK_REPEAT,
    BATTLE_ANIM_SOUND_TASK_DELAY,

    BATTLE_ANIM_SOUND_TASK_COUNT,
};

enum BattleAnimParticleResource {
    PARTICLE_RESOURCE_PL_PARALLEL_ATTACK = 0, // P>E, P1>E2, P2>E1
    PARTICLE_RESOURCE_PL_DIAGONAL_ATTACK_2, // P2>E2
    PARTICLE_RESOURCE_PL_DIAGONAL_ATTACK_1, // P1>E1
    PARTICLE_RESOURCE_EM_PARALLEL_ATTACK, // E>P, E1>P2, E2>P1
    PARTICLE_RESOURCE_EM_DIAGONAL_ATTACK_2, // E2>P2
    PARTICLE_RESOURCE_EM_DIAGONAL_ATTACK_1, // E1>P1

    PARTICLE_RESOURCE_COUNT,
};

typedef struct BattleBgSwitch {
    int unread_00;
    u8 unused_04;
    u8 state;
    u8 unused_06;
    u8 unused_07;
    u8 unused_08;
    u8 blendCoeffA;
    u8 blendCoeffB;
    u8 targetBlendCoeffA;
    u8 targetBlendCoeffB;
    u8 fadeType;
    int bgID;
    int mode;
    int flags;
    int scriptVars[BATTLE_ANIM_SCRIPT_VAR_COUNT];
    u16 bgMoveAnimActive : 1;
    u16 bgWaveAnimActive : 1;
    u16 unused_44_2 : 14;
    BattleAnimSystem *battleAnimSystem;
} BattleBgSwitch;

enum BattleAnimTaskKind {
    BATTLE_ANIM_TASK_KIND_EFFECT = 1,
    BATTLE_ANIM_TASK_KIND_SOUND,
};

void BattleBgAnim_WaveTask(SysTask *task, void *param);
void BattleAnimScript_WaitForDelay(BattleAnimSystem *system);
void BattleAnimScript_Execute(BattleAnimSystem *system);

// See enum BattleAnimTaskKind for 'kind'
SysTask *BattleAnimSystem_StartTask(u8 kind, BattleAnimSystem *system, SysTaskFunc func, void *param, u32 priority);
void BattleAnimSystem_EndTask(u8 kind, BattleAnimSystem *system, SysTask *task);

BattleAnimSoundContext *BattleAnimSystem_CreateSoundContext(BattleAnimSystem *system);
void BattleAnimSystem_StartSoundTaskInternal(BattleAnimSystem *system, BattleAnimSoundContext *ctx);
void BattleAnimSound_Task(SysTask *task, void *param);
BOOL BattleAnimSoundFunc_None(BattleAnimSoundContext *ctx);
BOOL BattleAnimSoundFunc_Pan(BattleAnimSoundContext *ctx);
BOOL BattleAnimSoundFunc_Pan2(BattleAnimSoundContext *ctx);
BOOL BattleAnimSoundFunc_Pan3(BattleAnimSoundContext *ctx);
BOOL BattleAnimSoundFunc_Repeat(BattleAnimSoundContext *ctx);
BOOL BattleAnimSoundFunc_Delay(BattleAnimSoundContext *ctx);
void BattleAnimScriptCmd_Delay(BattleAnimSystem *system);
void BattleAnimScriptCmd_WaitForAnimTasks(BattleAnimSystem *system);
void BattleAnimScriptCmd_BeginLoop(BattleAnimSystem *system);
void BattleAnimScriptCmd_EndLoop(BattleAnimSystem *system);
void BattleAnimScriptCmd_End(BattleAnimSystem *system);
void BattleAnimScriptCmd_PlaySoundEffect(BattleAnimSystem *system);
void BattleAnimScriptCmd_Nop0(BattleAnimSystem *);
void BattleAnimScriptCmd_Nop1(BattleAnimSystem *);
void BattleAnimScriptCmd_SetBG0BG1AlphaBlending(BattleAnimSystem *system);
void BattleAnimScriptCmd_SetDefaultAlphaBlending(BattleAnimSystem *system);
void BattleAnimScriptCmd_Call(BattleAnimSystem *system);
void BattleAnimScriptCmd_Return(BattleAnimSystem *system);
void BattleAnimScriptCmd_SetVar(BattleAnimSystem *system);
void BattleAnimScriptCmd_ResetVars(BattleAnimSystem *system);
void BattleAnimScriptCmd_StartBattlerSlideIn(BattleAnimSystem *system);
void BattleAnimScriptCmd_StartBattlerSlideOut(BattleAnimSystem *system);
void BattleAnimScriptCmd_JumpIfEffectChanceOdd(BattleAnimSystem *system);
void BattleAnimScriptCmd_JumpIfEffectChance(BattleAnimSystem *system);
void BattleAnimScriptCmd_Jump(BattleAnimSystem *system);
void BattleAnimScriptCmd_SwitchBg(BattleAnimSystem *system);
void BattleAnimScriptCmd_SetBgSwitchVar(BattleAnimSystem *system);
void BattleAnimScriptCmd_RestoreBg(BattleAnimSystem *system);
void BattleAnimScriptCmd_WaitForPartialBgSwitch(BattleAnimSystem *system);
void BattleAnimScriptCmd_WaitForBgSwitch(BattleAnimSystem *system);
void BattleAnimScriptCmd_SetBg(BattleAnimSystem *system);
void BattleAnimScriptCmd_PlayPannedSoundEffect(BattleAnimSystem *system);
void BattleAnimScriptCmd_PanSoundEffects(BattleAnimSystem *system);
void BattleAnimScriptCmd_PlayMovingSoundEffectAtkDef(BattleAnimSystem *system);
void BattleAnimScriptCmd_PlayLoopedSoundEffect(BattleAnimSystem *system);
void BattleAnimScriptCmd_PlayDelayedSoundEffect(BattleAnimSystem *system);
void BattleAnimScriptCmd_Nop2(BattleAnimSystem *);
void BattleAnimScriptCmd_Nop3(BattleAnimSystem *);
void BattleAnimScriptCmd_WaitForSoundEffects(BattleAnimSystem *system);
void BattleAnimScriptCmd_JumpIfEqual(BattleAnimSystem *system);
void BattleAnimScriptCmd_LoadPokemonSpriteIntoBg(BattleAnimSystem *system);
void BattleAnimScriptCmd_InitPokemonSpriteManager(BattleAnimSystem *system);
void BattleAnimScriptCmd_LoadPokemonSpriteDummyResources(BattleAnimSystem *system);
void BattleAnimScriptCmd_AddPokemonSprite(BattleAnimSystem *system);
void BattleAnimScriptCmd_FreePokemonSpriteManager(BattleAnimSystem *system);
void BattleAnimScriptCmd_RemovePokemonSprite(BattleAnimSystem *system);
void BattleAnimScriptCmd_CancelTrackingTask(BattleAnimSystem *system);
void BattleAnimScriptCmd_SetCameraProjection(BattleAnimSystem *system);
void BattleAnimScriptCmd_SetCameraFlip(BattleAnimSystem *system);
void BattleAnimScriptCmd_RemovePokemonSpriteFromBg(BattleAnimSystem *system);
void BattleAnimScriptCmd_JumpIfUnk_01(BattleAnimSystem *system);
void BattleAnimScriptCmd_SwitchBgEx(BattleAnimSystem *system);
void BattleAnimScriptCmd_PlayMovingSoundEffectNoCorrection(BattleAnimSystem *system);
void BattleAnimScriptCmd_PlayMovingSoundEffectAtkDef2(BattleAnimSystem *system);
void BattleAnimScriptCmd_Nop4(BattleAnimSystem *);
void BattleAnimScriptCmd_Nop5(BattleAnimSystem *);
void BattleAnimScriptCmd_Nop6(BattleAnimSystem *);
void BattleAnimScriptCmd_Nop7(BattleAnimSystem *);
void BattleAnimScriptCmd_Nop8(BattleAnimSystem *);
void BattleAnimScriptCmd_Nop9(BattleAnimSystem *);
void BattleAnimScriptCmd_Nop10(BattleAnimSystem *);
void BattleAnimScriptCmd_StopSoundEffect(BattleAnimSystem *system);
void BattleAnimScriptCmd_JumpIfBattlerSide(BattleAnimSystem *system);
void BattleAnimScriptCmd_JumpIfWeather(BattleAnimSystem *system);
void BattleAnimScriptCmd_JumpIfContest(BattleAnimSystem *system);
void BattleAnimScriptCmd_JumpIfFriendlyFire(BattleAnimSystem *system);
void BattleAnimScriptCmd_PlayPokemonCry(BattleAnimSystem *system);
void BattleAnimScriptCmd_WaitForPokemonCries(BattleAnimSystem *system);
void BattleAnimScriptCmd_CallFunc(BattleAnimSystem *system);
void BattleAnimScriptCmd_CreateEmitter(BattleAnimSystem *system);
void BattleAnimScriptCmd_CreateEmitterEx(BattleAnimSystem *system);
void BattleAnimScriptCmd_CreateEmitterForMove(BattleAnimSystem *system);
void BattleAnimScriptCmd_CreateEmitterForFriendlyFire(BattleAnimSystem *system);
void BattleAnimScriptCmd_WaitForAllEmitters(BattleAnimSystem *system);
void BattleAnimScriptCmd_LoadParticleSystem(BattleAnimSystem *system);
void BattleAnimScriptCmd_LoadDebugParticleSystem(BattleAnimSystem *system);
void BattleAnimScriptCmd_UnloadParticleSystem(BattleAnimSystem *system);
void BattleAnimScriptCmd_SetExtraParams(BattleAnimSystem *system);
void BattleAnimScriptCmd_Nop11(BattleAnimSystem *);
void BattleAnimScriptCmd_InitSpriteManager(BattleAnimSystem *system);
void BattleAnimScriptCmd_LoadCharResObj(BattleAnimSystem *system);
void BattleAnimScriptCmd_LoadPlttRes(BattleAnimSystem *system);
void BattleAnimScriptCmd_LoadCellResObj(BattleAnimSystem *system);
void BattleAnimScriptCmd_LoadAnimResObj(BattleAnimSystem *system);
void BattleAnimScriptCmd_AddSpriteWithFunc(BattleAnimSystem *system);
void BattleAnimScriptCmd_AddSprite(BattleAnimSystem *system);
void BattleAnimScriptCmd_FreeSpriteManager(BattleAnimSystem *system);
void BattleAnimScriptCmd_SetPokemonSpriteVisible(BattleAnimSystem *system);
void BattleAnimScriptCmd_StartPokemonSpriteDrawTask(BattleAnimSystem *system);
void BattleAnimScriptCmd_StopPokemonSpriteDrawTask(BattleAnimSystem *system);
void BattleAnimScriptCmd_WaitForLRX(BattleAnimSystem *system);
int BattleAnimSystem_GetBattlerWithRole(BattleAnimSystem *system, int role);
BOOL BattleBgSwitch_ShouldBeReversed(BattleBgSwitch *bgSwitch, BattleAnimSystem *system, int var);
void BattleBgSwitch_SetBg(BattleBgSwitch *bgSwitch, BattleAnimSystem *system, enum BgLayer bgLayer, int bgID);
BOOL BattleBgSwitch_IsFlagSet(int flags, int flag);
void BattleBgSwitch_ApplyFlags(BattleBgSwitch *bgSwitch);
BOOL BattleBgSwitch_Blend(SysTask *task, BattleBgSwitch *bgSwitch);
BOOL BattleBgSwitch_Fade(SysTask *task, BattleBgSwitch *bgSwitch);
BOOL BattleBgSwitch_FlagsOnly(SysTask *task, BattleBgSwitch *bgSwitch);
BOOL BattleBgRestore_Blend(SysTask *task, BattleBgSwitch *bgSwitch);
BOOL BattleBgRestore_Fade(SysTask *task, BattleBgSwitch *bgSwitch);
BOOL BattleBgRestore_FlagsOnly(SysTask *task, BattleBgSwitch *bgSwitch);
BOOL BattleBgSwitch_AnimNone(BattleBgSwitch *bgSwitch);
BOOL BattleBgSwitch_AnimMoveStart(BattleBgSwitch *bgSwitch);
BOOL BattleBgSwitch_AnimStop(BattleBgSwitch *bgSwitch);
BOOL BattleBgSwitch_AnimCancel(BattleBgSwitch *bgSwitch);
BOOL BattleBgSwitch_AnimStartWave(BattleBgSwitch *bgSwitch);
BOOL BattleBgSwitch_AnimRegisterWave(BattleBgSwitch *bgSwitch);

inline void BattleAnimScript_Next(BattleAnimSystem *system);
inline void BattleAnimScript_JumpTo(BattleAnimSystem *system, u32 *dst);
inline void BattleAnimScript_JumpBy(BattleAnimSystem *system, u32 offset);
inline int BattleAnimScript_ReadWord(u32 *scriptPtr);

extern const s16 sBgWaveScrollSpeeds[16];

void BattleAnimScript_WaitForDelay(BattleAnimSystem *system);

void BattleAnimScript_Execute(BattleAnimSystem *system);

SysTask *BattleAnimSystem_StartTask(u8 kind, BattleAnimSystem *system, SysTaskFunc func, void *param, u32 priority);

void BattleAnimSystem_EndTask(u8 kind, BattleAnimSystem *system, SysTask *task);

BattleAnimSystem *BattleAnimSystem_New(enum HeapID heapID);

void BattleAnimSystem_SetIsContest(BattleAnimSystem *system, BOOL isContest);

BOOL BattleAnimSystem_IsContest(BattleAnimSystem *system);

enum HeapID BattleAnimSystem_GetHeapID(BattleAnimSystem *system);

BOOL BattleAnimSystem_Delete(BattleAnimSystem *system);

// D/P: the terrain list ends before Platinum's Elite Four / Distortion World / Frontier terrains
#define TERRAIN_COUNT_DP 12

BOOL BattleAnimSystem_StartMove(BattleAnimSystem *system, MoveAnimation *moveAnim, u16 move, BattleAnimBattlerContext *battlerContext)
{
    int i;

    BattleAnimSystem_SetDefaultAlphaBlending();

    if (BattleAnimSystem_IsActive(system) == FALSE) {
        return FALSE;
    }

    for (i = 0; i < MAX_PARTICLE_SYSTEMS; i++) {
        system->cameraProjections[i] = CAMERA_PROJECTION_ORTHOGRAPHIC;
        system->particleSystemCameraFlip[i] = 0;
    }

    for (i = 0; i < BATTLE_ANIM_SCRIPT_VAR_COUNT; i++) {
        system->scriptVars[i] = 0;
    }

    for (i = 0; i < BATTLE_ANIM_SCRIPT_MAX_NESTED_LOOPS; i++) {
        system->loopStack[i].isActive = FALSE;
        system->loopStack[i].startPos = NULL;
        system->loopStack[i].curIteration = 0;
        system->loopStack[i].maxIterations = 0;
    }

    system->context->command = moveAnim->command;
    system->context->unk_01 = moveAnim->unk_01;
    system->context->move = moveAnim->move;
    system->context->damage = moveAnim->damage;
    system->context->power = moveAnim->power;
    system->context->friendship = moveAnim->friendship;
    system->context->fieldConditions = moveAnim->fieldConditions;
    system->context->effectChance = moveAnim->effectChance;
    system->context->terrain = moveAnim->terrain;
    system->context->attacker = moveAnim->attacker;
    system->context->defender = moveAnim->defender;
    system->context->isTransformed = moveAnim->isTransformed;
    system->context->spriteSystem = battlerContext->spriteSystem;

    GF_ASSERT(battlerContext->spriteSystem != NULL);

    system->bgConfig = battlerContext->bgConfig;
    system->paletteData = battlerContext->paletteData;
    system->context->battleType = battlerContext->battleType;

    for (i = 0; i < MAX_BATTLERS; i++) {
        system->context->pokemonSpriteData[i] = battlerContext->pokemonSpriteData[i];
        system->context->battlerTypes[i] = battlerContext->battlerTypes[i];
        system->context->battlerSprites[i] = battlerContext->pokemonSprites[i];
        system->context->battlerSpecies[i] = battlerContext->battlerSpecies[i];
        system->context->battlerGenders[i] = battlerContext->battlerGenders[i];
        system->context->battlerShinyFlags[i] = battlerContext->battlerShinyFlags[i];
        system->context->battlerForms[i] = battlerContext->battlerForms[i];
        system->context->battlerPersonalities[i] = battlerContext->battlerPersonalities[i];
        system->context->battlerMoveEffects[i] = battlerContext->battlerMoveEffects[i];
    }

    system->battleBgRefs = battlerContext->battleBgRef;
    system->context->chatotCry = battlerContext->chatotCry;
    system->context->bgPaletteBuffer = battlerContext->bgPaletteBuffer;
    system->context->bgTiles = battlerContext->bgTiles;

    int moveID = move;
    if (moveID == MOVE_SECRET_POWER) {
        int terrainMoveTable[] = {
            [TERRAIN_PLAIN] = MOVE_MUD_SLAP,
            [TERRAIN_SAND] = MOVE_MUD_SLAP,
            [TERRAIN_GRASS] = MOVE_NEEDLE_ARM,
            [TERRAIN_PUDDLE] = MOVE_NEEDLE_ARM,
            [TERRAIN_MOUNTAIN] = MOVE_ROCK_THROW,
            [TERRAIN_CAVE] = MOVE_ROCK_THROW,
            [TERRAIN_SNOW] = MOVE_AVALANCHE,
            [TERRAIN_WATER] = MOVE_WATER_PULSE,
            [TERRAIN_ICE] = MOVE_ICE_SHARD,
            [TERRAIN_BUILDING] = MOVE_BODY_SLAM,
            [TERRAIN_GREAT_MARSH] = MOVE_MUD_SHOT,
            [TERRAIN_BRIDGE] = MOVE_GUST,
            [TERRAIN_AARON] = MOVE_BODY_SLAM
        };

        if (system->context->terrain >= TERRAIN_COUNT_DP) {
            moveID = MOVE_TRI_ATTACK;
        } else {
            moveID = terrainMoveTable[system->context->terrain];
        }
    }

    if (moveID == MOVE_NONE || moveID > NUM_VALID_MOVES) {
        moveID = MOVE_POUND;
    }

    system->moveArcID = battlerContext->moveArcID;
    system->scriptData = NARC_AllocAndReadWholeMemberByIndexPair(system->moveArcID, moveID, system->heapID);

    if (system->scriptData == NULL) {
        GF_ASSERT(system->scriptData != NULL);
        return FALSE;
    }

    system->scriptPtr = (u32 *)system->scriptData;
    system->bgLayerPriorities[BG_LAYER_MAIN_0] = Bg_GetPriority(system->bgConfig, BG_LAYER_MAIN_0);
    system->bgLayerPriorities[BG_LAYER_MAIN_1] = Bg_GetPriority(system->bgConfig, BG_LAYER_MAIN_1);
    system->bgLayerPriorities[BG_LAYER_MAIN_2] = Bg_GetPriority(system->bgConfig, BG_LAYER_MAIN_2);
    system->bgLayerPriorities[BG_LAYER_MAIN_3] = Bg_GetPriority(system->bgConfig, BG_LAYER_MAIN_3);

    for (i = 0; i < BATTLE_ANIM_SCRIPT_MAX_SPRITES; i++) {
        system->sprites[i] = NULL;
    }

    for (i = 0; i < BATTLE_ANIM_SCRIPT_MAX_POKEMON_SPRITES; i++) {
        system->pokemonSprites[i] = NULL;
        system->usedPokemonSprites[i] = FALSE;
    }

    system->bgAnim = NULL;
    system->executeAnimScriptFunc = BattleAnimScript_Execute;
    system->scriptDelay = 0;

    if (BattleAnimSystem_IsContest(system) == TRUE) {
        system->baseBgPalettes = 0x7;
    } else {
        system->baseBgPalettes = 0xFF;
    }

    system->moveActive = TRUE;

    return TRUE;
}

BOOL BattleAnimSystem_ExecuteScript(BattleAnimSystem *system);

BOOL BattleAnimSystem_IsMoveActive(BattleAnimSystem *system);

BOOL BattleAnimSystem_FreeScriptData(BattleAnimSystem *system);

BOOL BattleAnimSystem_IsActive(BattleAnimSystem *system);

SysTask *BattleAnimSystem_StartAnimTaskEx(BattleAnimSystem *system, SysTaskFunc func, void *param, u32 priority);

SysTask *BattleAnimSystem_StartAnimTask(BattleAnimSystem *system, SysTaskFunc func, void *param);

SysTask *BattleAnimSystem_StartSoundTask(BattleAnimSystem *system, SysTaskFunc func, void *param, u32 priority);

void BattleAnimSystem_EndAnimTask(BattleAnimSystem *system, SysTask *task);

void BattleAnimSystem_EndSoundTask(BattleAnimSystem *system, SysTask *task);

u16 BattleAnimSystem_GetAttacker(BattleAnimSystem *system);

u16 BattleAnimSystem_GetDefender(BattleAnimSystem *system);

ParticleSystem *BattleAnimSystem_GetCurrentParticleSystem(BattleAnimSystem *system);

ParticleSystem *BattleAnimSystem_GetParticleSystem(BattleAnimSystem *system, int index);

SPLEmitter *BattleAnimSystem_GetEmitter(BattleAnimSystem *system, int index);

BgConfig *BattleAnimSystem_GetBgConfig(BattleAnimSystem *system);

s32 BattleAnimSystem_GetScriptVar(BattleAnimSystem *system, int id);

ManagedSprite *BattleAnimSystem_GetSprite(BattleAnimSystem *system, int index);

ManagedSprite *BattleAnimSystem_GetPokemonSprite(BattleAnimSystem *system, int index);

SpriteManager *BattleAnimSystem_GetPokemonSpriteManager(BattleAnimSystem *system);

SpriteManager *BattleAnimSystem_GetPrimarySpriteManager(BattleAnimSystem *system);

SpriteSystem *BattleAnimSystem_GetSpriteSystem(BattleAnimSystem *system);

extern BOOL (*const sBattleAnimSoundFuncs[BATTLE_ANIM_SOUND_TASK_COUNT])(BattleAnimSoundContext *);

BattleAnimSoundContext *BattleAnimSystem_CreateSoundContext(BattleAnimSystem *system);

void BattleAnimSystem_StartSoundTaskInternal(BattleAnimSystem *system, BattleAnimSoundContext *ctx);

void BattleAnimSound_Task(SysTask *task, void *param);

BOOL BattleAnimSoundFunc_None(BattleAnimSoundContext *ctx);

BOOL BattleAnimSoundFunc_Pan(BattleAnimSoundContext *ctx);

BOOL BattleAnimSoundFunc_Pan2(BattleAnimSoundContext *ctx);

BOOL BattleAnimSoundFunc_Pan3(BattleAnimSoundContext *ctx);

BOOL BattleAnimSoundFunc_Repeat(BattleAnimSoundContext *ctx);

BOOL BattleAnimSoundFunc_Delay(BattleAnimSoundContext *ctx);

#define BATTLE_ANIM_SCRIPT_CMD_COUNT 85

extern const BattleAnimScriptCmd sBattleAnimScriptCmdTable[BATTLE_ANIM_SCRIPT_CMD_COUNT];

void BattleAnimSystem_SetDefaultAlphaBlending(void);

inline void BattleAnimScript_Next(BattleAnimSystem *system);

inline void BattleAnimScript_JumpTo(BattleAnimSystem *system, u32 *dst);

inline void BattleAnimScript_JumpBy(BattleAnimSystem *system, u32 offset);

inline int BattleAnimScript_ReadWord(u32 *scriptPtr);

void BattleAnimScriptCmd_WaitForLRX(BattleAnimSystem *system);

void BattleAnimScriptCmd_Delay(BattleAnimSystem *system);

void BattleAnimScriptCmd_WaitForAnimTasks(BattleAnimSystem *system);

void BattleAnimScriptCmd_SetVar(BattleAnimSystem *system);

void BattleAnimScriptCmd_ResetVars(BattleAnimSystem *system);

int BattleAnimSystem_GetMoveInfo(BattleAnimSystem *system, enum BattleAnimMoveInfoType info);

void BattlerSpriteContext_InitFromSystem(BattleAnimSystem *system, BattlerSpriteContext *battlerSpriteCtx, int animParticipantMode);

void BattleAnimScriptCmd_StartBattlerSlideIn(BattleAnimSystem *system);

void BattleAnimScriptCmd_StartBattlerSlideOut(BattleAnimSystem *system);

void BattleAnimScriptCmd_BeginLoop(BattleAnimSystem *system);

void BattleAnimScriptCmd_EndLoop(BattleAnimSystem *system);

void BattleAnimScriptCmd_End(BattleAnimSystem *system);

void BattleAnimScriptCmd_CreateEmitter(BattleAnimSystem *system);

void BattleAnimScriptCmd_CreateEmitterEx(BattleAnimSystem *system);

#define _ 0xFF
int BattleAnimSystem_GetParticleResIdxForMove(BattleAnimSystem *system);

int BattleAnimSystem_GetParticleResIdxForFriendlyFire(BattleAnimSystem *system);
#undef _

void BattleAnimScriptCmd_CreateEmitterForMove(BattleAnimSystem *system);

void BattleAnimScriptCmd_CreateEmitterForFriendlyFire(BattleAnimSystem *system);

void BattleAnimScriptCmd_WaitForAllEmitters(BattleAnimSystem *system);

void BattleAnimScriptCmd_LoadParticleSystem(BattleAnimSystem *system);

void BattleAnimScriptCmd_LoadDebugParticleSystem(BattleAnimSystem *system);

void BattleAnimScriptCmd_UnloadParticleSystem(BattleAnimSystem *system);

void BattleAnimScriptCmd_Call(BattleAnimSystem *system);

void BattleAnimScriptCmd_Return(BattleAnimSystem *system);

void BattleAnimScriptCmd_JumpIfEqual(BattleAnimSystem *system);

void BattleAnimScriptCmd_JumpIfUnk_01(BattleAnimSystem *system);

void BattleAnimScriptCmd_CallFunc(BattleAnimSystem *system);

void BattleAnimScriptCmd_JumpIfEffectChanceOdd(BattleAnimSystem *system);

void BattleAnimScriptCmd_JumpIfBattlerSide(BattleAnimSystem *system);

void BattleAnimScriptCmd_JumpIfWeather(BattleAnimSystem *system);

void BattleAnimScriptCmd_JumpIfContest(BattleAnimSystem *system);

void BattleAnimScriptCmd_JumpIfFriendlyFire(BattleAnimSystem *system);

void BattleAnimScriptCmd_JumpIfEffectChance(BattleAnimSystem *system);

void BattleAnimScriptCmd_Jump(BattleAnimSystem *system);

int BattleAnimSystem_GetBattlerWithRole(BattleAnimSystem *system, int role);

void BattleAnimSystem_SpriteTrackingTaskFunc(SysTask *task, void *param);

void BattleAnimSystem_BgTrackingTaskFunc(SysTask *task, void *param);

void BattleAnimSystem_CancelTrackingTask(BattleAnimSystem *system, enum BattleAnimTrackingTask task);

void BattleAnimScriptCmd_Nop0(BattleAnimSystem *);

void BattleAnimScriptCmd_Nop1(BattleAnimSystem *);

void BattleAnimScriptCmd_LoadPokemonSpriteIntoBg(BattleAnimSystem *system);

void BattleAnimScriptCmd_RemovePokemonSpriteFromBg(BattleAnimSystem *system);

void BattleAnimScriptCmd_InitPokemonSpriteManager(BattleAnimSystem *system);

void BattleAnimScriptCmd_LoadPokemonSpriteDummyResources(BattleAnimSystem *system);

void BattleAnimScriptCmd_AddPokemonSprite(BattleAnimSystem *system);

void BattleAnimScriptCmd_FreePokemonSpriteManager(BattleAnimSystem *system);

void BattleAnimScriptCmd_RemovePokemonSprite(BattleAnimSystem *system);

void BattleAnimPokemonSprite_DrawTask(SysTask *task, void *param);

void BattleAnimScriptCmd_StartPokemonSpriteDrawTask(BattleAnimSystem *system);

void BattleAnimScriptCmd_StopPokemonSpriteDrawTask(BattleAnimSystem *system);

void BattleAnimScriptCmd_CancelTrackingTask(BattleAnimSystem *system);

void BattleAnimScriptCmd_SetCameraProjection(BattleAnimSystem *system);

void BattleAnimScriptCmd_SetCameraFlip(BattleAnimSystem *system);

void BattleAnimScriptCmd_Nop7(BattleAnimSystem *);

void BattleAnimScriptCmd_Nop8(BattleAnimSystem *);

extern BOOL (*const sBattleBgSwitchFuncs[6])(SysTask *, BattleBgSwitch *);

extern BOOL (*const sBattleBgAnimFuncs[7])(BattleBgSwitch *);

BOOL BattleBgSwitch_ShouldBeReversed(BattleBgSwitch *bgSwitch, BattleAnimSystem *system, int var);

void BattleBgSwitch_SetBg(BattleBgSwitch *bgSwitch, BattleAnimSystem *system, enum BgLayer bgLayer, int bgID);

BOOL BattleBgSwitch_IsFlagSet(int flags, int flag);

void BattleBgSwitch_ApplyFlags(BattleBgSwitch *bgSwitch);

BattleBgSwitch *BattleAnimSystem_CreateBgSwitch(BattleAnimSystem *system);

BOOL BattleBgSwitch_Blend(SysTask *task, BattleBgSwitch *bgSwitch);

BOOL BattleBgRestore_Blend(SysTask *task, BattleBgSwitch *bgSwitch);

BOOL BattleBgSwitch_Fade(SysTask *task, BattleBgSwitch *bgSwitch);

BOOL BattleBgRestore_Fade(SysTask *task, BattleBgSwitch *bgSwitch);

BOOL BattleBgSwitch_FlagsOnly(SysTask *task, BattleBgSwitch *bgSwitch);

BOOL BattleBgRestore_FlagsOnly(SysTask *task, BattleBgSwitch *bgSwitch);

void BattleBgAnimTask_Move(SysTask *task, void *param);

void BattleAnimSystem_CancelBgAnim(BattleAnimSystem *system);

int BattleAnimSystem_GetBaseBgPalettes(BattleAnimSystem *system);

BOOL BattleBgSwitch_AnimNone(BattleBgSwitch *bgSwitch);

BOOL BattleBgSwitch_AnimMoveStart(BattleBgSwitch *bgSwitch);

BOOL BattleBgSwitch_AnimStartWave(BattleBgSwitch *bgSwitch);

BOOL BattleBgSwitch_AnimRegisterWave(BattleBgSwitch *bgSwitch);

void BattleBgAnim_WaveTask(SysTask *task, void *param);

void BattleAnimSystem_LoadBaseBg(BattleAnimSystem *system, enum BgLayer bgLayer);

void BattleAnimSystem_UnloadBaseBg(BattleAnimSystem *system, enum BgLayer bgLayer);

BOOL BattleBgSwitch_AnimStop(BattleBgSwitch *bgSwitch);

BOOL BattleBgSwitch_AnimCancel(BattleBgSwitch *bgSwitch);

void BattleBgSwitchTask_Start(SysTask *task, void *param);

void BattleAnimScriptCmd_SwitchBg(BattleAnimSystem *system);

void BattleAnimScriptCmd_SetBgSwitchVar(BattleAnimSystem *system);

void BattleAnimScriptCmd_RestoreBg(BattleAnimSystem *system);

void BattleAnimScriptCmd_WaitForPartialBgSwitch(BattleAnimSystem *system);

void BattleAnimScriptCmd_WaitForBgSwitch(BattleAnimSystem *system);

void BattleAnimScriptCmd_SetBg(BattleAnimSystem *system);

void BattleAnimScriptCmd_SwitchBgEx(BattleAnimSystem *system);

void BattleAnimScriptCmd_Nop4(BattleAnimSystem *);

void BattleAnimScriptCmd_Nop5(BattleAnimSystem *);

void BattleAnimScriptCmd_Nop6(BattleAnimSystem *);

void BattleAnimScriptCmd_Nop9(BattleAnimSystem *);

void BattleAnimScriptCmd_Nop10(BattleAnimSystem *);

void BattleAnimScriptCmd_PlaySoundEffect(BattleAnimSystem *system);

void BattleAnimScriptCmd_StopSoundEffect(BattleAnimSystem *system);

void BattleAnimScriptCmd_PlayPannedSoundEffect(BattleAnimSystem *system);

void BattleAnimScriptCmd_PanSoundEffects(BattleAnimSystem *system);

void BattleAnimScriptCmd_PlayMovingSoundEffectAtkDef(BattleAnimSystem *system);

void BattleAnimScriptCmd_PlayMovingSoundEffectNoCorrection(BattleAnimSystem *system);

void BattleAnimScriptCmd_PlayMovingSoundEffectAtkDef2(BattleAnimSystem *system);

void BattleAnimScriptCmd_PlayLoopedSoundEffect(BattleAnimSystem *system);

void BattleAnimScriptCmd_PlayDelayedSoundEffect(BattleAnimSystem *system);

void BattleAnimScriptCmd_Nop3(BattleAnimSystem *);

void BattleAnimScriptCmd_WaitForSoundEffects(BattleAnimSystem *system);

void BattleAnimScriptCmd_SetBG0BG1AlphaBlending(BattleAnimSystem *system);

void BattleAnimScriptCmd_SetDefaultAlphaBlending(BattleAnimSystem *system);

void BattleAnimScriptCmd_Nop2(BattleAnimSystem *);

void BattleAnimScriptCmd_InitSpriteManager(BattleAnimSystem *system);

void BattleAnimScriptCmd_LoadCharResObj(BattleAnimSystem *system);

void BattleAnimScriptCmd_LoadPlttRes(BattleAnimSystem *system);

void BattleAnimScriptCmd_LoadCellResObj(BattleAnimSystem *system);

void BattleAnimScriptCmd_LoadAnimResObj(BattleAnimSystem *system);

void BattleAnimScriptCmd_AddSpriteWithFunc(BattleAnimSystem *system);

void BattleAnimScriptCmd_AddSprite(BattleAnimSystem *system);

void BattleAnimScriptCmd_FreeSpriteManager(BattleAnimSystem *system);

void BattleAnimScriptCmd_SetPokemonSpriteVisible(BattleAnimSystem *system);

void BattleAnimScriptCmd_SetExtraParams(BattleAnimSystem *system);

void BattleAnimScriptCmd_PlayPokemonCry(BattleAnimSystem *system);

void BattleAnimScriptCmd_WaitForPokemonCries(BattleAnimSystem *system);

void BattleAnimScriptCmd_Nop11(BattleAnimSystem *);

BattleAnimScriptCmd BattleAnimSystem_GetScriptCmd(u32 id);

int BattleAnimContext_GetUnk_01(BattleAnimContext *ctx);

s8 BattleAnimSound_CorrectPanDirection(BattleAnimSystem *system, s8 pan);

s8 BattleAnimSound_CorrectStepDirection(s8 start, s8 end, s8 step);

BOOL BattleAnimSystem_GetExtraParams(BattleAnimSystem *system, int params[], int count);

SpriteTemplate BattleAnimSystem_GetLastSpriteTemplate(BattleAnimSystem *system);

int BattleAnimSystem_GetBattlerType(BattleAnimSystem *system, int battler);

int BattleAnimSystem_GetBattlerGender(BattleAnimSystem *system, int battler);

int BattleAnimSystem_GetBattlerSpecies(BattleAnimSystem *system, int battler);

int BattleAnimSystem_GetBattlerForm(BattleAnimSystem *system, int battler);

int BattleAnimSystem_GetBattlerPersonality(BattleAnimSystem *system, int battler);

PokemonSprite *BattleAnimSystem_GetBattlerSprite(BattleAnimSystem *system, int battler);

PaletteData *BattleAnimSystem_GetPaletteData(BattleAnimSystem *system);

int BattleAnimSystem_GetBattlerSpritePaletteIndex(BattleAnimSystem *system, int battler);

int BattleAnimSystem_GetBattlerSpriteNarcID(BattleAnimSystem *system, int battler);

int BattleAnimSystem_GetBattlerSpriteOffset(BattleAnimSystem *system, int battler);

BOOL BattleAnimSystem_IsDoubleBattle(BattleAnimSystem *system);

BOOL BattleAnimSystem_IsBattlerSemiInvulnerable(BattleAnimSystem *system, int battler);

int BattleAnimSystem_GetPokemonSpritePriority(BattleAnimSystem *system);

enum BgLayer BattleAnimSystem_GetBgLayer(BattleAnimSystem *system, int bg);

int BattleAnimSystem_GetBgID(BattleAnimSystem *system, int bg);

int BattleAnimSystem_GetBgPriority(BattleAnimSystem *system, int bg);

void BattleAnimSystem_LoadBattleBgTiles(BattleAnimSystem *system, enum BgLayer layer);

void BattleAnimSystem_LoadBattleBgPaletteBuffer(BattleAnimSystem *system);

BOOL BattleAnimSystem_ShouldBattlerSpriteBeFlipped(BattleAnimSystem *system, int battlerRole);

extern const int sBgNarcIndices[58][BG_NARC_MEMBER_COUNT];

int BattleAnimSystem_GetBgNarcMemberIndex(int bgID, enum BgNarcMemberType type);

BattleMonOBJData *BattleMonOBJData_New(BattleSystem *battleSys, enum HeapID heapID, int battlerIdx);

BattleMonOBJData *BattleMonOBJData_NewAll(BattleSystem *battleSys, enum HeapID heapID);

void BattleMonOBJData_Free(BattleMonOBJData *btlMonObjData);

void BattleMonOBJData_FreeForBattler(BattleMonOBJData *btlMonObjData, int battler);

int BattleMonOBJData_GetBattlerType(BattleMonOBJData *btlMonObjData);
