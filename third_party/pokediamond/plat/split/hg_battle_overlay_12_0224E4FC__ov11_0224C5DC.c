#include "battle/overlay_12_0224E4FC.h"

#include "global.h"

#include "constants/abilities.h"
#include "constants/battle.h"
#include "constants/battle_menu.h"
#include "constants/battle_subscript.h"
#include "constants/game_stats.h"
#include "constants/items.h"
#include "constants/message_tags.h"
#include "constants/move_effects.h"
#include "constants/moves.h"
#include "constants/species.h"
#include "constants/trainers.h"

#include "battle/battle.h"
#include "battle/battle_controller.h"
#include "battle/battle_controller_opponent.h"
#include "battle/battle_system.h"
#include "msgdata/msg/msg_0197.h"

#include "dex_mon_measures.h"
#include "filesystem.h"
#include "item.h"
#include "party.h"
#include "pokemon.h"
#include "unk_02037C94.h"
#include "unk_0208805C.h"

#if defined(SDK_PORT) || defined(NONMATCHING)
extern const u8 sStatChangeTable[][2] __asm__("dp_hg_battle_overlay_12_0224E4FC_sStatChangeTable");
#else
extern const u8 sStatChangeTable[][2];
#endif

static BOOL CheckFlyingImmunity(BattleContext *ctx, int item, int index);
static void ApplyEffectivenessFlags(int effectiveness, u32 *moveStatusFlag);
int GetMoveStatusChangeScript(BattleContext *ctx, int statChangeType, u32 flag);
static int ov12_022583B4(BattleContext *ctx, int battlerId, int typeEffectiveness, int damage, int moveDamage, u32 *flag);
static int ov12_02258440(BattleContext *ctx, int moveNo);
static u8 Battler_GetType(BattleContext *ctx, int battlerId, int var);
static void ov12_02258584(BattleContext *ctx, u8 battlerId);
static void ov12_0225859C(BattleContext *ctx, u8 battlerId);
static void ov12_022585A8(BattleContext *ctx, u8 battlerId);
static int ov12_022585B8(BattleSystem *battleSystem, BattleContext *ctx, int battlerIdTarget1, int battlerIdTarget2);
static BOOL ov12_0225865C(BattleContext *ctx, int moveNo);
static int GetDynamicMoveType(BattleSystem *battleSystem, BattleContext *ctx, int battlerId, int moveNo);

void BattleSystem_GetBattleMon(BattleSystem *battleSystem, BattleContext *ctx, int battlerId, u8 selectedMon);

void BattleSystem_ReloadMonData(BattleSystem *battleSystem, BattleContext *ctx, int battlerId, int monIndex);

void ReadBattleScriptFromNarc(BattleContext *ctx, NarcId narcId, int fileId);

// PushBattleScriptFromNarc..?
void ov12_0224EBDC(BattleContext *ctx, NarcId narcId, int fileId);

// BattleScript_Pop..?
BOOL ov12_0224EC74(BattleContext *ctx);

// Link_QueueAdd..?
void ov12_0224ECC4(BattleContext *ctx, int id, int battlerId, int index);

// Link_QueueReset..?
void ov12_0224ED00(BattleContext *ctx, int id, int battlerId, int index);

BOOL Link_QueueNotEmpty(BattleContext *ctx);

void Link_CheckTimeout(BattleContext *ctx);

void BattleBuffer_Clear(BattleContext *ctx, int battlerId);

int BattleMon_Get(BattleContext *ctx, int battlerId, u32 id, void *data);

void SetBattlerVar(BattleContext *ctx, int battlerId, u32 id, void *data);

void AddBattlerVar(BattleContext *ctx, int battlerId, u32 varId, int data);

void BattleMon_AddVar(BattleMon *mon, u32 varId, int data);

extern const u8 sSpeedHalvingItemEffects[8];

u8 CheckSortSpeed(BattleSystem *battleSystem, BattleContext *ctx, int battlerId1, int battlerId2, int flag);

// Function may be mislabeled
void BattleSystem_ClearExperienceEarnFlags(BattleContext *ctx, int battlerId);

void BattleSystem_SetExperienceEarnFlags(BattleSystem *battleSystem, BattleContext *ctx, int battlerId);

BOOL ov12_022503EC(BattleSystem *battleSystem, BattleContext *ctx, int *out);

BOOL ov12_02250490(BattleSystem *battleSystem, BattleContext *ctx, int *out);

int ov12_022506D4(BattleSystem *battleSystem, BattleContext *ctx, int battlerIdAttacker, u16 moveNo, int a4, int range);

void ov12_02250A18(BattleSystem *battleSystem, BattleContext *ctx, int battlerIdAttacker, u16 moveNo);

BOOL ov12_02250BBC(BattleSystem *battleSystem, BattleContext *ctx);

void CopyBattleMonToPartyMon(BattleSystem *battleSystem, BattleContext *ctx, int battlerId);

void LockBattlerIntoCurrentMove(BattleSystem *battleSystem, BattleContext *ctx, int battlerId);

void UnlockBattlerOutOfCurrentMove(BattleSystem *battleSystem, BattleContext *ctx, int battlerId);

int Battler_GetStatusCondition(BattleContext *ctx, int battlerId);

BOOL CheckTrainerMessage(BattleSystem *battleSystem, BattleContext *ctx);

// This is technically a correct function name but it doesn't account for the other battle context initilzation functions
// which init different parts of the struct, so this can be more descriptive once the variables are ID'd
void BattleContext_Init(BattleContext *ctx);

void ov12_02251038(BattleSystem *battleSystem, BattleContext *ctx);

void InitSwitchWork(BattleSystem *battleSystem, BattleContext *ctx, int battlerId);

void InitFaintedWork(BattleSystem *battleSystem, BattleContext *ctx, int battlerId);

// BattleContext_InitTurnData..? BattleContext_InitStartTurn..?
void ov12_02251710(BattleSystem *battleSystem, BattleContext *ctx);

u32 StruggleCheck(BattleSystem *battleSystem, BattleContext *ctx, int battlerId, u32 nonSelectableMoves, u32 struggleCheckFlags);

// Buffer messages related to being unable to select moves?
BOOL ov12_02251A28(BattleSystem *battleSystem, BattleContext *ctx, int battlerId, int movePos, BattleMessage *msg);

int BattleMon_GetMoveIndex(BattleMon *mon, u16 moveNo);

enum {
    TYPETABLE_ATTACKER,
    TYPETABLE_DEFENDER,
    TYPETABLE_EFFECT,
};

extern const u8 sTypeEffectiveness[112][3];

// static
BOOL ov12_02251C74(BattleContext *ctx, int battlerIdAttacker, int battlerIdTarget, int index);

int ov12_02251D28(BattleSystem *battleSystem, BattleContext *ctx, int moveNo, int moveTypeDefault, int battlerIdAttacker, int battlerIdTarget, int damage, u32 *moveStatusFlag);

void ov12_02252054(BattleContext *ctx, int moveNo, int moveTypeDefault, int abilityAttacker, int abilityTarget, int item, int type1, int type2, u32 *moveStatusFlag);

BOOL CheckFlyingImmunity(BattleContext *ctx, int item, int index);

void ApplyEffectivenessFlags(int effectiveness, u32 *moveStatusFlag);

BOOL ov12_02252218(BattleContext *ctx, int battlerId);

u8 GetMonsHitCount(BattleSystem *battleSystem, BattleContext *ctx, u32 flag, int battlerId);

int CreateNicknameTag(BattleContext *ctx, int battlerId);

u16 GetBattlerSelectedMove(BattleContext *ctx, int battlerId);

int CheckAbilityActive(BattleSystem *battleSystem, BattleContext *ctx, int flag, int battlerId, int ability);

// FIXME: Function name is wrong
BOOL BattleCtx_IsIdenticalToCurrentMove(BattleContext *ctx, int moveNo);

BOOL GetTypeEffectivnessData(BattleSystem *battleSystem, int index, u8 *typeMove, u8 *typeMon, u8 *eff);

int CalculateTypeEffectiveness(u8 typeMove, u8 typeMon1, u8 typeMon2);

BOOL CheckMoveCallsOtherMove(u16 moveNo);

BOOL CurseUserIsGhost(BattleContext *ctx, u16 moveNo, int battlerId);

BOOL CanStealHeldItem(BattleSystem *battleSystem, BattleContext *ctx, int battlerId);

BOOL CanTrickHeldItem(BattleContext *ctx, int battlerId);

BOOL WhirlwindCheck(BattleSystem *battleSystem, BattleContext *ctx);

u8 GetBattlerAbility(BattleContext *ctx, int battlerId);

BOOL CheckBattlerAbilityIfNotIgnored(BattleContext *ctx, int battlerIdAttacker, int battlerIdTarget, int ability);

BOOL CanSwitchMon(BattleSystem *battleSystem, BattleContext *ctx, int battlerId);

BOOL CantEscape(BattleSystem *battleSystem, BattleContext *ctx, int battlerId, BattleMessage *msg);

BOOL BattleTryRun(BattleSystem *battleSystem, BattleContext *ctx, int battlerId);

BOOL CheckTruant(BattleContext *ctx, int battlerId);

BOOL BattleContext_CheckMoveImprisoned(BattleSystem *battleSystem, BattleContext *ctx, int battlerId, int moveNo);

BOOL CheckMoveEffectOnField(BattleSystem *battleSystem, BattleContext *ctx, int moveEffect);

void ov12_02252D14(BattleSystem *battleSystem, BattleContext *ctx);

void SortMonsBySpeed(BattleSystem *battleSystem, BattleContext *ctx);

extern const u16 sGravityUnusableMoves[6];

BOOL BattleContext_CheckMoveUnuseableInGravity(BattleSystem *battleSystem, BattleContext *ctx, int battlerId, int moveNo);

extern const u16 sHealBlockUnusableMoves[14];

BOOL BattleContext_CheckMoveHealBlocked(BattleSystem *battleSystem, BattleContext *ctx, int battlerId, int moveNo);

void ov12_02252E30(BattleSystem *battleSystem, BattleContext *ctx);

int GetBattlerLearnedMoveCount(BattleSystem *battleSystem, BattleContext *ctx, int battlerId);

// BUG: There isn't a reason why this shouldn't be const, but it's located in .data and not .rodata
extern u16 sSoundMoves[12];

int BattleContext_CheckMoveImmunityFromAbility(BattleContext *ctx, int battlerIdAttacker, int battlerIdTarget);

BOOL ov12_02253068(BattleSystem *battleSystem, BattleContext *ctx, int battlerId);

int DamageDivide(int num, int denom);

int TryAbilityOnEntry(BattleSystem *battleSystem, BattleContext *ctx);

int Battler_GetRandomOpposingBattlerId(BattleSystem *battleSystem, BattleContext *ctx, int battlerId);

BOOL CheckAbilityEffectOnHit(BattleSystem *battleSystem, BattleContext *ctx, int *script);

BOOL CheckStatusHealAbility(BattleSystem *battleSystem, BattleContext *ctx, int battlerId, int flag);

BOOL CheckStatusHealSwitch(BattleContext *ctx, int ability, int status);

BOOL TrySyncronizeStatus(BattleSystem *battleSystem, BattleContext *ctx, ControllerCommand command);

BOOL TryUseHeldItem(BattleSystem *battleSystem, BattleContext *ctx, int battlerId);

BOOL CheckItemGradualHPRestore(BattleSystem *battleSystem, BattleContext *ctx, int battlerId);

BOOL CheckUseHeldItem(BattleSystem *battleSystem, BattleContext *ctx, int battlerId, u32 *script);

BOOL TryHeldItemNegativeEffect(BattleSystem *battleSystem, BattleContext *ctx, int battlerId);

u16 GetBattlerHeldItem(BattleContext *ctx, int battlerId);

BOOL ov12_0225561C(BattleContext *ctx, int battlerId);

BOOL CheckItemEffectOnHit(BattleSystem *battleSystem, BattleContext *ctx, int *script);

int GetBattlerHeldItemEffect(BattleContext *ctx, int battlerId);

int GetHeldItemModifier(BattleContext *ctx, int battlerId, int flag);

int GetNaturalGiftPower(BattleContext *ctx, int battlerId);

int GetNaturalGiftType(BattleContext *ctx, int battlerId);

int GetHeldItemStealBerryEffect(BattleContext *ctx, int battlerId);

int GetHeldItemFlingEffect(BattleContext *ctx, int battlerId);

int GetHeldItemFlingPower(BattleContext *ctx, int battlerId);

BOOL BattlerCanSwitch(BattleSystem *battleSystem, BattleContext *ctx, int battlerId);

BOOL TryEatOpponentBerry(BattleSystem *battleSystem, BattleContext *ctx, int battlerId);

BOOL TryFling(BattleSystem *battleSystem, BattleContext *ctx, int battlerId);

void ov12_022565E0(BattleSystem *battleSystem, BattleContext *ctx);

void ov12_02256694(BattleSystem *battleSystem, BattleContext *ctx);

// Related to send out Pokemon crys..?
int ov12_02256748(BattleContext *ctx, int battlerId, int battlerType, BOOL encounter);

BOOL Battler_CanSelectAction(BattleContext *ctx, int battlerId);

void ov12_022567D4(BattleSystem *battleSystem, BattleContext *ctx, Pokemon *mon);

u8 BattleBuffer_GetNext(BattleContext *ctx, int battlerId);

BOOL BattlerCheckSubstitute(BattleContext *ctx, int battlerId);

BOOL ov12_02256854(BattleSystem *battleSystem, BattleContext *ctx);

BOOL ov12_022568B0(BattleSystem *battleSystem, Pokemon *mon);

BOOL Battler_CheckWeatherFormChange(BattleSystem *battleSystem, BattleContext *ctx, int *script);

void ov12_02256F28(BattleSystem *battleSystem, BattleContext *ctx);

void ov12_02256F78(BattleSystem *battleSystem, BattleContext *ctx, int battlerId, u8 selectedMonIndex);

typedef struct MoveDamageCalc {
    u16 species;
    s16 hp;
    u16 maxHp;
    u16 unused;
    int item;
    int mod;
    u32 status;
    u8 ability;
    u8 gender;
    u8 type1;
    u8 type2;
} MoveDamageCalc;

extern const u8 sTypeEnhancingItems[33][2];

extern const u8 sStatChangeTable[13][2];

extern const u16 sPunchingMoves[15];

int CalcMoveDamage(BattleSystem *battleSystem, BattleContext *ctx, u32 moveNo, u32 sideCondition, u32 fieldCondition, u16 power, u8 type, u8 battlerIdAttacker, u8 battlerIdTarget, u8 crit);

int ApplyDamageRange(BattleSystem *battleSystem, BattleContext *ctx, int damage);

extern const u8 sCritChance[5];

u32 TryCriticalHit(BattleSystem *battleSystem, BattleContext *ctx, int battlerIdAttacker, int battlerIdTarget, int critCnt, u32 sideCondition);

extern const u16 sMetronomeUnuseableMoves[27];

BOOL CheckLegalMimicMove(u16 moveNo);

BOOL CheckLegalMetronomeMove(BattleSystem *battleSystem, BattleContext *ctx, int battlerId, u16 moveNo);

extern const u16 sEncoreFailMoves[6];

BOOL IsMoveEncored(BattleContext *ctx, u16 moveNo);

extern const u16 sMeFirstUnuseableMoves[6];

BOOL CheckLegalMeFirstMove(BattleContext *ctx, u16 moveNo);

s32 GetItemVar(BattleContext *ctx, u16 itemNo, u16 var);

int ov12_02257E98(BattleSystem *battleSystem, BattleContext *ctx, int side);

void SortExecutionOrderBySpeed(BattleSystem *battleSystem, BattleContext *ctx);

extern const int ov12_0226CBDC[10];

BOOL CheckStatusEffectsSubstitute(BattleContext *ctx, int battlerId, int status);

BOOL CheckItemEffectOnUTurn(BattleSystem *battleSystem, BattleContext *ctx, int *script);

void CheckIgnorePressure(BattleContext *ctx, int battlerIdAttacker, int battlerIdTarget);

BOOL BattleController_TryEmitExitRecording(BattleSystem *battleSystem, BattleContext *ctx);

int ov12_022581D4(BattleSystem *battleSystem, BattleContext *ctx, int var, int battlerId);

void ov12_022582B8(BattleSystem *battleSystem, BattleContext *ctx, int var, int battlerId, int data);

extern const int sMoveStatusChangeScripts[145];

int GetMoveStatusChangeScript(BattleContext *ctx, int statChangeType, u32 flag) {
    ctx->statChangeType = statChangeType;
    ctx->statChangeParam = flag & (0x7FFFFF);
    ctx->statChangeFlag = flag & (0xFF800000);

    if (flag & (1 << 30)) {
        ctx->battlerIdStatChange = ctx->battlerIdAttacker;
    } else if (flag & (1 << 31)) {
        ctx->battlerIdStatChange = ctx->battlerIdTarget;
    } else if ((flag & (1 << 29)) || (flag & (1 << 28))) {
        ctx->battlerIdStatChange = BATTLER_PLAYER;
    }

    GF_ASSERT(NELEMS(sMoveStatusChangeScripts) > (flag & (0x7FFFFF)));

    return sMoveStatusChangeScripts[flag & (0x7FFFFF)];
}

int ov12_022583B4(BattleContext *ctx, int battlerId, int typeEffectiveness, int damage, int moveDamage, u32 *flag);

int ov12_02258440(BattleContext *ctx, int moveNo);

u8 Battler_GetType(BattleContext *ctx, int battlerId, int var);

void ov12_02258584(BattleContext *ctx, u8 battlerId);

void ov12_0225859C(BattleContext *ctx, u8 battlerId);

void ov12_022585A8(BattleContext *ctx, u8 battlerId);

int ov12_022585B8(BattleSystem *battleSystem, BattleContext *ctx, int battlerIdTarget1, int battlerIdTarget2);

extern const u16 ov12_0226CB64[6];

BOOL ov12_0225865C(BattleContext *ctx, int moveNo);

int GetDynamicMoveType(BattleSystem *battleSystem, BattleContext *ctx, int battlerId, int moveNo);
