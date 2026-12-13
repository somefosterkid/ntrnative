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
#include "dpcall/GfGfxLoader_LoadScrnData.h"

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

static inline void BattleAnimScript_Next(BattleAnimSystem *system);
static inline void BattleAnimScript_JumpTo(BattleAnimSystem *system, u32 *dst);
static inline void BattleAnimScript_JumpBy(BattleAnimSystem *system, u32 offset);
static inline int BattleAnimScript_ReadWord(u32 *scriptPtr);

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

BOOL BattleAnimSystem_StartMove(BattleAnimSystem *system, MoveAnimation *moveAnim, u16 move, BattleAnimBattlerContext *battlerContext);

BOOL BattleAnimSystem_ExecuteScript(BattleAnimSystem *system)
{
    if (BattleAnimSystem_IsActive(system) == FALSE) {
        return FALSE;
    }

    system->executeAnimScriptFunc(system);
    return TRUE;
}

BOOL BattleAnimSystem_IsMoveActive(BattleAnimSystem *system)
{
    return system->moveActive == TRUE;
}

BOOL BattleAnimSystem_FreeScriptData(BattleAnimSystem *system)
{
    if (system->scriptData == NULL) {
        GF_ASSERT(system->scriptData);
        return FALSE;
    }

    Heap_Free(system->scriptData);
    return TRUE;
}

BOOL BattleAnimSystem_IsActive(BattleAnimSystem *system)
{
    if (system == NULL) {
        return FALSE;
    }

    return system->isActive == TRUE;
}

SysTask *BattleAnimSystem_StartAnimTaskEx(BattleAnimSystem *system, SysTaskFunc func, void *param, u32 priority)
{
    return BattleAnimSystem_StartTask(BATTLE_ANIM_TASK_KIND_EFFECT, system, func, param, priority);
}

SysTask *BattleAnimSystem_StartAnimTask(BattleAnimSystem *system, SysTaskFunc func, void *param)
{
    return BattleAnimSystem_StartTask(BATTLE_ANIM_TASK_KIND_EFFECT, system, func, param, 1100);
}

SysTask *BattleAnimSystem_StartSoundTask(BattleAnimSystem *system, SysTaskFunc func, void *param, u32 priority)
{
    return BattleAnimSystem_StartTask(BATTLE_ANIM_TASK_KIND_SOUND, system, func, param, priority);
}

void BattleAnimSystem_EndAnimTask(BattleAnimSystem *system, SysTask *task)
{
    BattleAnimSystem_EndTask(BATTLE_ANIM_TASK_KIND_EFFECT, system, task);
}

void BattleAnimSystem_EndSoundTask(BattleAnimSystem *system, SysTask *task)
{
    BattleAnimSystem_EndTask(BATTLE_ANIM_TASK_KIND_SOUND, system, task);
}

u16 BattleAnimSystem_GetAttacker(BattleAnimSystem *system)
{
    return system->context->attacker;
}

u16 BattleAnimSystem_GetDefender(BattleAnimSystem *system)
{
    return system->context->defender;
}

ParticleSystem *BattleAnimSystem_GetCurrentParticleSystem(BattleAnimSystem *system)
{
    return system->context->particleSystems[system->context->currentParticleSystem];
}

ParticleSystem *BattleAnimSystem_GetParticleSystem(BattleAnimSystem *system, int index)
{
    return system->context->particleSystems[index];
}

SPLEmitter *BattleAnimSystem_GetEmitter(BattleAnimSystem *system, int index)
{
    return system->context->emitters[index];
}

BgConfig *BattleAnimSystem_GetBgConfig(BattleAnimSystem *system)
{
    return system->bgConfig;
}

s32 BattleAnimSystem_GetScriptVar(BattleAnimSystem *system, int id)
{
    GF_ASSERT(id < BATTLE_ANIM_SCRIPT_VAR_COUNT);
    return system->scriptVars[id];
}

ManagedSprite *BattleAnimSystem_GetSprite(BattleAnimSystem *system, int index)
{
    GF_ASSERT(index < BATTLE_ANIM_SCRIPT_MAX_SPRITES);
    GF_ASSERT(system != NULL);
    GF_ASSERT(system->sprites[index] != NULL);

    return system->sprites[index];
}

ManagedSprite *BattleAnimSystem_GetPokemonSprite(BattleAnimSystem *system, int index)
{
    GF_ASSERT(index < BATTLE_ANIM_SCRIPT_MAX_POKEMON_SPRITES);
    GF_ASSERT(system != NULL);
    GF_ASSERT(system->pokemonSprites[index] != NULL);

    return system->pokemonSprites[index];
}

SpriteManager *BattleAnimSystem_GetPokemonSpriteManager(BattleAnimSystem *system)
{
    GF_ASSERT(system != NULL);
    return system->pokemonSpriteManager;
}

SpriteManager *BattleAnimSystem_GetPrimarySpriteManager(BattleAnimSystem *system)
{
    return system->spriteManagers[0];
}

SpriteSystem *BattleAnimSystem_GetSpriteSystem(BattleAnimSystem *system)
{
    return system->context->spriteSystem;
}

extern BOOL (*const sBattleAnimSoundFuncs[BATTLE_ANIM_SOUND_TASK_COUNT])(BattleAnimSoundContext *);

BattleAnimSoundContext *BattleAnimSystem_CreateSoundContext(BattleAnimSystem *system)
{
    BattleAnimSoundContext *ctx = Heap_Alloc(system->heapID, sizeof(BattleAnimSoundContext));
    if (ctx == NULL) {
        GF_ASSERT(FALSE);
        return NULL;
    }

    memset(ctx, 0, sizeof(BattleAnimSoundContext));
    system->activeSoundTasks++;

    return ctx;
}

void BattleAnimSystem_StartSoundTaskInternal(BattleAnimSystem *system, BattleAnimSoundContext *ctx)
{
    ctx->system = system;
    SysTask_Start(BattleAnimSound_Task, ctx, 1100);
}

void BattleAnimSound_Task(SysTask *task, void *param)
{
    BattleAnimSoundContext *ctx = param;

    BOOL result = sBattleAnimSoundFuncs[ctx->type](ctx);
    if (result == FALSE) {
        if (ctx->system->activeSoundTasks != 0) {
            ctx->system->activeSoundTasks--;
        }

        Heap_Free(ctx);
        SysTask_Done(task);
    }
}

BOOL BattleAnimSoundFunc_None(BattleAnimSoundContext *ctx)
{
    return FALSE;
}

BOOL BattleAnimSoundFunc_Pan(BattleAnimSoundContext *ctx)
{
    if (ctx->tickCount++ < ctx->applyInterval) {
        return TRUE;
    }

    BOOL isActive = TRUE;

    ctx->tickCount = 0;
    ctx->curPan += ctx->panStep;

    if (ctx->panStep == 0) {
        isActive = FALSE;
    } else if (ctx->startPan < ctx->endPan) {
        if (ctx->curPan >= ctx->endPan) {
            isActive = FALSE;
        }
    } else {
        if (ctx->curPan <= ctx->endPan) {
            isActive = FALSE;
        }
    }

    Sound_PanAllEffects(ctx->curPan);

    if (!Sound_IsEffectPlaying(ctx->effectID)) {
        return FALSE;
    }

    return isActive;
}

BOOL BattleAnimSoundFunc_Pan2(BattleAnimSoundContext *ctx)
{
    return BattleAnimSoundFunc_Pan(ctx);
}

BOOL BattleAnimSoundFunc_Pan3(BattleAnimSoundContext *ctx)
{
    return BattleAnimSoundFunc_Pan(ctx);
}

BOOL BattleAnimSoundFunc_Repeat(BattleAnimSoundContext *ctx)
{
    if (ctx->tickCount++ < ctx->applyInterval) {
        return TRUE;
    }

    BOOL isActive = TRUE;

    ctx->tickCount = 0;
    ctx->repeatCount--;

    Sound_PlayEffect(ctx->effectID);
    Sound_PanEffect(ctx->effectID, SOUND_PLAYBACK_TRACK_ALL, ctx->curPan);

    if (ctx->repeatCount == 0) {
        isActive = FALSE;
    }

    return isActive;
}

BOOL BattleAnimSoundFunc_Delay(BattleAnimSoundContext *ctx)
{
    BOOL isActive = TRUE;

    if ((ctx->applyInterval--) == 0) {
        Sound_PlayEffect(ctx->effectID);
        Sound_PanEffect(ctx->effectID, SOUND_PLAYBACK_TRACK_ALL, ctx->curPan);

        isActive = FALSE;
    }

    return isActive;
}

extern const BattleAnimScriptCmd sBattleAnimScriptCmdTable[1];

void BattleAnimSystem_SetDefaultAlphaBlending(void)
{
    G2_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, BATTLE_BG_BLENDMASK_ALL | GX_BLEND_PLANEMASK_OBJ | GX_BLEND_PLANEMASK_BD, 8, 8);
}

static inline void BattleAnimScript_Next(BattleAnimSystem *system)
{
    system->scriptPtr += 1;
}

static inline void BattleAnimScript_JumpTo(BattleAnimSystem *system, u32 *dst)
{
    system->scriptPtr = dst;
}

static inline void BattleAnimScript_JumpBy(BattleAnimSystem *system, u32 offset)
{
    system->scriptPtr += offset;
}

static inline int BattleAnimScript_ReadWord(u32 *scriptPtr)
{
    return *scriptPtr;
}

void BattleAnimScriptCmd_WaitForLRX(BattleAnimSystem *system)
{
    system->scriptDelay = 1;

    if (gSystem.heldKeys & PAD_BUTTON_L) {
        if (gSystem.heldKeys & PAD_BUTTON_R) {
            if (gSystem.pressedKeys & PAD_BUTTON_X) {
                BattleAnimScript_Next(system);
                system->scriptDelay = 0;
            }
        }
    }
}

void BattleAnimScriptCmd_Delay(BattleAnimSystem *system)
{
    BattleAnimScript_Next(system);

    system->scriptDelay = (u8)BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    system->executeAnimScriptFunc = BattleAnimScript_WaitForDelay;
}

void BattleAnimScriptCmd_WaitForAnimTasks(BattleAnimSystem *system)
{
    if (system->activeAnimTasks == 0) {
        BattleAnimScript_Next(system);
        system->scriptDelay = 0;
    } else {
        system->scriptDelay = 1;
    }
}

void BattleAnimScriptCmd_SetVar(BattleAnimSystem *system)
{
    BattleAnimScript_Next(system);
    u32 id = (u32)BattleAnimScript_ReadWord(system->scriptPtr);

    BattleAnimScript_Next(system);
    u32 value = (u32)BattleAnimScript_ReadWord(system->scriptPtr);

    BattleAnimScript_Next(system);

    if (id < BATTLE_ANIM_SCRIPT_VAR_COUNT) {
        system->scriptVars[id] = value;
    }
}

void BattleAnimScriptCmd_ResetVars(BattleAnimSystem *system)
{
    BattleAnimScript_Next(system);

    for (int i = 0; i < BATTLE_ANIM_SCRIPT_VAR_COUNT; i++) {
        system->scriptVars[i] = 0;
    }
}

int BattleAnimSystem_GetMoveInfo(BattleAnimSystem *system, enum BattleAnimMoveInfoType info)
{
    switch (info) {
    case BATTLE_ANIM_MOVE_INFO_DAMAGE:
        return system->context->damage;
    case BATTLE_ANIM_MOVE_INFO_POWER:
        return system->context->power;
    case BATTLE_ANIM_MOVE_INFO_FRIENDSHIP:
        return system->context->friendship;
    case BATTLE_ANIM_MOVE_INFO_FIELD_CONDITIONS:
        return system->context->fieldConditions;
    case BATTLE_ANIM_MOVE_INFO_EFFECT_CHANCE:
        return system->context->effectChance;
    case BATTLE_ANIM_MOVE_INFO_TERRAIN:
        return system->context->terrain;
    default:
        return 0;
    }
}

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

void BattleMonOBJData_FreeForBattler(BattleMonOBJData *btlMonObjData, int unused);

int BattleMonOBJData_GetBattlerType(BattleMonOBJData *btlMonObjData);
