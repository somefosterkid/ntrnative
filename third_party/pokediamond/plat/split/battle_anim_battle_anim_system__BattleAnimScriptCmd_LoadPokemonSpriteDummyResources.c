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
void sub_02069FB0(ChatotCry *chatotCry, enum PokemonCryMod modulation, u16 species, int pan, int volume, BOOL isTransformed, enum HeapID heapID); // D/P PlayCryWithParams (no form) // D/P: species-only symmetry check (Plat IsFormSymmetrical)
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

#define BATTLE_ANIM_SCRIPT_CMD_COUNT 85

extern const BattleAnimScriptCmd sBattleAnimScriptCmdTable[BATTLE_ANIM_SCRIPT_CMD_COUNT];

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

void BattleAnimScriptCmd_LoadPokemonSpriteDummyResources(BattleAnimSystem *system)
{
    BattleAnimScript_Next(system);
    int resID = BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    int resourceIDs[SPRITE_RESOURCE_MAX];
    resourceIDs[SPRITE_RESOURCE_CHAR] = 20001 + resID + (system->context->attacker * 5000);
    resourceIDs[SPRITE_RESOURCE_PLTT] = 20001 + resID + (system->context->attacker * 5000);
    resourceIDs[SPRITE_RESOURCE_CELL] = 20001 + resID + (system->context->attacker * 5000);
    resourceIDs[SPRITE_RESOURCE_ANIM] = 20001 + resID + (system->context->attacker * 5000);
    resourceIDs[SPRITE_RESOURCE_MULTI_CELL] = 0;
    resourceIDs[SPRITE_RESOURCE_MULTI_ANIM] = 0;

    SpriteSystem_LoadCharResObj(
        system->context->spriteSystem,
        system->pokemonSpriteManager,
        NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ,
        40,
        FALSE,
        NNS_G2D_VRAM_TYPE_2DMAIN,
        resourceIDs[SPRITE_RESOURCE_PLTT]);

    SpriteSystem_LoadPaletteBuffer(
        system->paletteData,
        PLTTBUF_MAIN_OBJ,
        system->context->spriteSystem,
        system->pokemonSpriteManager,
        NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ,
        39,
        FALSE,
        1,
        NNS_G2D_VRAM_TYPE_2DMAIN,
        resourceIDs[SPRITE_RESOURCE_PLTT]);

    SpriteSystem_LoadCellResObj(
        system->context->spriteSystem,
        system->pokemonSpriteManager,
        NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ,
        41,
        FALSE,
        resourceIDs[SPRITE_RESOURCE_CELL]);

    SpriteSystem_LoadAnimResObj(
        system->context->spriteSystem,
        system->pokemonSpriteManager,
        NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ,
        42,
        FALSE,
        resourceIDs[SPRITE_RESOURCE_ANIM]);
}

void BattleAnimScriptCmd_AddPokemonSprite(BattleAnimSystem *system)
{
    u8 *charData = NULL;
    ManagedSprite *sprite = NULL;

    BattleAnimScript_Next(system);

    int battlerRole = BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    int trackBattler = BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    int spriteID = BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    int resID = BattleAnimScript_ReadWord(system->scriptPtr);
    BattleAnimScript_Next(system);

    int resourceIDs[SPRITE_RESOURCE_MAX];
    resourceIDs[SPRITE_RESOURCE_CHAR] = 20001 + resID + (system->context->attacker * 5000);
    resourceIDs[SPRITE_RESOURCE_PLTT] = 20001 + resID + (system->context->attacker * 5000);
    resourceIDs[SPRITE_RESOURCE_CELL] = 20001 + resID + (system->context->attacker * 5000);
    resourceIDs[SPRITE_RESOURCE_ANIM] = 20001 + resID + (system->context->attacker * 5000);
    resourceIDs[SPRITE_RESOURCE_MULTI_CELL] = 0;
    resourceIDs[SPRITE_RESOURCE_MULTI_ANIM] = 0;

    int battler = BattleAnimSystem_GetBattlerWithRole(system, battlerRole);
    enum NarcID narcID = system->context->pokemonSpriteData[battler]->narcID;
    int paletteIndex = system->context->pokemonSpriteData[battler]->palette;
    charData = system->context->pokemonSpriteData[battler]->tiles;

    PokemonSprite *battlerSprite = BattleAnimSystem_GetBattlerSprite(system, battler);
    s16 battlerX;
    s16 battlerY;

    if (battlerSprite != NULL) {
        battlerX = PokemonSprite_GetAttribute(battlerSprite, MON_SPRITE_X_CENTER);
        battlerY = PokemonSprite_GetAttribute(battlerSprite, MON_SPRITE_Y_CENTER);
        battlerY -= PokemonSprite_GetAttribute(battlerSprite, MON_SPRITE_SHADOW_HEIGHT);
    }

    SpriteTemplate template;
    template.x = battlerX;
    template.y = battlerY;
    template.z = 0;
    template.animIdx = 0;
    template.priority = 100;
    template.plttIdx = 0;
    template.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    template.bgPriority = 1;
    template.vramTransfer = FALSE;

    for (int i = 0; i < SPRITE_RESOURCE_MAX; i++) {
        template.resources[i] = resourceIDs[i];
    }

    sprite = SpriteSystem_NewSprite(system->context->spriteSystem, system->pokemonSpriteManager, &template);

    if (battlerSprite == NULL) {
        ManagedSprite_SetDrawFlag(sprite, FALSE);
    } else {
        int hidden = PokemonSprite_GetAttribute(battlerSprite, MON_SPRITE_HIDE);
        if (hidden == TRUE) {
            ManagedSprite_SetDrawFlag(sprite, FALSE);
        }
    }

    if (BattleAnimSystem_IsContest(system) == TRUE && IsFormSymmetrical(BattleAnimSystem_GetBattlerSpecies(system, battler)) == TRUE) {
        ManagedSprite_SetFlipMode(sprite, TRUE);
    }

    if (BattleAnimSystem_GetBattlerSprite(system, battler) != NULL) {
        NNSG2dImageProxy *proxy = Sprite_GetImageProxy(sprite->sprite);
        VramTransfer_Request(
            NNS_GFD_DST_2D_OBJ_CHAR_MAIN,
            proxy->vramLocation.baseAddrOfVram[NNS_G2D_VRAM_TYPE_2DMAIN],
            charData,
            10 * 10 * ((8 / 2) * 8));
    }

    if (BattleAnimSystem_GetBattlerSprite(system, battler) != NULL) {
        NNSG2dImagePaletteProxy *proxy = Sprite_GetPaletteProxy(sprite->sprite);
        int offset = PlttTransfer_GetPlttOffset(proxy, NNS_G2D_VRAM_TYPE_2DMAIN);

        PaletteData_LoadBufferFromFileStart(
            system->paletteData,
            narcID,
            paletteIndex,
            system->heapID,
            PLTTBUF_MAIN_OBJ,
            PALETTE_SIZE_BYTES,
            PLTT_DEST(offset));
    }

    GF_ASSERT(system->pokemonSprites[spriteID] == NULL);

    system->pokemonSprites[spriteID] = sprite;
    system->usedPokemonSprites[spriteID] = TRUE;

    if (trackBattler == TRUE) {
        if (BattleAnimSystem_GetBattlerSprite(system, battler) == NULL) {
            return;
        }

        system->spriteTrackingTasks[spriteID] = Heap_Alloc(system->heapID, sizeof(SpriteTrackingTask));
        system->spriteTrackingTasks[spriteID]->sprite = sprite;
        system->spriteTrackingTasks[spriteID]->data.sprite = BattleAnimSystem_GetBattlerSprite(system, battler);
        system->spriteTrackingTasks[spriteID]->data.frameCount = 0;
        system->spriteTrackingTasks[spriteID]->data.interval = 0;
        system->spriteTrackingTasks[spriteID]->task = SysTask_Start(BattleAnimSystem_SpriteTrackingTaskFunc, system->spriteTrackingTasks[spriteID], 0x1001);
    }
}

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
