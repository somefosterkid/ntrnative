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

extern const BattleAnimScriptCmd sBattleAnimScriptCmdTable[1];

void BattleAnimSystem_SetDefaultAlphaBlending(void);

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

BattleBgSwitch *BattleAnimSystem_CreateBgSwitch(BattleAnimSystem *system)
{
    BattleBgSwitch *bgSwitch = Heap_Alloc(system->heapID, sizeof(BattleBgSwitch));
    if (bgSwitch == NULL) {
        GF_ASSERT(FALSE);
        return NULL;
    }

    memset(bgSwitch, 0, sizeof(BattleBgSwitch));

    bgSwitch->unread_00 = 0;
    bgSwitch->state = 0;
    bgSwitch->battleAnimSystem = system;

    // A: 0% -> 100%
    // B: 100% -> 0%
    bgSwitch->blendCoeffA = 0;
    bgSwitch->blendCoeffB = 31;
    bgSwitch->targetBlendCoeffA = 31 - 2;
    bgSwitch->targetBlendCoeffB = 0 + 2;

    if (BattleAnimSystem_GetScriptVar(system, BATTLE_ANIM_VAR_BG_BLEND_TYPE) == BATTLE_BG_BLEND_PARTIAL) {
        // A: 0% -> 100%
        // B: 100% -> 50%
        bgSwitch->blendCoeffA = 0;
        bgSwitch->blendCoeffB = 31;
        bgSwitch->targetBlendCoeffA = 15;
        bgSwitch->targetBlendCoeffB = 7;
    }

    if (BattleAnimSystem_GetScriptVar(system, BATTLE_ANIM_VAR_BG_BLEND_TYPE) == BATTLE_BG_BLEND_INVERSE_PARTIAL) {
        // A: 50% -> 100%
        // B: 100% -> 0%
        bgSwitch->blendCoeffA = 7;
        bgSwitch->blendCoeffB = 15;
        bgSwitch->targetBlendCoeffA = 31 - 2;
        bgSwitch->targetBlendCoeffB = 0 + 2;
    }

    for (int i = 0; i < BATTLE_ANIM_SCRIPT_VAR_COUNT; i++) {
        bgSwitch->scriptVars[i] = system->scriptVars[i];
    }

    system->bgSwitchState = BATTLE_BG_SWITCH_STATE_RUNNING;

    return bgSwitch;
}

BOOL BattleBgSwitch_Blend(SysTask *task, BattleBgSwitch *bgSwitch)
{
    switch (bgSwitch->state) {
    case 0:
        // Load normal battle/contest BG BG_BASE
        BattleAnimSystem_LoadBaseBg(bgSwitch->battleAnimSystem, BATTLE_BG_BASE);

        int effectPrio = BattleAnimSystem_GetBgPriority(bgSwitch->battleAnimSystem, BATTLE_ANIM_BG_EFFECT);
        int basePrio = BattleAnimSystem_GetBgPriority(bgSwitch->battleAnimSystem, BATTLE_ANIM_BG_BASE);

        // BUG: Second call should pass basePrio instead of effectPrio
        Bg_SetPriority(BATTLE_BG_EFFECT, effectPrio);
        Bg_SetPriority(BATTLE_BG_BASE, effectPrio);
        Bg_ToggleLayer(BATTLE_BG_BASE, TRUE);

        bgSwitch->state++;
        break;

    case 1:
        Bg_SetControlParam(bgSwitch->battleAnimSystem->bgConfig, BATTLE_BG_EFFECT, BG_CONTROL_PARAM_CHAR_BASE, GX_BG_CHARBASE_0x0c000);

        if (BattleAnimSystem_IsContest(bgSwitch->battleAnimSystem) != TRUE) {
            Bg_SetControlParam(bgSwitch->battleAnimSystem->bgConfig, BATTLE_BG_EFFECT, BG_CONTROL_PARAM_COLOR_MODE, GX_BG_COLORMODE_16);
        }

        // Load new BG into effect BG
        BattleBgSwitch_SetBg(bgSwitch, bgSwitch->battleAnimSystem, BATTLE_BG_EFFECT, bgSwitch->bgID);

        // Set BG blending
        // blendCoeffB will, in all cases, have the higher value, thus BG2 (normal battle/contest BG) will be more visible
        G2_SetBlendAlpha(BATTLE_BG_BLENDMASK_BASE, BATTLE_BG_BLENDMASK_EFFECT, bgSwitch->blendCoeffB, bgSwitch->blendCoeffA);
        BattleBgSwitch_ApplyFlags(bgSwitch);

        bgSwitch->state++;

        // fallthrough
    case 2: {
        // Do blending
        int blendCoeffsDone = 0;

        if (bgSwitch->blendCoeffA < bgSwitch->targetBlendCoeffA) {
            bgSwitch->blendCoeffA += 2;
        } else {
            blendCoeffsDone++;
        }

        if (bgSwitch->blendCoeffB > bgSwitch->targetBlendCoeffB) {
            bgSwitch->blendCoeffB -= 2;
        } else {
            blendCoeffsDone++;
        }

        if (blendCoeffsDone == 2) {
            bgSwitch->blendCoeffA = bgSwitch->targetBlendCoeffA;
            bgSwitch->blendCoeffB = bgSwitch->targetBlendCoeffB;
            bgSwitch->state++;
        }

        G2_ChangeBlendAlpha(bgSwitch->blendCoeffB, bgSwitch->blendCoeffA);

        if (bgSwitch->state != 2) {
            return FALSE;
        }
    } break;

    default:
        return FALSE;
    }

    return TRUE;
}

BOOL BattleBgRestore_Blend(SysTask *task, BattleBgSwitch *bgSwitch)
{
    switch (bgSwitch->state) {
    case 0:
        // When this is called, BG2 would be at either 0% or 50% blending factor depending
        // on which blend type was used to initially switch the BG
        Bg_ToggleLayer(BATTLE_BG_BASE, TRUE);
        bgSwitch->state++;

        // fallthrough
    case 1: {
        int effectPrio = BattleAnimSystem_GetBgPriority(bgSwitch->battleAnimSystem, BATTLE_ANIM_BG_EFFECT);
        int basePrio = BattleAnimSystem_GetBgPriority(bgSwitch->battleAnimSystem, BATTLE_ANIM_BG_BASE);

        // BUG: Second call should pass basePrio instead of effectPrio
        Bg_SetPriority(BATTLE_BG_EFFECT, effectPrio);
        Bg_SetPriority(BATTLE_BG_BASE, effectPrio);

        G2_SetBlendAlpha(BATTLE_BG_BLENDMASK_BASE, BATTLE_BG_BLENDMASK_EFFECT, bgSwitch->blendCoeffA, bgSwitch->blendCoeffB);
        BattleBgSwitch_ApplyFlags(bgSwitch);

        bgSwitch->state++;
    }

        // fallthrough
    case 2: {
        // Do blending
        int blendCoeffsDone = 0;

        if (bgSwitch->blendCoeffA < bgSwitch->targetBlendCoeffA) {
            bgSwitch->blendCoeffA += 2;
        } else {
            blendCoeffsDone++;
        }

        if (bgSwitch->blendCoeffB > bgSwitch->targetBlendCoeffB) {
            bgSwitch->blendCoeffB -= 2;
        } else {
            blendCoeffsDone++;
        }

        if (blendCoeffsDone == 2) {
            bgSwitch->blendCoeffA = bgSwitch->targetBlendCoeffA + 2;
            bgSwitch->blendCoeffB = bgSwitch->targetBlendCoeffB - 2;
            bgSwitch->state++;
        }

        G2_ChangeBlendAlpha(bgSwitch->blendCoeffA, bgSwitch->blendCoeffB);
    } break;

    case 3:
        if (bgSwitch->bgMoveAnimActive == TRUE) {
            BattleAnimSystem_CancelBgAnim(bgSwitch->battleAnimSystem);
        }

        if (bgSwitch->bgWaveAnimActive == TRUE) {
            BattleAnimSystem_CancelBgAnim(bgSwitch->battleAnimSystem);
        }

        // Restore Effect BG and load regular battle/contest BG into it
        Bg_SetOffset(bgSwitch->battleAnimSystem->bgConfig, BATTLE_BG_EFFECT, BG_OFFSET_UPDATE_SET_X, 0);
        Bg_SetOffset(bgSwitch->battleAnimSystem->bgConfig, BATTLE_BG_EFFECT, BG_OFFSET_UPDATE_SET_Y, 0);
        Bg_SetControlParam(bgSwitch->battleAnimSystem->bgConfig, BATTLE_BG_EFFECT, BG_CONTROL_PARAM_CHAR_BASE, GX_BG_CHARBASE_0x10000);

        if (!BattleAnimSystem_IsContest(bgSwitch->battleAnimSystem)) {
            Bg_SetControlParam(bgSwitch->battleAnimSystem->bgConfig, BATTLE_BG_EFFECT, BG_CONTROL_PARAM_COLOR_MODE, GX_BG_COLORMODE_256);
            BattleAnimSystem_LoadBattleBgTiles(bgSwitch->battleAnimSystem, BATTLE_BG_EFFECT);
            BattleAnimSystem_LoadBattleBgPaletteBuffer(bgSwitch->battleAnimSystem);
        } else {
            Graphics_LoadTilesToBgLayer(bgSwitch->battleAnimSystem->battleBgRefs.narcID, bgSwitch->battleAnimSystem->battleBgRefs.tilesNarcMemberIdx, bgSwitch->battleAnimSystem->bgConfig, BATTLE_BG_EFFECT, 0, 0, TRUE, bgSwitch->battleAnimSystem->heapID);
            PaletteData_LoadBufferFromFileStart(bgSwitch->battleAnimSystem->paletteData, bgSwitch->battleAnimSystem->battleBgRefs.narcID, bgSwitch->battleAnimSystem->battleBgRefs.paletteNarcMemberIdx, bgSwitch->battleAnimSystem->heapID, 0, bgSwitch->battleAnimSystem->battleBgRefs.paletteSrcSize * PALETTE_SIZE_BYTES, bgSwitch->battleAnimSystem->battleBgRefs.paletteDestStart);
        }

        GfGfxLoader_LoadScrnData(bgSwitch->battleAnimSystem->battleBgRefs.narcID, bgSwitch->battleAnimSystem->battleBgRefs.tilemapNarcMemberIdx, bgSwitch->battleAnimSystem->bgConfig, BATTLE_BG_EFFECT, 0, 0, TRUE, bgSwitch->battleAnimSystem->heapID);
        bgSwitch->state++;
        break;

    case 4:
        // Restore blending and base BG
        if (!BattleAnimSystem_IsContest(bgSwitch->battleAnimSystem)) {
            Battle_SetDefaultBlend();
        } else {
            ov17_022413D8();
        }

        BattleAnimSystem_UnloadBaseBg(bgSwitch->battleAnimSystem, BATTLE_BG_BASE);
        bgSwitch->state++;
        break;

    default:
        return FALSE;
    }

    return TRUE;
}

BOOL BattleBgSwitch_Fade(SysTask *task, BattleBgSwitch *bgSwitch)
{
    switch (bgSwitch->state) {
    case 0:
        // Fade normal battle/contest palettes to black/white and
        // set effect BG palette to black/white immediately
        if (bgSwitch->fadeType == BATTLE_BG_FADE_TO_BLACK) {
            PaletteData_StartFade(bgSwitch->battleAnimSystem->paletteData, PLTTBUF_MAIN_BG_F, bgSwitch->battleAnimSystem->baseBgPalettes, 0, 0, 16, GX_RGBA(0, 0, 0, 0));
            PaletteData_BlendMulti(bgSwitch->battleAnimSystem->paletteData, PLTTBUF_MAIN_BG, BATTLE_BG_PALETTE_FLAG_EFFECT, 16, GX_RGBA(0, 0, 0, 0));
        } else {
            PaletteData_StartFade(bgSwitch->battleAnimSystem->paletteData, PLTTBUF_MAIN_BG_F, bgSwitch->battleAnimSystem->baseBgPalettes, 0, 0, 16, GX_RGBA(31, 31, 31, 1));
            PaletteData_BlendMulti(bgSwitch->battleAnimSystem->paletteData, PLTTBUF_MAIN_BG, BATTLE_BG_PALETTE_FLAG_EFFECT, 16, GX_RGBA(31, 31, 31, 1));
        }

        bgSwitch->state++;

        // fallthrough
    case 1:
        // Wait for palette fade
        if (PaletteData_GetSelectedBuffersMask(bgSwitch->battleAnimSystem->paletteData) != 0) {
            break;
        }

        // Load new BG data into effect BG
        Bg_SetControlParam(bgSwitch->battleAnimSystem->bgConfig, BATTLE_BG_EFFECT, BG_CONTROL_PARAM_COLOR_MODE, GX_BG_COLORMODE_16);
        BattleBgSwitch_SetBg(bgSwitch, bgSwitch->battleAnimSystem, BATTLE_BG_EFFECT, bgSwitch->bgID);

        // Fade effect BG palette back to normal
        if (bgSwitch->fadeType == BATTLE_BG_FADE_TO_BLACK) {
            PaletteData_StartFade(bgSwitch->battleAnimSystem->paletteData, PLTTBUF_MAIN_BG_F, BATTLE_BG_PALETTE_FLAG_EFFECT, 0, 16, 0, GX_RGBA(0, 0, 0, 0));
        } else {
            PaletteData_StartFade(bgSwitch->battleAnimSystem->paletteData, PLTTBUF_MAIN_BG_F, BATTLE_BG_PALETTE_FLAG_EFFECT, 0, 16, 0, GX_RGBA(31, 31, 31, 1));
        }

        BattleBgSwitch_ApplyFlags(bgSwitch);

        bgSwitch->battleAnimSystem->bgSwitchState = BATTLE_BG_SWITCH_STATE_PARTIAL;
        bgSwitch->state++;
        break;

    default:
        // Wait for effect palette fade
        if (PaletteData_GetSelectedBuffersMask(bgSwitch->battleAnimSystem->paletteData) != 0) {
            break;
        }

        return FALSE;
    }

    return TRUE;
}

BOOL BattleBgRestore_Fade(SysTask *task, BattleBgSwitch *bgSwitch)
{
    switch (bgSwitch->state) {
    case 0:
        BattleBgSwitch_ApplyFlags(bgSwitch);
        bgSwitch->state++;

        // fallthrough
    case 1:
        // Fade effect BG palette to black/white and
        // set normal battle/contest BG palettes to black/white
        if (bgSwitch->fadeType == BATTLE_BG_FADE_TO_BLACK) {
            PaletteData_StartFade(bgSwitch->battleAnimSystem->paletteData, PLTTBUF_MAIN_BG_F, BATTLE_BG_PALETTE_FLAG_EFFECT, 0, 0, 16, GX_RGBA(0, 0, 0, 0));
            PaletteData_BlendMulti(bgSwitch->battleAnimSystem->paletteData, PLTTBUF_MAIN_BG, bgSwitch->battleAnimSystem->baseBgPalettes, 16, GX_RGBA(0, 0, 0, 0));
        } else {
            PaletteData_StartFade(bgSwitch->battleAnimSystem->paletteData, PLTTBUF_MAIN_BG_F, BATTLE_BG_PALETTE_FLAG_EFFECT, 0, 0, 16, GX_RGBA(31, 31, 31, 1));
            PaletteData_BlendMulti(bgSwitch->battleAnimSystem->paletteData, PLTTBUF_MAIN_BG, bgSwitch->battleAnimSystem->baseBgPalettes, 16, GX_RGBA(31, 31, 31, 1));
        }

        bgSwitch->state++;

        // fallthrough
    case 2:
        // Wait for palette fade
        if (PaletteData_GetSelectedBuffersMask(bgSwitch->battleAnimSystem->paletteData) != 0) {
            break;
        }

        if (bgSwitch->bgMoveAnimActive == TRUE) {
            BattleAnimSystem_CancelBgAnim(bgSwitch->battleAnimSystem);
        }

        if (bgSwitch->bgWaveAnimActive == TRUE) {
            BattleAnimSystem_CancelBgAnim(bgSwitch->battleAnimSystem);
        }

        // Hide effect BG once palette is faded out
        Bg_ToggleLayer(BATTLE_BG_EFFECT, FALSE);

        if (!BattleAnimSystem_IsContest(bgSwitch->battleAnimSystem)) {
            Bg_SetControlParam(bgSwitch->battleAnimSystem->bgConfig, BATTLE_BG_EFFECT, 0, GX_BG_COLORMODE_256);
            BattleAnimSystem_LoadBattleBgTiles(bgSwitch->battleAnimSystem, BATTLE_BG_EFFECT);
            BattleAnimSystem_LoadBattleBgPaletteBuffer(bgSwitch->battleAnimSystem);
        } else {
            Graphics_LoadTilesToBgLayer(bgSwitch->battleAnimSystem->battleBgRefs.narcID, bgSwitch->battleAnimSystem->battleBgRefs.tilesNarcMemberIdx, bgSwitch->battleAnimSystem->bgConfig, BG_LAYER_MAIN_3, 0, 0, TRUE, bgSwitch->battleAnimSystem->heapID);
            PaletteData_LoadBufferFromFileStart(bgSwitch->battleAnimSystem->paletteData, bgSwitch->battleAnimSystem->battleBgRefs.narcID, bgSwitch->battleAnimSystem->battleBgRefs.paletteNarcMemberIdx, bgSwitch->battleAnimSystem->heapID, 0, bgSwitch->battleAnimSystem->battleBgRefs.paletteSrcSize * PALETTE_SIZE_BYTES, bgSwitch->battleAnimSystem->battleBgRefs.paletteDestStart);
        }

        GfGfxLoader_LoadScrnData(bgSwitch->battleAnimSystem->battleBgRefs.narcID, bgSwitch->battleAnimSystem->battleBgRefs.tilemapNarcMemberIdx, bgSwitch->battleAnimSystem->bgConfig, BG_LAYER_MAIN_3, 0, 0, TRUE, bgSwitch->battleAnimSystem->heapID);
        Bg_ToggleLayer(BATTLE_BG_EFFECT, TRUE);

        bgSwitch->state++;

        // fallthrough
    case 3:
        Bg_SetOffset(bgSwitch->battleAnimSystem->bgConfig, BATTLE_BG_EFFECT, BG_OFFSET_UPDATE_SET_X, 0);
        Bg_SetOffset(bgSwitch->battleAnimSystem->bgConfig, BATTLE_BG_EFFECT, BG_OFFSET_UPDATE_SET_Y, 0);

        if (bgSwitch->fadeType == BATTLE_BG_FADE_TO_BLACK) {
            PaletteData_StartFade(bgSwitch->battleAnimSystem->paletteData, PLTTBUF_MAIN_BG_F, bgSwitch->battleAnimSystem->baseBgPalettes, 0, 16, 0, GX_RGBA(0, 0, 0, 0));
        } else {
            PaletteData_StartFade(bgSwitch->battleAnimSystem->paletteData, PLTTBUF_MAIN_BG_F, bgSwitch->battleAnimSystem->baseBgPalettes, 0, 16, 0, GX_RGBA(31, 31, 31, 1));
        }

        bgSwitch->state++;

        // fallthrough
    default:
        // Wait for palette fade
        if (PaletteData_GetSelectedBuffersMask(bgSwitch->battleAnimSystem->paletteData) != 0) {
            break;
        }

        bgSwitch->battleAnimSystem->bgSwitchState = BATTLE_BG_SWITCH_STATE_PARTIAL;
        bgSwitch->state++;

        return FALSE;
    }

    return TRUE;
}

BOOL BattleBgSwitch_FlagsOnly(SysTask *task, BattleBgSwitch *bgSwitch)
{
    BattleBgSwitch_ApplyFlags(bgSwitch);
    return FALSE;
}

BOOL BattleBgRestore_FlagsOnly(SysTask *task, BattleBgSwitch *bgSwitch)
{
    BattleBgSwitch_ApplyFlags(bgSwitch);

    if (bgSwitch->bgMoveAnimActive == TRUE) {
        BattleAnimSystem_CancelBgAnim(bgSwitch->battleAnimSystem);
    }

    return FALSE;
}

void BattleBgAnimTask_Move(SysTask *task, void *param)
{
    BattleBgAnim *bgAnim = param;

    if (bgAnim->cancel == TRUE) {
        Heap_Free(bgAnim);
        SysTask_Done(task);
        return;
    }

    bgAnim->offsetX += bgAnim->stepX;
    bgAnim->offsetY += bgAnim->stepY;

    if (bgAnim->stepX != 0) {
        Bg_SetOffset(bgAnim->bgConfig, bgAnim->bg, BG_OFFSET_UPDATE_SET_X, bgAnim->offsetX);
    }

    if (bgAnim->stepY != 0) {
        Bg_SetOffset(bgAnim->bgConfig, bgAnim->bg, BG_OFFSET_UPDATE_SET_Y, bgAnim->offsetY);
    }
}

void BattleAnimSystem_CancelBgAnim(BattleAnimSystem *system)
{
    GF_ASSERT(system);

    if (system->bgAnim == NULL) {
        return;
    }

    system->bgAnim->cancel = TRUE;
}

int BattleAnimSystem_GetBaseBgPalettes(BattleAnimSystem *system)
{
    return system->baseBgPalettes;
}

BOOL BattleBgSwitch_AnimNone(BattleBgSwitch *bgSwitch)
{
    return FALSE;
}

BOOL BattleBgSwitch_AnimMoveStart(BattleBgSwitch *bgSwitch)
{
    BattleBgAnim *bgAnim = Heap_Alloc(bgSwitch->battleAnimSystem->heapID, sizeof(BattleBgAnim));

    bgAnim->bgConfig = bgSwitch->battleAnimSystem->bgConfig;
    bgAnim->offsetX = bgSwitch->battleAnimSystem->scriptVars[BATTLE_ANIM_VAR_BG_MOVE_START_X];
    bgAnim->offsetY = bgSwitch->battleAnimSystem->scriptVars[BATTLE_ANIM_VAR_BG_MOVE_START_Y];
    bgAnim->stepX = bgSwitch->battleAnimSystem->scriptVars[BATTLE_ANIM_VAR_BG_MOVE_STEP_X];
    bgAnim->stepY = bgSwitch->battleAnimSystem->scriptVars[BATTLE_ANIM_VAR_BG_MOVE_STEP_Y];
    bgAnim->bg = BATTLE_BG_EFFECT;
    bgAnim->unusedBg = BATTLE_BG_EFFECT;

    if (BattleBgSwitch_ShouldBeReversed(bgSwitch, bgSwitch->battleAnimSystem, BATTLE_ANIM_VAR_BG_ANIM_MODE) == TRUE) {
        bgAnim->stepX *= -1;
        bgAnim->stepY *= -1;
        bgAnim->offsetX *= -1;
        bgAnim->offsetY *= -1;
    }

    bgAnim->unused = TRUE;
    bgAnim->cancel = FALSE;

    bgSwitch->battleAnimSystem->bgAnim = bgAnim;
    bgSwitch->bgMoveAnimActive = TRUE;

    SysTask_Start(BattleBgAnimTask_Move, bgAnim, 0x1001);

    return FALSE;
}

BOOL BattleBgSwitch_AnimStartWave(BattleBgSwitch *bgSwitch)
{
    BattleAnimSystem *system = bgSwitch->battleAnimSystem;
    BattleBgAnim *battleBgAnim = Heap_Alloc(bgSwitch->battleAnimSystem->heapID, sizeof(BattleBgAnim));

    battleBgAnim->waveAnimCtx = Heap_Alloc(system->heapID, sizeof(WaveAnimContext));
    system->bgAnim = battleBgAnim;

    bgSwitch->bgWaveAnimActive = TRUE;

    battleBgAnim->cancel = FALSE;
    battleBgAnim->waveAnimCtx->bgScrollCtx = CustomBgScrollContext_New(
        BattleAnimUtil_GetHOffsetRegisterForBg(BattleAnimSystem_GetBgID(system, BATTLE_ANIM_BG_EFFECT)),
        BattleAnimUtil_MakeBgOffsetValue(0, 0),
        system->heapID);

    for (int i = 0; i < ((192 - 64) / 8); i++) {
        battleBgAnim->waveAnimCtx->strips[i].startScanline = (i * 8);
        battleBgAnim->waveAnimCtx->strips[i].endScanline = (battleBgAnim->waveAnimCtx->strips[i].startScanline + 8);
        battleBgAnim->waveAnimCtx->strips[i].scrollSpeed = sBgWaveScrollSpeeds[i];
        battleBgAnim->waveAnimCtx->strips[i].scrollAccum = 0;
        battleBgAnim->waveAnimCtx->strips[i].baseOffset = BattleAnimUtil_MakeBgOffsetValue(0, 0);

        if (BattleBgSwitch_ShouldBeReversed(bgSwitch, bgSwitch->battleAnimSystem, BATTLE_ANIM_VAR_BG_ANIM_MODE) == TRUE) {
            battleBgAnim->waveAnimCtx->strips[i].scrollSpeed *= -1;
        }
    }

    SysTask_Start(BattleBgAnim_WaveTask, battleBgAnim, 0x1000);
    return 0;
}

BOOL BattleBgSwitch_AnimRegisterWave(BattleBgSwitch *bgSwitch)
{
    bgSwitch->bgWaveAnimActive = TRUE;
    return FALSE;
}

void BattleBgAnim_WaveTask(SysTask *task, void *param)
{
    int stripIdx, scanline;
    WaveAnimContext *waveCtx = ((BattleBgAnim *)param)->waveAnimCtx;
    BattleBgAnim *bgAnim = param;

    if (bgAnim->cancel == 1) {
        CustomBgScrollContext_Free(bgAnim->waveAnimCtx->bgScrollCtx);
        Heap_Free(bgAnim->waveAnimCtx);
        Heap_Free(bgAnim);
        SysTask_Done(task);
        return;
    }

    u32 *buffer = CustomBgScrollContext_GetWriteBuffer(waveCtx->bgScrollCtx);

    for (stripIdx = 0; stripIdx < ((192 - 64) / 8); stripIdx++) {
        waveCtx->strips[stripIdx].scrollAccum += waveCtx->strips[stripIdx].scrollSpeed;

        for (scanline = waveCtx->strips[stripIdx].startScanline; scanline < waveCtx->strips[stripIdx].endScanline; scanline++) {
            s16 baseX, baseY;

            baseX = waveCtx->strips[stripIdx].baseOffset & 0xffff;
            baseY = waveCtx->strips[stripIdx].baseOffset >> 16;

            buffer[scanline] = BattleAnimUtil_MakeBgOffsetValue(baseX + waveCtx->strips[stripIdx].scrollAccum, baseY);
        }
    }
}

void BattleAnimSystem_LoadBaseBg(BattleAnimSystem *system, enum BgLayer bgLayer)
{
    int effectPrio = BattleAnimSystem_GetBgPriority(system, BATTLE_ANIM_BG_EFFECT);
    Bg_SetPriority(bgLayer, effectPrio);
    Bg_ToggleLayer(bgLayer, FALSE);

    if (BattleAnimSystem_IsContest(system) == TRUE) {
        Bg_SetControlParam(system->bgConfig, bgLayer, BG_CONTROL_PARAM_CHAR_BASE, GX_BG_CHARBASE_0x10000);
    } else {
        Bg_SetControlParam(system->bgConfig, bgLayer, BG_CONTROL_PARAM_COLOR_MODE, GX_BG_COLORMODE_256);
        Bg_SetControlParam(system->bgConfig, bgLayer, BG_CONTROL_PARAM_CHAR_BASE, GX_BG_CHARBASE_0x10000);
    }

    Bg_ClearTilemap(system->bgConfig, bgLayer);

    if (BattleAnimSystem_IsContest(system) == TRUE) {
        Graphics_LoadTilesToBgLayer(system->battleBgRefs.narcID, system->battleBgRefs.tilesNarcMemberIdx, system->bgConfig, bgLayer, 0, 0, TRUE, system->heapID);
    } else {
        BattleAnimSystem_LoadBattleBgTiles(system, bgLayer);
    }

    GfGfxLoader_LoadScrnData(system->battleBgRefs.narcID, system->battleBgRefs.tilemapNarcMemberIdx, system->bgConfig, bgLayer, 0, 0, TRUE, system->heapID);
}

void BattleAnimSystem_UnloadBaseBg(BattleAnimSystem *system, enum BgLayer bgLayer)
{
    int basePrio = BattleAnimSystem_GetBgPriority(system, BATTLE_ANIM_BG_BASE);
    Bg_SetPriority(bgLayer, basePrio);

    if (BattleAnimSystem_IsContest(system) == TRUE) {
        Bg_SetControlParam(system->bgConfig, bgLayer, BG_CONTROL_PARAM_CHAR_BASE, GX_BG_CHARBASE_0x0c000);
    } else {
        Bg_SetControlParam(system->bgConfig, bgLayer, BG_CONTROL_PARAM_COLOR_MODE, GX_BG_COLORMODE_16);
        Bg_SetControlParam(system->bgConfig, bgLayer, BG_CONTROL_PARAM_CHAR_BASE, GX_BG_CHARBASE_0x0c000);
    }

    Bg_ClearTilemap(system->bgConfig, bgLayer);
}

BOOL BattleBgSwitch_AnimStop(BattleBgSwitch *bgSwitch)
{
    bgSwitch->bgMoveAnimActive = TRUE;
    return FALSE;
}

BOOL BattleBgSwitch_AnimCancel(BattleBgSwitch *bgSwitch)
{
    BattleAnimSystem_CancelBgAnim(bgSwitch->battleAnimSystem);
    return FALSE;
}

void BattleBgSwitchTask_Start(SysTask *task, void *param)
{
    BattleBgSwitch *bgSwitch = param;
    BOOL active = sBattleBgSwitchFuncs[bgSwitch->mode](task, bgSwitch);

    if (active == FALSE) {
        bgSwitch->battleAnimSystem->bgSwitchState = BATTLE_BG_SWITCH_STATE_NONE;

        Heap_Free(bgSwitch);
        SysTask_Done(task);
    }
}

void BattleAnimScriptCmd_SwitchBg(BattleAnimSystem *system)
{
    BattleBgSwitch *bgSwitch = BattleAnimSystem_CreateBgSwitch(system);

    bgSwitch->fadeType = BattleAnimSystem_GetScriptVar(system, BATTLE_ANIM_VAR_BG_FADE_TYPE);
    BattleAnimScript_Next(system);

    bgSwitch->bgID = BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    int param = BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    bgSwitch->mode = BATTLE_BG_SWITCH_MODE(param);
    bgSwitch->flags = BATTLE_BG_SWITCH_FLAGS(param);

    SysTask_Start(BattleBgSwitchTask_Start, bgSwitch, 1100);
}

void BattleAnimScriptCmd_SetBgSwitchVar(BattleAnimSystem *system)
{
    BattleAnimScript_Next(system);

    int var = BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    s16 value = BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    switch (var) {
    case BATTLE_ANIM_VAR_BG_MOVE_STEP_X:
        system->bgAnim->stepX = value;
        break;
    case BATTLE_ANIM_VAR_BG_MOVE_STEP_Y:
        system->bgAnim->stepY = value;
        break;
    case BATTLE_ANIM_VAR_BG_MOVE_START_X:
        system->bgAnim->offsetX = value;
        break;
    case BATTLE_ANIM_VAR_BG_MOVE_START_Y:
        // BUG: Should be offsetY, not offsetX
        system->bgAnim->offsetX = value;
        break;
    default:
        break;
    }
}

void BattleAnimScriptCmd_RestoreBg(BattleAnimSystem *system)
{
    BattleBgSwitch *bgSwitch = BattleAnimSystem_CreateBgSwitch(system);

    bgSwitch->fadeType = BattleAnimSystem_GetScriptVar(system, BATTLE_ANIM_VAR_BG_FADE_TYPE);
    BattleAnimScript_Next(system);

    bgSwitch->bgID = BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    int param = BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    bgSwitch->mode = BATTLE_BG_SWITCH_MODE(param) + BATTLE_BG_SWITCH_MODE_COUNT;
    bgSwitch->flags = BATTLE_BG_SWITCH_FLAGS(param);

    SysTask_Start(BattleBgSwitchTask_Start, bgSwitch, 1100);
}

void BattleAnimScriptCmd_WaitForPartialBgSwitch(BattleAnimSystem *system)
{
    if (system->bgSwitchState == BATTLE_BG_SWITCH_STATE_PARTIAL) {
        BattleAnimScript_Next(system);
        system->scriptDelay = 0;
    } else {
        system->scriptDelay = 1;
    }
}

void BattleAnimScriptCmd_WaitForBgSwitch(BattleAnimSystem *system)
{
    if (system->bgSwitchState == BATTLE_BG_SWITCH_STATE_NONE) {
        BattleAnimScript_Next(system);
        system->scriptDelay = 0;
    } else {
        system->scriptDelay = 1;
    }
}

void BattleAnimScriptCmd_SetBg(BattleAnimSystem *system)
{
    BattleAnimScript_Next(system);
    int bgID = BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    Graphics_LoadTilesToBgLayer(
        NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_BG,
        BattleAnimSystem_GetBgNarcMemberIndex(bgID, BG_NARC_MEMBER_NCGR),
        system->bgConfig,
        BG_LAYER_MAIN_3,
        0,
        0,
        TRUE,
        system->heapID);

    Graphics_LoadPalette(
        NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_BG,
        BattleAnimSystem_GetBgNarcMemberIndex(bgID, BG_NARC_MEMBER_NCLR),
        PAL_LOAD_MAIN_BG,
        0,
        0,
        system->heapID);

    GfGfxLoader_LoadScrnData(
        NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_BG,
        BattleAnimSystem_GetBgNarcMemberIndex(bgID, BG_NARC_MEMBER_NSCR1),
        system->bgConfig,
        BG_LAYER_MAIN_3,
        0,
        0,
        TRUE,
        system->heapID);
}

void BattleAnimScriptCmd_SwitchBgEx(BattleAnimSystem *system)
{
    BattleBgSwitch *bgSwitch = BattleAnimSystem_CreateBgSwitch(system);

    BattleAnimScript_Next(system);

    int battleBgPlayerAttack = BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    int battleBgEnemyAttack = BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    int contestBg = BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    if (BattleAnimSystem_IsContest(system) == TRUE) {
        bgSwitch->bgID = contestBg;
    } else {
        if (BattleAnimUtil_GetBattlerSide(system, system->context->defender) == BTLSCR_PLAYER) {
            bgSwitch->bgID = battleBgEnemyAttack;
        } else {
            bgSwitch->bgID = battleBgPlayerAttack;
        }
    }

    SysTask_Start(BattleBgSwitchTask_Start, bgSwitch, 1100);
}

void BattleAnimScriptCmd_Nop4(BattleAnimSystem *)
{
    return;
}

void BattleAnimScriptCmd_Nop5(BattleAnimSystem *)
{
    return;
}

void BattleAnimScriptCmd_Nop6(BattleAnimSystem *)
{
    return;
}

void BattleAnimScriptCmd_Nop9(BattleAnimSystem *)
{
    return;
}

void BattleAnimScriptCmd_Nop10(BattleAnimSystem *)
{
    return;
}

void BattleAnimScriptCmd_PlaySoundEffect(BattleAnimSystem *system)
{
    BattleAnimScript_Next(system);

    u16 effectID = BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    Sound_PlayEffect(effectID);
}

void BattleAnimScriptCmd_StopSoundEffect(BattleAnimSystem *system)
{
    BattleAnimScript_Next(system);

    u16 effectID = BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    Sound_StopEffect(effectID, 0);
}

void BattleAnimScriptCmd_PlayPannedSoundEffect(BattleAnimSystem *system)
{
    BattleAnimScript_Next(system);

    u16 effectID = (u16)BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    int pan = (int)BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    pan = BattleAnimSound_CorrectPanDirection(system, pan);

    Sound_PlayEffect(effectID);
    Sound_PanEffect(effectID, SOUND_PLAYBACK_TRACK_ALL, pan);
}

void BattleAnimScriptCmd_PanSoundEffects(BattleAnimSystem *system)
{
    BattleAnimScript_Next(system);

    int pan = (int)BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    Sound_PanAllEffects(BattleAnimSound_CorrectPanDirection(system, pan));
}

void BattleAnimScriptCmd_PlayMovingSoundEffectAtkDef(BattleAnimSystem *system)
{
    BattleAnimSoundContext *ctx = BattleAnimSystem_CreateSoundContext(system);
    memset(ctx, 0, sizeof(BattleAnimSoundContext));

    ctx->type = BATTLE_ANIM_SOUND_TASK_PAN;

    BattleAnimScript_Next(system);

    ctx->effectID = (u16)BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    ctx->startPan = (int)BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    ctx->endPan = (int)BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    ctx->panStep = (int)BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    ctx->applyInterval = (u8)BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    ctx->startPan = BattleAnimSound_CorrectPanDirection(system, ctx->startPan);
    ctx->endPan = BattleAnimSound_CorrectPanDirection(system, ctx->endPan);
    ctx->panStep = BattleAnimSound_CorrectStepDirection(ctx->startPan, ctx->endPan, ctx->panStep);

    Sound_PlayEffect(ctx->effectID);
    Sound_PanEffect(ctx->effectID, SOUND_PLAYBACK_TRACK_ALL, ctx->startPan);

    BattleAnimSystem_StartSoundTaskInternal(system, ctx);
}

void BattleAnimScriptCmd_PlayMovingSoundEffectNoCorrection(BattleAnimSystem *system)
{
    BattleAnimSoundContext *ctx = BattleAnimSystem_CreateSoundContext(system);
    memset(ctx, 0, sizeof(BattleAnimSoundContext));

    ctx->type = BATTLE_ANIM_SOUND_TASK_PAN_2;
    BattleAnimScript_Next(system);

    ctx->effectID = (u16)BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    ctx->startPan = (s8)BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    ctx->endPan = (s8)BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    ctx->panStep = (s8)BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    ctx->applyInterval = (u8)BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    Sound_PlayEffect(ctx->effectID);
    Sound_PanEffect(ctx->effectID, SOUND_PLAYBACK_TRACK_ALL, ctx->startPan);

    BattleAnimSystem_StartSoundTaskInternal(system, ctx);
}

void BattleAnimScriptCmd_PlayMovingSoundEffectAtkDef2(BattleAnimSystem *system)
{
    BattleAnimSoundContext *ctx = BattleAnimSystem_CreateSoundContext(system);
    memset(ctx, 0, sizeof(BattleAnimSoundContext));

    ctx->type = BATTLE_ANIM_SOUND_TASK_PAN;
    BattleAnimScript_Next(system);

    ctx->effectID = (u16)BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    ctx->startPan = (s8)BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    ctx->endPan = (s8)BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    ctx->panStep = (s8)BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    ctx->applyInterval = (u8)BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    ctx->startPan = BattleAnimSound_CorrectPanDirection(system, ctx->startPan);
    ctx->endPan = BattleAnimSound_CorrectPanDirection(system, ctx->endPan);
    ctx->panStep = BattleAnimSound_CorrectPanDirection(system, ctx->panStep);

    Sound_PlayEffect(ctx->effectID);
    Sound_PanEffect(ctx->effectID, SOUND_PLAYBACK_TRACK_ALL, ctx->startPan);

    BattleAnimSystem_StartSoundTaskInternal(system, ctx);
}

void BattleAnimScriptCmd_PlayLoopedSoundEffect(BattleAnimSystem *system)
{
    BattleAnimSoundContext *ctx = BattleAnimSystem_CreateSoundContext(system);
    memset(ctx, 0, sizeof(BattleAnimSoundContext));

    ctx->type = BATTLE_ANIM_SOUND_TASK_REPEAT;
    BattleAnimScript_Next(system);

    ctx->effectID = (u16)BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    ctx->curPan = (s8)BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    ctx->applyInterval = (u8)BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    ctx->repeatCount = (u8)BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    ctx->tickCount = ctx->applyInterval;
    ctx->curPan = BattleAnimSound_CorrectPanDirection(system, ctx->curPan);

    BattleAnimSystem_StartSoundTaskInternal(system, ctx);
}

void BattleAnimScriptCmd_PlayDelayedSoundEffect(BattleAnimSystem *system)
{
    BattleAnimSoundContext *ctx = BattleAnimSystem_CreateSoundContext(system);
    memset(ctx, 0, sizeof(BattleAnimSoundContext));

    ctx->type = BATTLE_ANIM_SOUND_TASK_DELAY;

    BattleAnimScript_Next(system);

    ctx->effectID = (u16)BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    ctx->curPan = (s8)BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    ctx->applyInterval = (u8)BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    ctx->curPan = BattleAnimSound_CorrectPanDirection(system, ctx->curPan);

    BattleAnimSystem_StartSoundTaskInternal(system, ctx);
}

void BattleAnimScriptCmd_Nop3(BattleAnimSystem *)
{
    (void)0;
}

void BattleAnimScriptCmd_WaitForSoundEffects(BattleAnimSystem *system)
{
    if (system->activeSoundTasks) {
        system->scriptDelay = 1;
        system->soundEffectWaitTimer = 0;
        return;
    }

    if (Sound_IsAnyEffectPlaying()) {
        system->soundEffectWaitTimer++;

        if (system->soundEffectWaitTimer > 90) {
            system->soundEffectWaitTimer = 0;
        } else {
            system->scriptDelay = 1;
            return;
        }
    } else {
        system->scriptDelay = 0;
        system->soundEffectWaitTimer = 0;
        BattleAnimScript_Next(system);
    }
}

void BattleAnimScriptCmd_SetBG0BG1AlphaBlending(BattleAnimSystem *system)
{
    BattleAnimScript_Next(system);

    u16 ev1 = (u16)BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    u16 ev2 = (u16)BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG0, GX_BLEND_PLANEMASK_BG1, ev1, ev2);
}

void BattleAnimScriptCmd_SetDefaultAlphaBlending(BattleAnimSystem *system)
{
    BattleAnimSystem_SetDefaultAlphaBlending();
}

void BattleAnimScriptCmd_Nop2(BattleAnimSystem *)
{
    return;
}

void BattleAnimScriptCmd_InitSpriteManager(BattleAnimSystem *system)
{
    BattleAnimScript_Next(system);

    int id = BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    int maxSprites = BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    GF_ASSERT(system->spriteManagers[id] == NULL);
    system->spriteManagers[id] = SpriteManager_New(system->context->spriteSystem);
    GF_ASSERT(system->spriteManagers[id] != NULL);

    SpriteSystem_InitSprites(system->context->spriteSystem, system->spriteManagers[id], maxSprites);
    SetSubScreenViewRect(SpriteSystem_GetRenderer(system->context->spriteSystem), 0, (192 + 80) << FX32_SHIFT);

    SpriteResourceCapacities caps;

    for (int i = 0; i < SPRITE_RESOURCE_MAX; i++) {
        caps.asArray[i] = BattleAnimScript_ReadWord(system->scriptPtr);
        BattleAnimScript_Next(system);
    }

    SpriteSystem_InitManagerWithCapacities(system->context->spriteSystem, system->spriteManagers[id], &caps);
}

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
