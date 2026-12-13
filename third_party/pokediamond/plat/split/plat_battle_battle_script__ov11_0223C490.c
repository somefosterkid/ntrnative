#include "constants/battle/battle_script.h"

#include <nitro.h>
#include <string.h>

#include "constants/battle.h"
#include "constants/battle/battle_anim.h"
#include "constants/heap.h"
#include "constants/items.h"
#include "constants/narc.h"
#include "constants/pokemon.h"
#include "constants/rtc.h"
#include "constants/species.h"
#include "constants/string.h"
#include "generated/abilities.h"
#include "generated/game_records.h"
#include "generated/genders.h"

#include "struct_decls/battle_system.h"
#include "struct_defs/battle_system.h"
#include "struct_defs/battler_data.h"
#include "struct_defs/fraction.h"
#include "struct_defs/struct_020127E8.h"
#include "struct_defs/trainer.h"

#include "applications/naming_screen.h"
#include "applications/pokedex/ov21_021E8D48.h"
#include "applications/pokedex/struct_ov21_021E8E0C.h"
#include "battle/battle_context.h"
#include "battle/battle_controller.h"
#include "battle/battle_controller_player.h"
#include "battle/battle_display.h"
#include "battle/battle_lib.h"
#include "battle/battle_main.h"
#include "battle/battle_mon.h"
#include "battle/battle_system.h"
#include "battle/btlcmd.h"
#include "battle/common.h"
#include "battle/terrain.h"
#include "battle_anim/ov12_02235E94.h"
#include "battle_anim/struct_ov12_02237728.h"

#include "bg_window.h"
#include "char_transfer.h"
#include "dexmode_checker.h"
#include "flags.h"
#include "heap.h"
#include "item.h"
#include "message.h"
#include "move_table.h"
#include "overlay_manager.h"
#include "palette.h"
#include "party.h"
#include "pc_boxes.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "pokemon_sprite.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound_chatot.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "system.h"
#include "text.h"
#include "touch_screen.h"
#include "trainer_data.h"
#include "trainer_info.h"
#include "unk_02012744.h"
#include "unk_0201567C.h"
#include "unk_0208C098.h"

#include "res/battle/scripts/sub_seq.naix"
#include "res/text/bank/battle_strings.h"

typedef BOOL (*BtlCmd)(BattleSystem *, BattleContext *);

typedef struct BattleMessageParams {
    int id; //< ID of the message in the battle text bank
    int tags; //< Tags defining what each parameter should be interpreted as
    int params[6]; //< Params for the rendered message
} BattleMessageParams;

BOOL BtlCmd_PlayEncounterAnimation(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_SetPokemonEncounter(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_PokemonSlideIn(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_PokemonSendOut(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_RecallPokemon(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_DeletePokemon(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_SetTrainerEncounter(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_ThrowPokeball(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TrainerSlideOut(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TrainerSlideIn(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_BackgroundSlideIn(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_HealthBoxSlideIn(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_HealthBoxSlideInDelay(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_HealthBoxSlideOut(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_Wait(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CalcDamage(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CalcMaxDamage(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_PrintAttackMessage(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_PrintMessage(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_PrintGlobalMessage(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_PrintBufferedMessage(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_BufferMessage(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_BufferLocalMessage(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_PlayMoveAnimation(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_PlayMoveAnimationOnMons(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_FlickerMon(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_UpdateHealthBarValue(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_UpdateHealthBar(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryFaintMon(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_PlayFaintAnimation(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_WaitButtonABTime(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_PlaySound(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CompareVarToValue(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CompareMonDataToValue(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_FadeOutBattle(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_GoToSubscript(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_GoToEffectScript(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_GoToMoveScript(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CalcCrit(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CalcExpGain(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_StartGetExpTask(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_WaitGetExpTask(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_Dummy2A(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_ShowParty(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_WaitMonSelection(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_SwitchAndUpdateMon(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_GoToIfAnySwitches(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_StartCatchMonTask(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_WaitCatchMonTask(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_SetMultiHit(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_UpdateVar(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_ChangeStatStage(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_UpdateMonData(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_ClearVolatileStatus(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_ToggleVanish(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CheckAbility(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_Random(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_UpdateVarFromVar(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_UpdateMonDataFromVar(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_GoTo(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_Call(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CallFromVar(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_SetMirrorMove(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_ResetAllStatChanges(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_LockMoveChoice(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_UnlockMoveChoice(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_SetHealthBoxStatusIcon(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_PrintTrainerMessage(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_PayPrizeMoney(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_PlayBattleAnimation(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_PlayBattleAnimationOnMons(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_PlayBattleAnimationFromVar(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_PrintRecallMessage(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_PrintSendOutMessage(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_PrintEncounterMessage(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_PrintFirstSendOutMessage(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_PrintBufferedTrainerMessage(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryConversion(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CompareVarToVar(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CompareMonDataToVar(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_AddPayDayMoney(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryLightScreen(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryReflect(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryMist(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryOHKOMove(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_DivideVarByValue(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_DivideVarByVar(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryMimic(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_Metronome(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryDisable(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_Counter(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_MirrorCoat(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryEncore(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryConversion2(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TrySketch(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TrySleepTalk(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CalcFlailPower(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TrySpite(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryPartyStatusRefresh(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryStealItem(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryProtection(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TrySubstitute(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryWhirlwind(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_Transform(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TrySpikes(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CheckSpikes(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryPerishSong(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_GetMonBySpeedOrder(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_GoToIfValidMon(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_EndOfTurnWeatherEffect(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CalcRolloutPower(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CalcFuryCutterPower(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryAttract(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TrySafeguard(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_Present(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CalcMagnitudePower(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryReplaceFaintedMon(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_RapidSpin(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_WeatherHPRecovery(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CalcHiddenPowerParams(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CopyStatStages(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryFutureSight(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CheckMoveHit(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryTeleport(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_BeatUp(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_FollowMe(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryHelpingHand(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TrySwapItems(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryWish(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryAssist(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TrySetMagicCoat(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_MagicCoat(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CalcRevengePowerMul(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryBreakScreens(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryYawn(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryKnockOff(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CalcHPFalloffPower(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryImprison(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryGrudge(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TrySnatch(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CalcWeightBasedPower(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CalcWeatherBallParams(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryPursuit(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_ApplyTypeEffectiveness(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_IfTurnFlag(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_SetTurnFlag(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CalcGyroBallPower(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryMetalBurst(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CalcPaybackPower(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CalcTrumpCardPower(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CalcWringOutPower(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryMeFirst(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryCopycat(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CalcPunishmentPower(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TrySuckerPunch(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CheckSideCondition(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryFeint(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CheckCanShareStatus(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryLastResort(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryToxicSpikes(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CheckToxicSpikes(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CheckIgnorableAbility(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_IfSameSide(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_GenerateEndOfBattleItem(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TrickRoom(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_IfMovedThisTurn(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CheckItemHoldEffect(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_GetItemHoldEffect(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_GetItemEffectParam(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryCamouflage(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_GetTerrainMove(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_GetTerrainSecondaryEffect(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CalcNaturalGiftParams(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryPluck(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryFling(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_YesNoMenu(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_WaitYesNoResult(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_ChoosePokemonMenu(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_WaitPokemonMenuResult(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_SetLinkBattleResult(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CheckStealthRock(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CheckEffectActivation(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CheckChatterActivation(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_GetCurrentMoveData(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_SetMosaic(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_ChangeForm(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_SetBattleBackground(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_UseBagItem(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryEscape(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_ShowBattleStartPartyGauge(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_HideBattleStartPartyGauge(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_ShowPartyGauge(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_HidePartyGauge(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_LoadPartyGaugeGraphics(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_FreePartyGaugeGraphics(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_IncrementGameRecord(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_RestoreSprite(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TriggerAbilityOnHit(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_SpriteToOAM(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_OAMToSprite(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CheckBlackOut(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_BoostRandomStatBy2(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_RemoveItem(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryRecycle(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TriggerHeldItemOnHit(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_PrintBattleResultMessage(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_PrintEscapeMessage(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_PrintForfeitMessage(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CheckHoldOnWith1HP(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TryRestoreStatusOnSwitch(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CheckSubstitute(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CheckIgnoreWeather(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_SetRandomTarget(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_TriggerHeldItemOnPivotMove(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_RefreshSprite(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_PlayMoveHitSound(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_PlayBGM(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BtlCmd_CheckSafariGameDone(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_WaitTime(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CheckCurMoveIsType(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_LoadArchivedMonData(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_RefreshMonData(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_End(BattleSystem *battleSys, BattleContext *battleCtx);

int BattleScript_Read(BattleContext *battleCtx);
void BattleScript_Iter(BattleContext *battleCtx, int i);
void BattleScript_Jump(BattleContext *battleCtx, enum NarcID narcID, int file);
void BattleScript_Call(BattleContext *battleCtx, enum NarcID narcID, int file);
void *BattleScript_VarAddress(BattleSystem *battleSys, BattleContext *battleCtx, int var);
int BattleScript_Battler(BattleSystem *battleSys, BattleContext *battleCtx, int battlerIn);
void BattleScript_CalcMoveDamage(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleMessageParams_Make(BattleContext *battleCtx, BattleMessageParams *msgParams);
void BattleMessage_Make(BattleSystem *battleSys, BattleContext *battleCtx, BattleMessageParams *msgParams, BattleMessage *msg);
int BattleMessage_NameTag(BattleSystem *battleSys, BattleContext *battleCtx, int battlerIn);
int BattleMessage_MoveTag(BattleContext *battleCtx, int battlerIn);
int BattleMessage_ItemTag(BattleContext *battleCtx, int battlerIn);
int BattleMessage_NumTag(BattleContext *battleCtx, int battlerIn);
int BattleMessage_TypeTag(BattleContext *battleCtx, int battlerIn);
int BattleMessage_AbilityTag(BattleSystem *battleSys, BattleContext *battleCtx, int battlerIn);
int BattleMessage_StatTag(BattleContext *battleCtx, int battlerIn);
int BattleMessage_StatusTag(BattleContext *battleCtx, int battlerIn);
int BattleMessage_PokeTag(BattleSystem *battleSys, BattleContext *battleCtx, int battlerIn);
int BattleMessage_PoffinTag(BattleContext *battleCtx, int battlerIn);
int BattleMessage_FlavorTag(BattleContext *battleCtx, int battlerIn);
int BattleMessage_TrainerClassTag(BattleSystem *battleSys, BattleContext *battleCtx, int battlerIn);
int BattleMessage_TrainerNameTag(BattleSystem *battleSys, BattleContext *battleCtx, int battlerIn);

u32 BattleScript_CalcPrizeMoney(BattleSystem *battleSys, BattleContext *battleCtx, int battler);
void BattleScript_CalcEffortValues(Party *party, int slot, int species, int form);
int BattleScript_CalcCatchShakes(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleScript_LoadPartyLevelUpIcon(BattleSystem *battleSys, BattleScriptTaskData *data, Pokemon *mon);
void BattleScript_FreePartyLevelUpIcon(BattleSystem *battleSys, BattleScriptTaskData *data);
void BattleScript_UpdateFriendship(BattleSystem *battleSys, BattleContext *battleCtx, int faintingBattler);
void BattleAI_SetAbility(BattleContext *battleCtx, u8 battler, u8 ability);
void BattleAI_SetHeldItem(BattleContext *battleCtx, u8 battler, u16 item);
void BattleScript_GetExpTask(SysTask *task, void *inData);
void BattleScript_CatchMonTask(SysTask *task, void *inData);

extern const BtlCmd sBattleCommands[1];

BOOL BattleScript_Exec(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Setup the battle UI from our POV.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_PlayEncounterAnimation(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Set a wild Pokemon as the battle encounter.
 *
 * This also flags the encounter as seen in the Pokedex.
 *
 * Inputs:
 * 1. the battler for whom the wild Pokemon will be set as the encounter
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_SetPokemonEncounter(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Show a wild encounter.
 *
 * This also marks eligible battlers for experience gain.
 *
 * Inputs:
 * 1. the battler who will be shown
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_PokemonSlideIn(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Show a Pokemon.
 *
 * This also marks eligible battlers for experience gain.
 *
 * Inputs:
 * 1. the battler who will be shown
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_PokemonSendOut(BattleSystem *battleSys, BattleContext *battleCtx);

/**

 *
 * Inputs:
 * 1. the battler who will be returned to its Poke Ball
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_RecallPokemon(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Delete a Pokemon's sprite.
 *
 * Inputs:
 * 1. the battler whose sprite will be deleted
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_DeletePokemon(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Set a trainer as the battle encounter.
 *
 * Inputs:
 * 1. the battler for whom the trainer will be set as the encounter
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_SetTrainerEncounter(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Play the ball-throw animation for a battler.
 *
 * Inputs:
 * 1. the battler whose ball is to be thrown
 * 2. the type of ball that the battler will throw
 *
 * Side effects:
 * - battleCtx->battleProgressFlag will be set to TRUE.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_ThrowPokeball(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Slide a trainer's sprite out of view.
 *
 * Inputs:
 * 1. the battler whose sprite is to be moved
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TrainerSlideOut(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Slide a trainer's sprite into view.
 *
 * Inputs:
 * 1. the battler whose sprite is to be moved
 * 2. the position that the trainer should be moved into (i.e. the trainer's slot
 * on their side of the field)
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TrainerSlideIn(BattleSystem *battleSys, BattleContext *battleCtx);

BOOL BtlCmd_BackgroundSlideIn(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Slide the HP gauge in for a battler.
 *
 * Inputs:
 * 1. the battler whose HP gauge should be moved
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_HealthBoxSlideIn(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Slide the HP gauge in for all battlers on a given side,
 * delaying between them.
 *
 * Inputs:
 * 1. the side whose battlers' HP gauge should be moved
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_HealthBoxSlideInDelay(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Slide the HP gauge out for a battler.
 *
 * Inputs:
 * 1. the battler whose HP gauge should be moved
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_HealthBoxSlideOut(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Wait until the battle IO queue is empty.
 *
 * This command ensures that all linked battlers are in sync with the present
 * state of the battle after a given action. CompareVarToValue any linked battler hangs in
 * this state for 1800 frames (~30 seconds), then the link status will be set
 * to an error state, forcing the battle to end.
 *
 * Side effects:
 * - battleCtx->battleProgressFlag will be set to TRUE.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_Wait(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Calculate the damage for the current move and store the result in
 * the BattleContext struct.
 *
 * Aside from the standard damage calc, this is where the following effects
 * have their damage amplification properties applied:
 * - Life Orb
 * - Metronome
 * - Me First
 *
 * @param battleSys
 * @param battleCtx
 */
void BattleScript_CalcMoveDamage(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Calculate the damage for the current move, applying random variance
 * to the computed value.
 *
 * Side effects:
 * - battleCtx->damage will have its value set to the final damage value to be

 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CalcDamage(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Calculate the maximum damage for the current move.
 *
 * Side effects:
 * - battleCtx->damage will have its value set to the final damage value to be

 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CalcMaxDamage(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 *
 *
 * Side effects:
 * - System control will be flagged to skip all future attack messages
 * - System control will be flagged that the attack message has been shown
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_PrintAttackMessage(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Print a message.
 *
 * Inputs:
 * 1. The ID of the message to be shown in the battle text bank.
 * 2. A tag value specifying what varargs to expect and in what order.
 * .. varargs to the string formatter.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_PrintMessage(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Print a global message.
 *
 * This is for messages which do not pertain to any particular battler or side
 * of the battlefield, e.g., weather continuation messages ("Rain continues to
 * fall.", "The sandstorm rages.", etc.).
 *
 * Inputs:
 * 1. The ID of the message to be shown in the battle text bank.
 * 2. A tag value specifying what varargs to expect and in what order.
 * .. varargs to the string formatter.
 *
 * @param battleSys
 * @param battleCtx
 * @return BOOL
 */
BOOL BtlCmd_PrintGlobalMessage(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Print the prepared message.
 *
 * This, specifically, prints the contents of battleCtx->msgBuffer.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_PrintBufferedMessage(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Prepare a message for later printing.
 *
 * Inputs:
 * 1. The ID of the message to be shown in the battle text bank.
 * 2. A tag value specifying what varargs to expect and in what order.
 * .. varargs to the string formatter.
 *
 * Side effects:
 * - The contents of the prepared message are stored in battleCtx->msgBuffer.
 * This message can later be printed by invoking PrintBufferedMessage.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_BufferMessage(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Print a side-local message.
 *
 * Inputs:
 * 1. The battler on whom the message is centered.
 * 2. The ID of the message to be shown in the battle text bank.
 * 3. A tag value specifying what varargs to expect and in what order.
 * .. varargs to the string formatter.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_BufferLocalMessage(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Play a move animation, if move animations are enabled.
 *
 * Inputs:
 * 1. The location from which the animation is sourced. CompareVarToValue the input here is
 * BTLSCR_MSG_TEMP, then the move to load is picked from battleCtx->msgMoveTemp.
 * Otherwise, it is picked from battleCtx->moveCur.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_PlayMoveAnimation(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Play a move animation from the given attacker toward the given defender,
 * if move animations are enabled.
 *
 * Inputs:
 * 1. The location from which the animation is sourced. CompareVarToValue the input here is
 * BTLSCR_MSG_TEMP, then the move to load is picked from battleCtx->msgMoveTemp.
 * Otherwise, it is picked from battleCtx->moveCur.
 * 2. The attacker for the move animation.
 * 3. The defender for the move animation.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_PlayMoveAnimationOnMons(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Flicker a battler's sprite (e.g., when it is damaged).
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_FlickerMon(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Update the HP value for a battler according to damage stored in the
 * battle context.
 *
 * Damage to be deducted from the battler's current HP is pulled from
 * battleCtx->hpCalcTemp.
 *
 * Inputs:
 * 1. The battler whose HP value is to be updated.
 *
 * Side effects:
 * - battleCtx->hitDamage is updated to be the damage taken, capped to the
 * battler's current HP.
 * - battleCtx->totalDamage for the battler accumulates the damage taken
 * - the battler's current HP is adjusted to the new value after applying
 * the taken damage, capped to its maximum HP (in case the damage taken
 * results in healing, e.g. via Volt Absorb).
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_UpdateHealthBarValue(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Update the HP gauge for a battler with their new current HP.
 *
 * Inputs:
 * 1. The battler whose HP gauge is to be updated.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_UpdateHealthBar(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Flags the given battler as fainted.
 *
 * Inputs:
 * 1. The battler which is to be fainted.
 *
 * Side effects:
 * - battleCtx->faintedMon will be set to the input battler
 * - The system's flag for the fainted battler will be flipped on
 * - The total number of mons fainted for the battler's trainer will be
 * incremented
 * - The friendship of the Pokemon will be updated after fainting
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryFaintMon(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Play the fainting sequence for a fainted battler.
 *
 * Side effects:
 * - The system's flag for the fainted battler will be flipped off
 * - The system's flag for EXP payout on the fainted battler will be
 * flipped on
 * - The fainted battler will have their control state skipped to
 * MOVE_END
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_PlayFaintAnimation(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Wait a specified number of frames.
 *
 * Non-Link battles can skip the wait with a button press.
 *
 * Inputs:
 * 1. The number of frames to wait at this instruction
 *
 * Side effects:
 * - battleCtx->battleProgressFlag will be set to TRUE.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_WaitButtonABTime(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Play a sound originating from a particular battler.
 *
 * Inputs:
 * 1. The battler from which the sound originates. This is used for determining
 * from which of the DS's stereo speakers to pan the sound. Enemies will have
 * their sounds pan from the right, while allies will have their sounds pan from
 * the left.
 * 2. The SDAT ID to play.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_PlaySound(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Compare a given data-value from a variable to a target static value.
 *
 * Inputs:
 * 1. The operation mode. See `battle_script_opcodes` for possible values.
 * 2. The variable whose data should be retrieved for the comparison.
 * 3. The static value to compare against.
 * 4. The jump-ahead value if the comparison yields TRUE.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CompareVarToValue(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Compare a given data-value from a battler to a target static value.
 *
 * Inputs:
 * 1. The operation mode. See `battle_script_opcodes` for possible values.
 * 2. The battler whose data should be retrieved for the comparison.
 * 3. The parameter to retrieve for the comparison.
 * 4. The static value to compare against.
 * 5. The jump-ahead value if the comparison yields TRUE.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CompareMonDataToValue(BattleSystem *battleSys, BattleContext *battleCtx);

/**

 * the battle UI.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_FadeOutBattle(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief GoTo to a subroutine sequence, abandoning the current script.
 *
 * Inputs:
 * 1. The subroutine sequence to jump to.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_GoToSubscript(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief GoTo to the battle effect sequence for the current move.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_GoToEffectScript(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief GoTo to the move sequence for the chosen move.
 *
 * This is specifically for moves which call other moves (e.g., Assist, Me
 * First, Metronome, Sleep Talk) by setting battleCtx->msgMoveTemp.
 *
 * Inputs:
 * 1. A flag indicating if the target is set on input. In practice, this is
 * always FALSE in vanilla.
 *
 * Side effects:
 * - The system control flag to skip the attack message is turned off.
 * - The system control flag signalling that the move's animation has played
 * is turned off.
 * - battleCtx->moveCur is reassigned to battleCtx->msgMoveTemp.
 * - The defender is assigned for the move.
 * - The battler's chosen target is reassigned to the assigned defender.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_GoToMoveScript(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Check if a critical hit should occur.
 *
 * CompareVarToValue the battle is either the catching tutorial or the player's first battle,
 * then this will always flag no critical hits.
 *
 * Side effects:
 * - battleCtx->criticalMul is set to the multiplier to be applied to the total
 * move damage for a critical hit.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CalcCrit(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Calculate the amount of experience to be given to each participating
 * battler.
 *
 * Inputs:
 * 1. The jump distance if no experience is to be given. i.e., the defeated
 * battler is an ally, or the battle type explicitly forbids experience gain.
 *
 * Side effects:
 * - battleCtx->gainedExp will be updated with the amount of experience to be
 * given to each participating battler.
 * - battleCtx->sharedExp will be updated with the amount of experience to be
 * given to each participating battler which was holding an Exp Share.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CalcExpGain(BattleSystem *battleSys, BattleContext *battleCtx);

enum GetExpTaskState {
    SEQ_GET_EXP_START = 0,
    SEQ_GET_EXP_WAIT_MESSAGE_PRINT,
    SEQ_GET_EXP_WAIT_MESSAGE_DELAY,
    SEQ_GET_EXP_GAUGE,
    SEQ_GET_EXP_WAIT_GAUGE,

    SEQ_GET_EXP_CHECK_LEVEL_UP,
    SEQ_GET_EXP_WAIT_LEVEL_UP_EFFECT,
    SEQ_GET_EXP_WAIT_LEVEL_UP_MESSAGE_PRINT,

    SEQ_GET_EXP_LEVEL_UP_SUMMARY_LOAD_ICON,
    SEQ_GET_EXP_LEVEL_UP_SUMMARY_INIT,
    SEQ_GET_EXP_LEVEL_UP_SUMMARY_PRINT_DIFF,
    SEQ_GET_EXP_LEVEL_UP_SUMMARY_PRINT_DIFF_WAIT,
    SEQ_GET_EXP_LEVEL_UP_SUMMARY_PRINT_TRUE,
    SEQ_GET_EXP_LEVEL_UP_SUMMARY_PRINT_TRUE_WAIT,
    SEQ_GET_EXP_LEVEL_UP_CLEAR,

    SEQ_GET_EXP_CHECK_LEARN_MOVE,
    SEQ_GET_EXP_WANTS_TO_LEARN_MOVE_PRINT,
    SEQ_GET_EXP_WANTS_TO_LEARN_MOVE_PRINT_WAIT,
    SEQ_GET_EXP_CANT_LEARN_MORE_MOVES_PRINT,
    SEQ_GET_EXP_CANT_LEARN_MORE_MOVES_PRINT_WAIT,
    SEQ_GET_EXP_MAKE_IT_FORGET_PROMPT,
    SEQ_GET_EXP_MAKE_IT_FORGET_ANSWER,
    SEQ_GET_EXP_MAKE_IT_FORGET_WAIT,
    SEQ_GET_EXP_MAKE_IT_FORGET_INPUT_TAKEN,
    SEQ_GET_EXP_ONE_TWO_POOF,
    SEQ_GET_EXP_ONE_TWO_POOF_WAIT,
    SEQ_GET_EXP_FORGOT_HOW_TO_USE,
    SEQ_GET_EXP_FORGOT_HOW_TO_USE_WAIT,
    SEQ_GET_EXP_AND_DOTDOTDOT,
    SEQ_GET_EXP_AND_DOTDOTDOT_WAIT,
    SEQ_GET_EXP_LEARNED_MOVE,
    SEQ_GET_EXP_MAKE_IT_FORGET_CANCELLED,
    SEQ_GET_EXP_MAKE_IT_FORGET_CANCELLED_WAIT,
    SEQ_GET_EXP_GIVE_UP_LEARNING_PROMPT,
    SEQ_GET_EXP_GIVE_UP_LEARNING_ANSWER,
    SEQ_GET_EXP_GIVE_UP_LEARNING_WAIT,
    SEQ_GET_EXP_LEARNED_MOVE_WAIT,

    SEQ_GET_EXP_CHECK_DONE,
    SEQ_GET_EXP_DONE,
};

enum GetExpTaskDataIndex {
    GET_EXP_MSG_INDEX = 0,
    GET_EXP_MSG_DELAY,
    GET_EXP_LEARNSET_INDEX,
    GET_EXP_NEW_EXP,
    GET_EXP_MOVE,
    GET_EXP_MOVE_SLOT,
    GET_EXP_PARTY_SLOT
};

/**
 * @brief Start the experience point allocation state machine.
 *
 * The kicked-off state machine is responsible for controlling the flow of
 * events in the experience-gain UX. It will perform distribution, check for
 * level-up events, display new stats, and prompt the player if a new move is
 * to be learned.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_StartGetExpTask(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Waits until the experience-distribution task has completed.
 *
 * Side effects:
 * - battleCtx->battleProgressFlag will be set to TRUE.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_WaitGetExpTask(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Chomps an additional word out of the buffer.
 *
 * Does nothing else.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_Dummy2A(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Show the party list.
 *
 * This command explicitly does not allow the player to cancel switching;
 * it should be invoked only when a switch is _forced_ and cannot be undone.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_ShowParty(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Wait for all battlers in the midst of selecting replacement battlers
 * to finish selecting their replacements.
 *
 * Side effects:
 * - battleCtx->battleProgressFlag will be set to TRUE.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_WaitMonSelection(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief SwitchAndUpdateMon a battler for another.
 *
 * Inputs:
 * 1. The battler who is switching
 *
 * Side effects:
 * - Flips the switching flag off for the battler status flags
 * - Flips the battler-specific flag off for the switching mask
 * - Updates the selected and switched party slot values
 * - Caches the enemy's current HP value in battleCtx->hpTemp
 * - Invokes InitBattleMon, SwitchSlots, and UpdateAfterSwitch; refer to the
 * docs for those routines for more detailed information
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_SwitchAndUpdateMon(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief GoTo to the designated address if any battlers are switching.
 *
 * Inputs:
 * 1. The jump distance
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_GoToIfAnySwitches(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Start the Pokemon capture state machine.
 *
 * The kicked-off state machine is responsible for controlling the flow of
 * events in the capture UX. It will calculate the capture rate, show the
 * correct number of shakes, etc.
 *
 * Inputs:
 * 1. Whether or not the capture is in the Great Marsh.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_StartCatchMonTask(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Waits until the Pokemon capture task has completed.
 *
 * Side effects:
 * - battleCtx->battleProgressFlag will be set to TRUE.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_WaitCatchMonTask(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Setup the initial state for a multi-hit move (e.g., Spike Cannon,
 * Twineedle, Triple Kick).
 *
 * Inputs:
 * 1. The number of hits to apply to the move. CompareVarToValue this value is passed as 0,
 * then a number of hits will be generated from 2 through 5. CompareVarToValue the attacker
 * has Skill Link, then the generated number of hits will always be 5.
 * 2. The flags to set for the move, which control how to evaluate successive
 * hits. The relevant flags of note are:
 *   - SYSCTL_SKIP_OBEDIENCE_CHECK -> do not check for obedience after the first hit
 *   - SYSCTL_SKIP_STATUS_CHECK -> do not try to break the move after the first hit
 *   - SYSCTL_SKIP_PP_DECREMENT -> do not deduct additional PP after the first hit
 *   - SYSCTL_SKIP_IMMUNITY_TRIGGERS -> do not repeat the check for immunity abilities
 *   - SYSCTL_SKIP_ACCURACY_CHECK -> do not check accuracy after the first hit
 *   - SYSCTL_SKIP_ACCURACY_OVERRIDES -> same as SYSCTL_SKIP_ACCURACY_CHECK
 *   - SYSCTL_SKIP_STOLEN_CHECK -> do not check for the move to be stolen after the first hit
 *
 * In practice, there are two variants of flags submitted to this command call:
 * 1. Triple Kick, which omits the SYSCTL_SKIP_ACCURACY_CHECK flag
 * 2. All other multi-hit moves, which include the SYSCTL_SKIP_ACCURACY_CHECK flag
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_SetMultiHit(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Update the value of a variable using an operation applied to itself
 * and a static source value.
 *
 * Inputs:
 * 1. The operation to apply; see `battle_script_opcodes` for possible values.
 * 2. ID of the variable to target as a source operand and the destination.
 * 3. A static source value to use as the second operand.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_UpdateVar(BattleSystem *battleSys, BattleContext *battleCtx);

static inline BOOL AbilityBlocksSpecificStatReduction(BattleContext *battleCtx, int statOffset, int ability, int stat)
{
    return Battler_IgnorableAbility(battleCtx, battleCtx->attacker, battleCtx->sideEffectMon, ability) == TRUE
        && BATTLE_STAT_ATTACK + statOffset == stat;
}

static inline void SetupNicknameStatMsg(BattleContext *battleCtx, int msgID, int statOffset)
{
    battleCtx->msgBuffer.id = msgID;
    battleCtx->msgBuffer.tags = TAG_NICKNAME_STAT;
    battleCtx->msgBuffer.params[0] = BattleSystem_NicknameTag(battleCtx, battleCtx->sideEffectMon);
    battleCtx->msgBuffer.params[1] = BATTLE_STAT_ATTACK + statOffset;
}

static inline void SetupNicknameAbilityStatMsg(BattleContext *battleCtx, int msgID, int statOffset)
{
    battleCtx->msgBuffer.id = msgID;
    battleCtx->msgBuffer.tags = TAG_NICKNAME_ABILITY_STAT;
    battleCtx->msgBuffer.params[0] = BattleSystem_NicknameTag(battleCtx, battleCtx->sideEffectMon);
    battleCtx->msgBuffer.params[1] = battleCtx->battleMons[battleCtx->sideEffectMon].ability;
    battleCtx->msgBuffer.params[2] = BATTLE_STAT_ATTACK + statOffset;
}

static inline void SetupNicknameAbilityNicknameAbilityMsg(BattleContext *battleCtx, int msgID)
{
    battleCtx->msgBuffer.id = msgID;
    battleCtx->msgBuffer.tags = TAG_NICKNAME_ABILITY_NICKNAME_ABILITY;
    battleCtx->msgBuffer.params[0] = BattleSystem_NicknameTag(battleCtx, battleCtx->sideEffectMon);
    battleCtx->msgBuffer.params[1] = battleCtx->battleMons[battleCtx->sideEffectMon].ability;
    battleCtx->msgBuffer.params[2] = BattleSystem_NicknameTag(battleCtx, battleCtx->attacker);
    battleCtx->msgBuffer.params[3] = battleCtx->battleMons[battleCtx->attacker].ability;
}

/**
 * @brief Try to change the stat stage for a target battler.
 *
 * This handles all of the logic related to whether or not a stat stage change
 * can be applied given the target's ability, volatile condition (i.e., Mist or
 * Substitute), current stat stage, etc.
 *
 * Inputs:
 * 1. How far ahead to jump if there is no change to the stage.
 * 2. How far ahead to jump if the change is blocked.
 * 3. How far ahead to jump if the change is blocked by Substitute.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_ChangeStatStage(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Update the value of a battler's data field using an operation applied
 * to itself and a static source value.
 *
 * Inputs:
 * 1. The operation to apply; see `battle_script_opcodes` for possible values.
 * 2. ID of the battler to target as a source operand and the destination.
 * 3. ID of the battler's data field to target as a source operand and
 * the destination.
 * 4. A static source value to use as the second operand.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_UpdateMonData(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Clear a particular volatile status for a battler.
 *
 * Inputs:
 * 1. The battler whose volatile status should be cleared.
 * 2. Bitmask of the volatile status condition(s) to be cleared.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_ClearVolatileStatus(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Toggle the "vanished" flag for a battler.
 *
 * This flag controls whether or not the battler's sprite is visible, e.g.,
 * during a multi-turn move like Bounce or Dig.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_ToggleVanish(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Check the ability of a battler or set of battlers.
 *
 * Inputs:
 * 1. Op-code which controls the behavior. See `CHECK_HAVE`/`CHECK_NOT_HAVE`
 * 2. Input battler (or set of battlers) whose ability should be checked
 * 3. The ability to check for any battler to have (or not have)
 * 4. GoTo distance if a battler in the input set meets the criteria
 *
 * Side effects:
 * - CompareVarToValue any battler matches the criteria, battleCtx->abilityMon will be set
 * to their identifier.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CheckAbility(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Generate a random value in the specified range, inclusive on both
 * ends, and offseting the result by a static value.
 *
 * Inputs:
 * 1. The maximum value R of the range [0, R]
 * 2. The value by which to offset the generated random value
 *
 * Side effects:
 * - battleCtx->calcTemp will be set to the result value
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_Random(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Update the value of a variable using an operation applied to itself
 * and the value of another variable.
 *
 * Inputs:
 * 1. The operation to apply; see `battle_script_opcodes` for possible values.
 * 2. ID of the variable to target as a source operand and the destination.
 * 3. ID of the variable to use as the second operand.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_UpdateVarFromVar(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Update the value of a battler's data field using an operation applied
 * to itself and the value of a variable.
 *
 * Inputs:
 * 1. The operation to apply; see `battle_script_opcodes` for possible values.
 * 2. ID of the battler to target as a source operand and the destination.
 * 3. ID of the battler's data field to target as a source operand and
 * the destination.
 * 4. ID of the variable to use as the second operand.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_UpdateMonDataFromVar(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief GoTo ahead a certain distance.
 *
 * Inputs:
 * 1. The distance to jump forward in words.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_GoTo(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Call a given subroutine sequence, returning to the current routine
 * point finished.
 *
 * Inputs:
 * 1. ID of the subroutine sequence to call.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_Call(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Call a given subroutine sequence from the value of a variable,
 * returning to the current routine point finished.
 *
 * Inputs:
 * 1. Variable containing the ID of the subroutine sequence to call.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CallFromVar(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Set the move to be copied by Mirror Move.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_SetMirrorMove(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Reset all stat changes for all active battlers.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_ResetAllStatChanges(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Locks the given battler into their current move.
 *
 * This is used by moves such as Thrash and Outrage to force the user to keep
 * using them over multiple turns.
 *
 * Inputs:
 * 1. The battler whose move choice should be locked.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_LockMoveChoice(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Unlocks the given battler's move choices.
 *
 * This is invoked at the end of moves such as Thrash and Outrage to permit the
 * user to choose a different move after their effect ends.
 *
 * Inputs:
 * 1. The battler whose move choice should be unlocked.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_UnlockMoveChoice(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Set the status icon on a battler's healthbox.
 *
 * Inputs:
 * 1. The battler whose healthbox should be updated.
 * 2. The status icon to apply to the healthbox.
 *
 * @param battleSys
 * @param battleCtx
 * @return BOOL
 */
BOOL BtlCmd_SetHealthBoxStatusIcon(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Shows a trainer message of a particular type.
 *
 * Inputs:
 * 1. The battler whose trainer message should be shown.
 * 2. The type of trainer message to display.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_PrintTrainerMessage(BattleSystem *battleSys, BattleContext *battleCtx);

#include "generated/trainer_classes.h"

// clang-format off
extern u8 sTrainerClassPrizeMul[];
// clang-format on

u32 BattleScript_CalcPrizeMoney(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

/**
 * @brief Payout the prize money for the battle (or deduct a penalty for losing).
 *
 * Side effects:
 * - battleCtx->msgTemp will be updated with the amount of money paid out
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_PayPrizeMoney(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Play a status effect on the given battler.
 *
 * This is responsible for playing the basic animations for status effects
 * like end-of-turn Burn and Poison damage, full-Paralysis, Sleep, etc. It also
 * handles animations for generic battle state updates, such as Substitute,
 * weather, transformations, etc.
 *
 * Inputs:
 * 1. The battler on whom the animation should be centered.
 * 2. The effect to be played.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_PlayBattleAnimation(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Play a status effect on the given battler.
 *
 * This is responsible for animations that have an attacker and a defender.
 * In vanilla Gen4, this only applies to the Leech Seed damage+drain effect.
 *
 * Inputs:
 * 1. The attacker for the animation.
 * 2. The defender for the animation.
 * 3. The effect to be played.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_PlayBattleAnimationOnMons(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Play a status effect from the value stored in a variable.
 *
 * Inputs:
 * 1. The battler on whom the animation should be centered.
 * 2. The variable to consult for the effect to be played.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_PlayBattleAnimationFromVar(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Print the message for recalling a Pokemon back to its ball.
 *
 * Inputs:
 * 1. The battler to be recalled.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_PrintRecallMessage(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Print the message for sending a Pokemon out mid-battle.
 *
 * Inputs:
 * 1. The battler to be sent out.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_PrintSendOutMessage(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Print the message for starting an encounter (e.g., "A wild Rattata
 * appeared!" or "Youngster Joey wants to battle!")
 *
 * Inputs:
 * 1. The battler appearing on the opposite side of the field.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_PrintEncounterMessage(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Print the message for sending out a leading Pokemon.
 *
 * Inputs:
 * 1. The battler being sent out.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_PrintFirstSendOutMessage(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Print the prepared message as a trainer message for the given battler.
 *
 * Inputs:
 * 1. The battler for whom the message should be shown as a trainer message.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_PrintBufferedTrainerMessage(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to execute the Conversion effect.
 *
 * Inputs:
 * 1. The jump-distance if the process fails for whatever reason.
 *
 * @param battleSys
 * @param battleCtx
 * @return BOOL
 */
BOOL BtlCmd_TryConversion(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Compare a given data-value from a variable to a target variable's value.
 *
 * Inputs:
 * 1. The operation mode. See `battle_script_opcodes` for possible values.
 * 3. The variable whose data will be used on the left-hand side of the comparison.
 * 3. The variable whose data will be used on the right-hand side of the comparison.
 * 4. The jump-ahead value if the comparison yields TRUE.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CompareVarToVar(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Compare a given data-value from a battler to a target variable's value.
 *
 * Inputs:
 * 1. The operation mode. See `battle_script_opcodes` for possible values.
 * 2. The battler whose data should be retrieved for the left-hand side of the comparison.
 * 3. The parameter to use for the left-hand side of the comparison.
 * 4. The variable whose data will be used on the right-hand side of the comparison.
 * 5. The jump-ahead value if the comparison yields TRUE.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CompareMonDataToVar(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Gives the money accrued from Pay Day to the player.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_AddPayDayMoney(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to set Light Screen for the user's side.
 *
 * Inputs:
 * 1. The jump-distance if Light Screen is already set for the user's side.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryLightScreen(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to set Reflect for the user's side.
 *
 * Inputs:
 * 1. The jump-distance if Reflect is already set for the user's side.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryReflect(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to set Mist for the user's side.
 *
 * Inputs:
 * 1. The jump-distance if Mist is already set for the user's side.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryMist(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to execute a one-hit KO move (e.g., Guillotine, Sheer Cold).
 *
 * These moves do not follow the standard accuracy formula. CompareVarToValue the defender is
 * a higher level than the attacker, then the move will always fail to hit, even
 * if the attacker is under the effect of No Guard or Lock On. Accuracy for
 * these moves scales linearly from their base accuracy according to the
 * difference of the attacker and defender's levels. That is:
 *
 *     accuracy = baseAccuracy + (attackerLevel - defenderLevel)
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryOHKOMove(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief DivideVarByValue the value of a variable by another static value, storing the
 * result back into the source variable.
 *
 * This operation will not permit quotients of 0. CompareVarToValue the variable's value is
 * positive, then the minimum permissible quotient will be 1. Likewise, a
 * negative value will permit a maximum quotient of -1.
 *
 * Inputs:
 * 1. ID of the source variable for the dividend and where to store the result.
 * 2. Static value for the divisor.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_DivideVarByValue(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief DivideVarByValue the value of a variable by the value of another variable,
 * storing the result back into the former.
 *
 * This operation will not permit quotients of 0. CompareVarToValue the variable's value is
 * positive, then the minimum permissible quotient will be 1. Likewise, a
 * negative value will permit a maximum quotient of -1.
 *
 * Inputs:
 * 1. ID of the variable for the dividend and where to store the result.
 * 2. ID of the variable for the divisor.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_DivideVarByVar(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to execute the Mimic effect.
 *
 * This command will fail if any of the following are true:
 * - The move attempting to be Mimicked is not permitted (see Move_CanBeMimicked)
 * - The attacker has Transformed
 * - The defender is behind a Substitute
 * - The defender has yet to use a move
 * - The attacker knows the move that the defender last used
 *
 * Inputs:
 * 1. Distance to jump ahead if the effect fails
 *
 * @param battleSys
 * @param battleCtx
 * @return BOOL
 */
BOOL BtlCmd_TryMimic(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Pick a random move permitted by Metronome.
 *
 * This command will skip over any moves already known by the attacker.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_Metronome(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to disable the defender's most recently used move.
 *
 * This command will fail if any of the following are true:
 * - The defender already has another move disabled.
 * - The defender does not know the move attempting to be disabled.
 * - The defender does not have PP remaining for the move to be disabled.
 * - The defender has yet to use a move.
 *
 * Inputs:
 * 1. Distance to jump ahead if the effect fails
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryDisable(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Execute the Counter effect.
 *
 * This command will fail if any of the following are true:
 * - The attacker did not receive physical damage this turn
 * - The last battler to attack this one is their teammate
 * - The last battler to attack this one is no longer active
 * - Both opponents have fainted by other means
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_Counter(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Execute the Mirror Coat effect.
 *
 * This command will fail if any of the following are true:
 * - The attacker did not receive special damage this turn
 * - The last battler to attack this one is their teammate
 * - The last battler to attack this one is no longer active
 * - Both opponents have fainted by other means
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_MirrorCoat(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to execute Encore on the defender's most recently used move.
 *
 * This command will fail if any of the following are true:
 * - The defender already has another move encored.
 * - The defender does not know the move attempting to be encored.
 * - The move last used is one which cannot be encored. (see: Move_CanBeEncored)
 * - The defender does not have PP remaining for the move to be disabled.
 * - The defender has yet to use a move.
 *
 * Inputs:
 * 1. Distance to jump ahead if the effect fails
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryEncore(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Tries to execute the Conversion 2 effect.
 *
 * Conversion 2 considers the type of the move that the user was last hit by,
 * then picks a random type which would resist that move and assigns the user
 * to be that type.
 *
 * Inputs:
 * 1. The distance to jump if the effect fails to execute.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryConversion2(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to execute the Sketch effect.
 *
 * Sketch will attempt to teach the attacking battler the move which was most-
 * recently used by its target, overwriting Sketch's current move slot. The
 * following moves may not be Sketched:
 * - Struggle
 * - Sketch
 * - Chatter
 *
 * Inputs:
 * 1. The distance to jump if the effect fails to execute.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TrySketch(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to execute the Sleep Talk effect.
 *
 * Sleep Talk will try to invoke another move that the attacker knows, barring:
 * - other invoker-class moves (see Move_IsInvoker)
 * - Focus Punch
 * - Uproar
 * - Chatter
 * - Multi-turn moves
 *
 * It will permit invocation of any other move, including those which have had
 * their PP wholly depleted.
 *
 * Inputs:
 * 1. The distance to jump if the effect fails to execute.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TrySleepTalk(BattleSystem *battleSys, BattleContext *battleCtx);

extern const u8 sHPPixelsToFlailPower[6][2];

/**
 * @brief Calculate the power for Flail-type moves according to the attacker's
 * current HP.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CalcFlailPower(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to execute the Spite effect.
 *
 * Spite deducts up to 4 PP from the move that its target last used. This
 * command can fail if any of the following are true:
 * - The target does not actually know the move that it last used
 * - The target has no remaining PP for the move that it last used
 * - The target has yet to use a move
 *
 * Inputs:
 * 1. The distance to jump if the effect fails to execute.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TrySpite(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to clear the status of each party Pokemon.
 *
 * This command does not fail in the traditional sense; failure always occurs
 * silently, and will only occur for individual party Pokemon. CompareVarToValue the move using
 * this effect is Heal Bell, then it will fail for any party Pokemon with the
 * ability Soundproof.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryPartyStatusRefresh(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Check if the target's held item can be stolen.
 *
 * Inputs:
 * 1. The distance to jump if the effect fails to execute.
 * 2. The distance to jump if the effect fails to execute specifically due to
 * the ability Sticky Hold.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryStealItem(BattleSystem *battleSys, BattleContext *battleCtx);

extern const u16 sProtectSuccessRate[4];

/**
 * @brief Try to execute the Protect or Endure effects.
 *
 * Inputs:
 * 1. The distance to jump if the effect fails to execute.
 *
 * Side effects:
 * - The prepared message buffer is updated with data necessary to print the
 * message appropriate for the used move.
 *
 * @param battleSys
 * @param battleCtx
 * @return BOOL
 */
BOOL BtlCmd_TryProtection(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to execute the Substitute effect, failing if the battler using
 * Substitute has insufficient HP.
 *
 * Inputs:
 * 1. The distance to jump if the effect fails to execute.
 *
 * Side effects:
 * - battleCtx->hpCalcTemp will be updated to the amount of HP to deduct from
 * the battler using Substitute.
 * - The attacker will have its effects data updated with the calculated
 * Substitute HP.
 * - The attacker will be freed from all binding effects.
 *
 * @param battleSys
 * @param battleCtx
 * @return BOOL
 */
BOOL BtlCmd_TrySubstitute(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to execute the Whirlwind effect.
 *
 * This command does NOT check for any other effects which would prevent this
 * effect's execution, e.g. Suction Cups or Ingrain.
 *
 * Inputs:
 * 1. The distance to jump if the effect fails to execute.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryWhirlwind(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Transform the attacker into its target.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_Transform(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to execute the Spikes effect.
 *
 * CompareVarToValue the defending side already has 3 layers of Spikes, then this command
 * will fail.
 *
 * Inputs:
 * 1. The distance to jump if the effect fails to execute.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TrySpikes(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Check for the Spikes effect on the given battler.
 *
 * Battlers suffering from the Spikes effect will take damage equal to a
 * percentage of their maximum HP, determined by the number of layers of Spikes
 * active on their side of the battlefield:
 * - 1 layer  -> 1/8 max HP
 * - 2 layers -> 1/6 max HP
 * - 3 layers -> 1/4 max HP
 *
 * This command will NOT check for an immunity to Spikes damage.
 *
 * Inputs:
 * 1. The battler who should take Spikes damage.
 * 2. The distance to jump if there is no Spikes damage to take.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CheckSpikes(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to execute the Perish Song effect.
 *
 * This command will loop over all active battlers and attempt to apply Perish
 * Song to each of them, setting their "perish count" to 3 turns. It will not
 * reset the perish count for any of these active battlers, nor will it affect
 * any battler with Soundproof.
 *
 * CompareVarToValue there are no active battlers which could be affected and do not have an
 * active perish count, then this command will fail.
 *
 * Inputs:
 * 1. The distance to jump if the effect fails to execute.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryPerishSong(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Gets the next battler according to speed order and stores the result
 * into the specified variable.
 *
 * The "next battler" is defined by battleCtx->battlerSpeedTemp, which stores
 * an index into the battleCtx->monSpeedOrder array.
 *
 * Inputs:
 * 1. The destination variable.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_GetMonBySpeedOrder(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Checks if the value in a given variable is a valid battler ID and, if
 * so, jumps the specified distance.
 *
 * Inputs:
 * 1. The source variable whose value should be checked.
 * 2. The distance to jump if the variable's value is a valid battler ID.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_GoToIfValidMon(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Determines the appropriate end-of-turn weather effect to apply and
 * sets up state variables with the relevant data for that effect.
 *
 * Inputs:
 * 1. The battler for whom to apply any end-of-turn weather effects.
 *
 * Side effects:
 * - battleCtx->hpCalcTemp will be updated with the (signed) amount of HP to
 * add to an affected battler's current HP.
 * - CompareVarToValue the effect to apply is due to Solar Power or Hydration, then
 * battleCtx->scriptTemp will be updated with an appropriate identifier.
 * - CompareVarToValue the effect to apply is due to Hydration, then battleCtx->msgTemp will
 * be updated with the condition to be restored.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_EndOfTurnWeatherEffect(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Calculate the base power for Rollout.
 *
 * Compute the following: rolloutBasePower * 2^(pastRolloutTurns)
 *
 * This command will also handle locking and unlocking the attacker's move
 * choice, as needed.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CalcRolloutPower(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Calculate the base power for Fury Cutter.
 *
 * Compute the following: furyCutterBasePower * 2^(min(pastFuryCutterTurns, 5))
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CalcFuryCutterPower(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to inflict infatuation on the target.
 *
 * Inputs:
 * 1. The distance to jump if infatuation cannot be inflicted.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryAttract(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to apply Safeguard to the user's side of the field.
 *
 * Inputs:
 * 1. The distance to jump if Safeguard is already active for the user's side.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TrySafeguard(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to execute Present.
 *
 * This command will roll for the function of Present (either a damaging move
 * or one that heals its target) and also for the base power, if it is determined
 * to be a damaging move.
 *
 * Inputs:
 * 1. The distance to jump if Present is rolled to be a healing move.
 *
 * @param battleSys
 * @param battleCtx
 * @return BOOL
 */
BOOL BtlCmd_Present(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Calculate the base power for Magnitude.
 *
 * Side effects:
 * - battleCtx->magnitude will be updated to be the level of Magnitude, falling
 * within the range [4, 10].
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CalcMagnitudePower(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to issue a battler replacement.
 *
 * Inputs:
 * 1. The battler to be replaced.
 * 2. A flag requesting for the party list to be opened, if TRUE.
 * 3. The distance to jump if there are no possible replacement party members.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryReplaceFaintedMon(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Frees the user from trapping effects and Leech Seed and removes the
 * effects of entry-hazards from the user's side of the field.
 *
 * This command will not iterate the sequence pointer until all such effects
 * have been removed. Effects will always be removed in the following order:
 * 1. Trapping effects (Bind, Clamp, etc.)
 * 2. Leech Seed
 * 3. Spikes
 * 4. Toxic Spikes
 * 5. Stealth Rock
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_RapidSpin(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Recover HP using a weather-based move.
 *
 * - CompareVarToValue no weather is active, recovery is equal to 1/2 of the user's maximum HP.
 * - CompareVarToValue the weather is sun, recovery is equal to 2/3 of the user's maximum HP.
 * - CompareVarToValue any other weather is active, recovery is equal to 1/4 of the user's maximum HP.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_WeatherHPRecovery(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Calculate the base power and type of Hidden Power.
 *
 * The base power of Hidden Power is calculated by the following formula:
 *
 *     (u + 2v + 4w + 8x + 16y + 32z) * 40
 *     ----------------------------------- + 30
 *                     63
 *
 * Where u, v, w, x, y, and z are the second-least-significant bits of the HP,
 * Attack, Defense, Speed, Special Attack, and Special Defense IVs, respectively.
 *
 * The type of Hidden Power is calculated by the following formula:
 *
 *     (a + 2b + 4c + 8d + 16e + 32f) * 15
 *     -----------------------------------
 *                     63
 *
 * Where a, b, c, d, e, and f are the least-significant bits of the HP, Attack,
 * Defense, Speed, Special Attack, and Special Defense IVs, respectively. The
 * result is then mapped to a type using the standard definitions.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CalcHiddenPowerParams(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Copies the target's stat stages and any Focus Energy state.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CopyStatStages(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to set up Future Sight.
 *
 * Inputs:
 * 1. The distance to jump if there is already a Future Sight effect in-wait.
 *
 * @param battleSys
 * @param battleCtx
 * @return BOOL
 */
BOOL BtlCmd_TryFutureSight(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Check if a move hits its target.
 *
 * Inputs:
 * 1. The attacking battler
 * 2. The defending battler

 * 4. The distance to jump if the move did not connect
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CheckMoveHit(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Check if the user can Teleport away.
 *
 * Inputs:
 * 1. The distance to jump if the user is trapped for whatever reason.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryTeleport(BattleSystem *battleSys, BattleContext *battleCtx);

static inline BOOL BeatUpEligibleMon(BattleContext *battleCtx, Pokemon *mon)
{
    return battleCtx->beatUpCounter == battleCtx->selectedPartySlot[battleCtx->attacker]
        || (Pokemon_GetValue(mon, MON_DATA_HP, NULL) != 0
            && Pokemon_GetValue(mon, MON_DATA_SPECIES_OR_EGG, NULL) != SPECIES_NONE
            && Pokemon_GetValue(mon, MON_DATA_SPECIES_OR_EGG, NULL) != SPECIES_EGG
            && Pokemon_GetValue(mon, MON_DATA_STATUS, NULL) == MON_CONDITION_NONE);
}

/**
 * @brief Calculate the damage for a single hit of Beat Up.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_BeatUp(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Set up Follow Me for the attacking side.
 *
 * Side effects:
 * 1. The followMe flag for the user's side will be set to TRUE.
 * 2. The followMeUser value for the user's side will be set to the user's ID.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_FollowMe(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to set up Helping Hand on the user's side.
 *
 * This command will fail if any of the following are true:
 * - The battle is not a double-battle
 * - The user's partner already moved this turn (including switching)
 * - The user's partner has fainted
 * - The user is already under the effect of Helping Hand from their partner
 *
 * Inputs:
 * 1. The distance to jump if the effect fails to execute
 *
 * Side effects:
 * - The Helping Hand flag for the user's partner will be flipped to TRUE
 *
 * @param battleSys
 * @param battleCtx
 * @return BOOL
 */
BOOL BtlCmd_TryHelpingHand(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Check if the attacker and defender can swap their items.
 *
 * This command will fail if any of the following are true:
 * - The attacker is an AI trainer outside of the Battle Frontier
 * - Either the attacker or defender have had their held items disabled by
 *
 * - Neither the attacker nor defender are holding an item
 * - Either the attacker or defender are holding Mail
 * - The defender has Sticky Hold, and the attacker does not have Mold
 * Breaker
 *
 * Inputs:
 * 1. The distance to jump if the effect fails to execute
 * 2. The distance to jump if the defender has Sticky Hold
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TrySwapItems(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to setup Wish on the user's side of the field.
 *
 * Inputs:
 * 1. The distance to jump if Wish is already active on the user's side of
 * the field.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryWish(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to execute Assist.
 *
 * Assist will pick a random move from among those known by the attacking mon's
 * party members, only considering moves which are not of the invoker-class
 * and could be invoked by a Metronome effect.
 *
 * Inputs:
 * 1. The distance to jump if there are no eligible moves
 *
 * Side effects:
 * - battleCtx->msgMoveTemp will be set to the chosen move to invoke
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryAssist(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to set the Magic Coat flag for the user.
 *
 * The flag will not be set if the user is the last to move this turn.
 *
 * Inputs:
 * 1. The distance to jump if there are no battlers moving after this one.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TrySetMagicCoat(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Reflect the current move using Magic Coat.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_MagicCoat(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Calculate the power multiplier to apply for Revenge.
 *
 * The multiplier will be set to 2x if the attacker took damage from its target
 * this turn; otherwise, it will be set to 1x.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CalcRevengePowerMul(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to break Reflect and Light Screen on the defending side.
 *
 * Inputs:
 * 1. The distance to jump if neither Reflect nor Light Screen are active on
 * the defending side.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryBreakScreens(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to apply Yawn to the target.
 *
 * Inputs:
 * 1. The distance to jump if the target is already under the effect of Yawn.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryYawn(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to knock off the target's held item.
 *
 * Inputs:
 * 1. The distance to jump if the defender does not have a held item.
 *
 * Side effects:
 * - CompareVarToValue the target has a held item and does not have Sticky Hold, the mask
 * of knocked off items for the defending side will be updated to toggle the
 * flag for the target.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryKnockOff(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Calculate the power of a move whose power scales with HP fall-off.
 *
 * This includes moves like Water Spout and Eruption.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CalcHPFalloffPower(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to apply the Imprison effect.
 *
 * This command will fail if the battler using Imprison does not know at least
 * one move that is also known by either of the defending battlers.
 *
 * Inputs:
 * 1. The distance to jump if Imprison is already set or the Imprisoning battler
 * does not know a move that the defenders know.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryImprison(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to execute the Grudge effect on fainting.
 *
 * Inputs:
 * 1. The distance to jump if the fainted mon did not use Grudge, if the
 * attacking mon is a teammate, if the attacking mon has also fainted, or if
 * the killing move was Struggle.
 *
 * @param battleSys
 * @param battleCtx
 * @return BOOL
 */
BOOL BtlCmd_TryGrudge(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to set the Snatch flag for the user.
 *
 * The flag will not be set if the user is the last to move this turn.
 *
 * Inputs:
 * 1. The distance to jump if there are no battlers moving after this one.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TrySnatch(BattleSystem *battleSys, BattleContext *battleCtx);

extern const u16 sWeightToPower[6][2];

/**
 * @brief Calculate the base power of a move which scales with the defender's
 * weight.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CalcWeightBasedPower(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Calculate the base power of Weather Ball.
 *
 * This also sets the type of Weather Ball according to any active weather:
 * - Water-type in Rain
 * - Rock-type in Sand
 * - Fire-type in Sun
 * - Ice-type in Hail
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CalcWeatherBallParams(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to execute Pursuit against a battler switching out via U-turn.
 *
 * Inputs:
 * 1. The distance to jump if there is no Pursuit trigger.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryPursuit(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Check the type chart and apply any damage multipliers.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_ApplyTypeEffectiveness(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Checks if the value in a given turn flag matches a static input value.
 *
 * Inputs:
 * 1. The battler whose turn flags should be checked.
 * 2. The turn flag to check.
 * 3. The static value to compare against.
 * 4. The distance to jump if the turn flag value matches.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_IfTurnFlag(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Set a battler's turn flag to a given static value.
 *
 * Inputs:
 * 1. The battler whose turn flags should be modified.
 * 2. The turn flag to be set.
 * 3. The static value to set.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_SetTurnFlag(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Calculates the base power of Gyro Ball.
 *
 * Gyro Ball has greater power if the attacker has lower speed than its target.
 * Specifically, it computes the following formula:
 *
 *        (      25 * defenderSpeed     )
 *     min( 150, ------------------ + 1 )
 *        (         attackerSpeed       )
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CalcGyroBallPower(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to execute Metal Burst.
 *
 * Inputs:
 * 1. The distance to jump if the attacker has not yet taken damage this turn,
 * or the last damage source is an ally.
 *
 * Side effects:
 * - battleCtx->damage will be set to 1.5x the attacker's last damage taken.
 * - battleCtx->defender will be set to the last battler to deal damage to the
 * attacker, or to the defending side's Follow Me user (if one exists), or to
 * either's partner (if the former has fainted).
 * - CompareVarToValue there is no valid target, the "no target" subsequence will be executed.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryMetalBurst(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Calculates the power for Payback.
 *

 * switches out, or if the opponent uses an item.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CalcPaybackPower(BattleSystem *battleSys, BattleContext *battleCtx);

extern const u8 sCurrentPPScaledPower[5];

/**
 * @brief Calculates the base power of Trump Card.
 *
 * Trump Card's base power scales according to its remaining PP.
 * - 0:  200
 * - 1:   80
 * - 2:   60
 * - 3:   50
 * - 4+:  40
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CalcTrumpCardPower(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Calculates the base power of Wring Out.
 *
 * Wring Out's base power scales according to the defender's remaining HP.
 * Specifically, it computes the following formula:
 *
 *         120 * currentHP
 *     1 + ---------------
 *              maxHP
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CalcWringOutPower(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to execute Me First.
 *
 * Inputs:
 * 1. The distance to jump if the defender has already taken their turn, if the
 * defender is struggling, if the move to be stolen cannot be copied by Me First,
 * or if the move to be stolen has no base power.
 *
 * Side effects:
 * - The Me First flag will be set on the attacker's move effects.
 * - battleCtx->msgMoveTemp will be set to the stolen move.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryMeFirst(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to execute Copycat.
 *
 * Inputs:
 * 1. The distace to jump if the move to be copied is invoker-class, if a move
 * has yet to be used this turn, or if the move to be copied cannot be invoked
 * by Metronome.
 *
 * Side effects:
 * - battleCtx->msgMoveTemp will be set to the most-recently used move.
 *
 * @param battleSys
 * @param battleCtx
 * @return BOOL
 */
BOOL BtlCmd_TryCopycat(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Calculate the base power for Punishment.
 *
 * Punishment's base power scales according to the sum of stat boosts that the
 * target has accrued. Stat reductions are not considered.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CalcPunishmentPower(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to execute Sucker Punch.
 *
 * Inputs:

 * the target's chosen move has no power.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TrySuckerPunch(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Check the side conditions for a particular side of the battle, or
 * clear them.
 *
 * Inputs:
 * 1. The battler for whom the side conditions should be checked/cleared.
 * 2. The op code for this command (see: `battle_script_check_side_condition_ops`).
 * 3. The specific side condition to check/modify (see: `battle_script_side_conditions`).
 * 4. The distance to jump if a check operation is not fulfilled.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CheckSideCondition(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Check if the current move's target is Protecting itself.
 *
 * Inputs:
 * 1. The distance to jump if the target is not Protecting itself.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryFeint(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Check if the defending battler can be given a non-volatile status
 * condition from the attacker.
 *
 * Inputs:
 * 1. The distance to jump if the defender is already statused, if the defender
 * is behind a Substitute, or if the attacker does not have a status condition.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CheckCanShareStatus(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to execute Last Resort.
 *
 * Inputs:
 * 1. The distance to jump if the battler has yet to use all of its other
 * known moves, or if it ONLY knows Last Resort.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryLastResort(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to execute the Toxic Spikes effect.
 *
 * Inputs:
 * 1. The distance to jump if there are already 2 layers of Toxic Spikes on
 * the targeted side of the field.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryToxicSpikes(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Check for the Toxic Spikes entry effect.
 *
 * Inputs:
 * 1. The battler who is switching in and should be subject to Toxic Spikes.
 * 2. The distance to jump if there are no layers of Toxic Spikes.
 *
 * Side effects:
 * - battleCtx->calcTemp will be set to the number of layers of Toxic Spikes on
 * the switched-in battler's side of the field. CompareVarToValue the switched-in battler has
 * the Poison type, then this will instead be set to 0.
 * - battleCtx->sideEffectType will be set to SIDE_EFFECT_TYPE_TOXIC_SPIKES.
 * - battleCtx->sideEffectMon will be set to the switched-in battler.
 * - CompareVarToValue the switched-in battler has the Poison type, then Toxic Spikes will be
 * cleared from its side of the field.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CheckToxicSpikes(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Check the ability of a battler or set of battlers, accounting for
 * effects which ignore that ability.
 *
 * Inputs:
 * 1. Op-code which controls the behavior. See `CHECK_HAVE`/`CHECK_NOT_HAVE`
 * 2. Input battler (or set of battlers) whose ability should be checked
 * 3. The ability to check for any battler to have (or not have)
 * 4. GoTo distance if a battler in the input set meets the criteria
 *
 * Side effects:
 * - CompareVarToValue any battler matches the criteria, battleCtx->abilityMon will be set
 * to their identifier.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CheckIgnorableAbility(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief GoTo forward a certain distance if two battlers are on the same
 * side of the field.
 *
 * Inputs:
 * 1. The first battler.
 * 2. The second battler.
 * 3. The distance to jump if the two battlers are teammates.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_IfSameSide(BattleSystem *battleSys, BattleContext *battleCtx);

#include "constants/items.h"

#define COMMON_PICKUP_ENTRIES 9

extern const u16 sCommonPickupItems[18];

extern const u16 sRarePickupItems[11];

extern const u8 sCommonPickupRate[9];

extern const u8 sHoneyGatherRate[10];

/**
 * @brief Generates an end-of-battle item, if applicable.
 *
 * This command encompasses two abilities: Pickup and Honey Gather.
 *
 * Pickup has a 10% chance to generate a semi-random item pulled from a table
 * of eligible values. The generated item has a 98% chance to be a "common"
 * item, and a 2% chance to be a "rare" item. The exact items which can be
 * generated vary using a sliding window on table of all possible entries; the
 * window used shifts forward 1 entry for every 10 levels that the Pokemon has
 * (1-10, 11-20, etc.).
 *
 * 9 slots are viewed for the common items window, and 2 slots are viewed for
 * the rare items window. Items in the rare window have an equal chance of
 * being generated (1% each). Items in the common window have a sliding
 * probability:
 *         1: 30%
 *     2 - 7: 10% each
 *      8, 9:  4% each
 *
 * Honey Gather has a 5% chance to generate Honey at the end of the battle,
 * scaling upwards by 5% for every 10 levels that the Pokemon has (5% for
 * levels 1-10, 10% for levels 11-20, etc., capping at 50%).
 *
 * @param battleSys
 * @param battleCtx
 * @return BOOL
 */
BOOL BtlCmd_GenerateEndOfBattleItem(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Set the Trick Room activation flag for the attacker.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TrickRoom(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief GoTo ahead if a given battler has already moved this turn.
 *
 * Inputs:
 * 1. The battler to check.
 * 2. The distance to jump if the battler has already moved this turn.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_IfMovedThisTurn(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief GoTo ahead if a given battler has (or does not have) an item with the
 * given hold effect.
 *
 * Inputs:
 * 1. Opcode. See `CHECK_HAVE`/`CHECK_NOT_HAVE`
 * 2. The battler whose held item is to be checked.
 * 3. The effect to check for.
 * 4. The distance to jump if the battler has (or does not have) an item with
 * the given hold effect.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CheckItemHoldEffect(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Get a battler's held item and store its effect into the
 * specified variable.
 *
 * Inputs:
 * 1. The battler whose item is to be accessed.
 * 2. The variable in which to store the item effect.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_GetItemHoldEffect(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Get a battler's held item and store its effect power into the
 * specified variable.
 *
 * Inputs:
 * 1. The battler whose item is to be accessed.
 * 2. The variable in which to store the item effect power.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_GetItemEffectParam(BattleSystem *battleSys, BattleContext *battleCtx);

#include "constants/battle/terrain.h"
#include "constants/pokemon.h"

// clang-format off
extern const u8 sTerrainCamouflageType[];
// clang-format on

/**
 * @brief Try to change the battler's type to one according to the battle
 * terrain.
 *
 * Inputs:
 * 1. The distance to jump ahead if the user is already of the terrain's
 * corresponding type, or if the user is Arceus.
 *
 * @param battleSys
 * @param battleCtx
 * @return BOOL
 */
BOOL BtlCmd_TryCamouflage(BattleSystem *battleSys, BattleContext *battleCtx);

#include "constants/battle/terrain.h"
#include "constants/moves.h"

// clang-format off
extern const u16 sTerrainMove[];
// clang-format on

/**
 * @brief Get the move which corresponding to this battle's terrain.
 *
 * Side effects:
 * - battleCtx->msgMoveTemp will be set to the terrain's corresponding move.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_GetTerrainMove(BattleSystem *battleSys, BattleContext *battleCtx);

#include "constants/battle/side_effects.h"
#include "constants/battle/terrain.h"

// clang-format off
extern const u32 sTerrainSideEffect[];
// clang-format on

/**
 * @brief Get the secondary effect corresponding to this battle's terrain.
 *
 * Side effects:
 * - battleCtx->sideEffectIndirectFlags will be set to the terrain's
 * corresponding secondary effect flags.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_GetTerrainSecondaryEffect(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Calculate the type and base power of Natural Gift.
 *
 * Inputs:
 * 1. The distance to jump if the attacker's item cannot be used with Natural
 * Gift.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CalcNaturalGiftParams(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to Pluck the defender's berry and grant its effect to the attacker.
 *
 * Inputs:
 * 1. The distance to jump if the defender has Sticky Hold.
 * 2. The distance to jump if the defender's berry does not have a Pluckable
 * effect, or if the defender used their Custap Berry this turn.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryPluck(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to Fling the attacker's item and enact its effect on the defender.
 *
 * Inputs:
 * 1. The distance to jump if the attacker's item does not have a Flingable
 * effect.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryFling(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Show a Yes/No option-select on the bottom screen.
 *
 * Inputs:
 * 1. The type of Yes/No option-select to be shown.
 *
 * @param battleSys
 * @param battleCtx
 * @return BOOL
 */
BOOL BtlCmd_YesNoMenu(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Wait for a result from a displayed Yes/No option-select.
 *
 * This command will NOT modify the sequence cursor until an input is made.
 *
 * Inputs:
 * 1. The distance to jump if the player selected Yes.
 * 2. The distance to jump if the player selected No.
 *
 * Side effects:
 * - battleCtx->battleProgressFlag will be set to TRUE.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_WaitYesNoResult(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Show the Party menu on the bottom screen.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_ChoosePokemonMenu(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Wait for a result from a displayed Party menu.
 *
 * This command will NOT modify the sequence cursor until an input is made.
 *
 * Inputs:
 * 1. The distance to jump if the player selected Cancel.
 *
 * Side effects:
 * - battleCtx->switchedPartySlot will be updated to reflect the chosen
 * party slot for a switch.
 * - battleCtx->battleProgressFlag will be set to TRUE.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_WaitPokemonMenuResult(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Submit the battle result flag to other Wi-fi battlers, if this is
 * a Wi-fi battle.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_SetLinkBattleResult(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Check for Stealth Rock on a battler's side of the field.
 *
 * Inputs:
 * 1. The battler for whom Stealth Rock should be checked.
 * 2. The distance to jump if there is no effect to apply.
 *
 * Side effects:
 * - battleCtx->hpCalcTemp will be set to the HP deduction to apply to the
 * input battler from Stealth Rock.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CheckStealthRock(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Check if a secondary effect should activate.
 *
 * Inputs:
 * 1. The distance to jump ahead if the secondary effect should NOT activate.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CheckEffectActivation(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Check if Chatter's secondary effect should activate based on Chatot's
 * sound data.
 *
 * Inputs:
 * 1. The distance to jump ahead if the secondary effect should NOT activate.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CheckChatterActivation(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Gets a parameter from the current move's data table entry.
 *
 * Inputs:
 * 1. The parameter to be retrieved from the current move.
 *
 * Side effects:
 * - battleCtx->calcTemp will be set to the value of the requested parameter.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_GetCurrentMoveData(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Sets the mosaic effect on a battler's sprite.
 *
 * Inputs:
 * 1. The battler on which to apply the effect.
 * 2. The target distortion level to be applied.
 * 3. The time to wait between individual distortion levels.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_SetMosaic(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Signals that a form change should occur due to the field's weather.
 *
 * Inputs:
 * 1. The battler whose form should be changed.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_ChangeForm(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Issue a signal to shift all terrain graphics into the BG.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_SetBattleBackground(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Use an item from the bag for a battler.
 *
 * Inputs:
 * 1. Which battler is using the item.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_UseBagItem(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to escape the battle from the given slot.
 *
 * Inputs:
 * 1. The battler trying to escape
 * 2. The distance to jump if escape fails
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryEscape(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Show the start-of-battle party gauge.
 *
 * Inputs:
 * 1. The battler whose party gauge should be shown.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_ShowBattleStartPartyGauge(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Hide the start-of-battle party gauge.
 *
 * Inputs:
 * 1. The battler whose party gauge should be hidden.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_HideBattleStartPartyGauge(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Show the mid-battle party gauge.
 *
 * Inputs:
 * 1. The battler whose party gauge should be shown.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_ShowPartyGauge(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Hide the mid-battle party gauge.
 *
 * Inputs:
 * 1. The battler whose party gauge should be hidden.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_HidePartyGauge(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Show the party gauge graphics resources.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_LoadPartyGaugeGraphics(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Hide the party gauge graphics resources.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_FreePartyGaugeGraphics(BattleSystem *battleSys, BattleContext *battleCtx);

BOOL BtlCmd_IncrementGameRecord(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Restore a given battler's sprite, e.g., one that has been hidden
 * behind a Substitute.
 *
 * Inputs:
 * 1. The battler to be restored.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_RestoreSprite(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Triggers any abilities when a move hits its target.
 *
 * Inputs:
 * 1. The distance to jump if there are no effects to trigger.
 *
 * Side effects:
 * - battleCtx->scriptTemp will be set to the subroutine sequence to execute
 * for any triggered effect.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TriggerAbilityOnHit(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Convert a sprite into OAM form.
 *

 * fading them in/out, etc.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_SpriteToOAM(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Convert back from OAM to a sprite.
 *

 * fading them in/out, etc.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_OAMToSprite(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief GoTo ahead a certain distance if the battler is out of Pokemon.
 *
 * Inputs:
 * 1. The battler to be checked
 * 2. The distance to jump if the battler is out of Pokemon
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CheckBlackOut(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Boost a random stat by 2 stages.
 *
 * Inputs:
 * 1. The distance to jump if there are no valid stats to boost.
 *
 * Side effects:
 * - battleCtx->sideEffectDirectFlags will be set to the random stat to be
 * boosted.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_BoostRandomStatBy2(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Remove a battler's held item.
 *
 * Inputs:
 * 1. The battler whose item should be removed.
 *
 * Side effects:
 * - battleCtx->recycleItem will be updated to the battler's old held item.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_RemoveItem(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Check for an item in the Recycle buffer.
 *
 * Inputs:
 * 1. The distance to jump if there is no item in the Recycle buffer.
 *
 * Side effects:
 * - battleCtx->msgItemTemp will be set to the item from the Recycle buffer.
 * - battleCtx->recycleItem will be cleared for the attacker.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryRecycle(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Triggers any held items when a move hits its target.
 *
 * Inputs:
 * 1. The distance to jump if there are no items to be triggered.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TriggerHeldItemOnHit(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Display the result message for a battle.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_PrintBattleResultMessage(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Display the message for escaping a battle.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_PrintEscapeMessage(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Display the message for forfeiting a battle.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_PrintForfeitMessage(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Check if a battler should be left with 1 HP after a move hits.
 *
 * Inputs:
 * 1. The battler to be checked.
 *
 * Side effects:
 * - CompareVarToValue the battler should endure the hit, battleCtx->hpCalcTemp will be updated
 * with the correct amount of damage to leave them at 1 HP, and
 * battleCtx->moveStatusFlags will be updated with the MOVE_STATUS_ENDURED_ITEM
 * flag.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CheckHoldOnWith1HP(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to restore the battler's status on switch-out.
 *
 * Inputs:
 * 1. The battler whose status should be restored.
 * 2. The distance to jump if the battler has fainted, or the battler has no
 * ability which would restore its status on switch-out.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TryRestoreStatusOnSwitch(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Check if a battler has an active Substitute.
 *
 * Inputs:
 * 1. The battler to be checked
 * 2. The distance to jump if Substitute is not active
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CheckSubstitute(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief GoTo ahead a certain distance if a weather-negation effect is active.
 *
 * @param battleSys
 * @param battleCtx
 * @return BOOL
 */
BOOL BtlCmd_CheckIgnoreWeather(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Set the target of the next move to be a random opponent.
 *
 * Inputs:
 * 1. The battler used to determine who is an opponent.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_SetRandomTarget(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Triggers any held items when a pivot move hits its target.
 *
 * Inputs:
 * 1. The distance to jump if there are no items to be triggered.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_TriggerHeldItemOnPivotMove(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Refresh a battler's sprite according to new parameters, e.g., during
 * a mid-battle form change.
 *
 * Inputs:
 * 1. The battler whose sprite should be refreshed.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_RefreshSprite(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Play the "move hit" sound effect.
 *
 * Inputs:
 * 1. The battler who should hear the effect.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_PlayMoveHitSound(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Play a given music track.
 *
 * Inputs:
 * 1. The battler who should hear the music.
 * 2. The track to be played.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_PlayBGM(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Check if the Safari Zone game should continue.
 *
 * Inputs:
 * 1. The distance to jump if the Safari Zone game is not yet over
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CheckSafariGameDone(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Wait a certain number of frames, disabling the skip functionality.
 *
 * Inputs:
 * 1. The number of frames to wait.
 *
 * Side effects:
 * - battleCtx->battleProgressFlag will be set to TRUE.
 *
 * @param battleSys
 * @param battleCtx
 * @return BOOL
 */
BOOL BtlCmd_WaitTime(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Check if the current move is of the given type.
 *
 * Inputs:
 * 1. The type to check for.
 * 2. The distance to jump if the current move is of the given type.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_CheckCurMoveIsType(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Loads a data value from the personal NARC for the given species, using
 * a form specified in a variable.
 *
 * Inputs:
 * 1. The target species.
 * 2. A variable which contains the form to be loaded.
 * 3. The target data value from the personal NARC.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_LoadArchivedMonData(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Reload a Pokemon, refreshing all of its underlying data, e.g., stats,
 * ability, etc.
 *
 * Inputs:
 * 1. The battler which should be reloaded.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_RefreshMonData(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief End the sequence.
 *
 * Side effects:
 * battleCtx->battleProgressFlag will be set to TRUE.
 *
 * @param battleSys
 * @param battleCtx
 * @return FALSE
 */
BOOL BtlCmd_End(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Read a 4-byte chunk from the loaded script and increment the cursor.
 *
 * @param battleCtx
 * @return The read 4-byte chunk.
 */
int BattleScript_Read(BattleContext *battleCtx);

/**
 * @brief Increment the script cursor by a specified amount.
 *
 * @param battleCtx
 * @param i             Increment value
 */
void BattleScript_Iter(BattleContext *battleCtx, int i);

/**
 * @brief Load a script into the script buffer.
 *
 * This will perform a full jump to the accompanying script, abandoning the
 * current execution.
 *
 * @param battleCtx
 * @param narcID        Which NARC to open for the script
 * @param file          Which file in the NARC to load
 */
void BattleScript_Jump(BattleContext *battleCtx, enum NarcID narcID, int file);

/**
 * @brief Load a script into the script buffer, returning to the current
 * execution once finished with the newly-loaded script.
 *
 * @param battleCtx
 * @param narcID        Which NARC to open for the script
 * @param file          Which file in the NARC to load
 */
void BattleScript_Call(BattleContext *battleCtx, enum NarcID narcID, int file);

/**
 * @brief Get a pointer to the requested variable.
 *
 * @param battleSys
 * @param battleCtx
 * @param var           The requested variable. See enum BattleScriptVars.
 * @return Memory address of the requested variable.
 */
void *BattleScript_VarAddress(BattleSystem *battleSys, BattleContext *battleCtx, int var);

typedef struct PokemonStats {
    int stat[STAT_MAX];
} PokemonStats;

/**
 * @brief System task-state machine for controlling the UX flow for a battler
 * gaining Exp. Points.
 *
 * @param task
 * @param inData
 */
void BattleScript_GetExpTask(SysTask *task, void *inData);

/**
 * @brief Compute the effort-value payout for a given party member, considering
 * that they participating in the defeat of an opponent with the given species
 * and form.
 *
 * @param party     The Party struct
 * @param slot      Slot in the party deserving EV payout
 * @param species   The species of the defeated foe
 * @param form      The form of the defeated foe
 */
void BattleScript_CalcEffortValues(Party *party, int slot, int species, int form);

enum CatchMonTaskState {
    SEQ_CATCH_MON_START = 0,
    SEQ_CATCH_MON_CHECK_BATTLE_TYPE,
    SEQ_CATCH_MON_CALC_SHAKES,
    SEQ_CATCH_MON_WAIT_BALL_LAND,
    SEQ_CATCH_MON_WAIT_BALL_OPEN,
    SEQ_CATCH_MON_DO_SHAKES,
    SEQ_CATCH_MON_DECREMENT_REMAINING_SHAKES,
    SEQ_CATCH_MON_WAIT_SHAKES_FINISH,
    SEQ_CATCH_MON_PRINT_POKEMON_WAS_CAUGHT,
    SEQ_CATCH_MON_WAIT_PRINT_POKEMON_WAS_CAUGHT,
    SEQ_CATCH_MON_SET_CAUGHT_SPECIES,
    SEQ_CATCH_MON_FADE_FOR_POKEDEX,
    SEQ_CATCH_MON_SET_POKEDEX_DATA,
    SEQ_CATCH_MON_START_FADE_TO_BLACK_FOR_ASK_NICKNAME,
    SEQ_CATCH_MON_MOVE_FOR_ASK_NICKNAME,
    SEQ_CATCH_MON_CLOSE_POKEDEX,
    SEQ_CATCH_MON_SKIP_POKEDEX,
    SEQ_CATCH_MON_WAIT_FADE_FOR_ASK_NICKNAME,
    SEQ_CATCH_MON_PRINT_YES_NO_GIVE_NICKNAME,
    SEQ_CATCH_MON_PROCESS_INPUT_GIVE_NICKNAME,
    SEQ_CATCH_MON_START_NAMING_SCREEN,
    SEQ_CATCH_MON_FREE_NAMING_SCREEN,
    SEQ_CATCH_MON_DIDNT_GIVE_NICKNAME,
    SEQ_CATCH_MON_GAVE_NICKNAME,
    SEQ_CATCH_MON_WAIT_PRINT_TRANSFERRED_TO_BOX,
    SEQ_CATCH_MON_PRINT_TRAINER_BLOCKED_BALL,
    SEQ_CATCH_MON_PRINT_DONT_BE_A_THIEF,
    SEQ_CATCH_MON_DONE_TRAINER_BLOCKED_BALL,
    SEQ_CATCH_MON_POKEMON_BREAK_FREE,
    SEQ_CATCH_MON_WAIT_SHOW_POKEMON,
    SEQ_CATCH_MON_PRINT_POKEMON_BROKE_FREE,
    SEQ_CATCH_MON_DONE_POKEMON_BROKE_FREE,
    SEQ_CATCH_MON_DONE,
};

enum CatchMonTaskDataIndex {
    CATCH_MON_MSG_INDEX = 0,
    CATCH_MON_DELAY,
    CATCH_MON_TOTAL_SHAKES,
    CATCH_MON_REMAINING_SHAKES
};

void BattleScript_CatchMonTask(SysTask *task, void *inData);

extern const u8 sBasicBallMod[4];

extern const struct Fraction sSafariCatchRate[13];

/**
 * @brief Computes the number of times that a Poke Ball will "shake" when
 * attempting to capture a wild Pokemon.
 *
 * This is, effectively, the capture formula. It performs all computations which
 * factor into whether a given Pokemon will be caught or not, including the wild
 * Pokemon's species, the type of ball being used, and Safari Zone mechanics.
 *
 * @param battleSys
 * @param battleCtx
 * @return The number of times that a Poke Ball will shake during a capture
 * attempt. 4 shakes is defined as a successful capture.
 */
int BattleScript_CalcCatchShakes(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Get a true battler ID from the requested battler value.
 *
 * Input values should fall in the range of
 * BTLSCR_ATTACKER >= battlerIn >= BTLSCR_SWITCHED_MON_AFTER.
 *
 * @param battleSys
 * @param battleCtx
 * @param battlerIn     The requested battler
 * @return ID of the requested battler
 */
int BattleScript_Battler(BattleSystem *battleSys, BattleContext *battleCtx, int battlerIn);

/**
 * @brief Populate a BattleMessageParams struct from input values from the
 * script buffer.
 *
 * As a side effect, the script cursor head will be iterated forward by 2 + N,
 * where N is the number of data values as defined by the tag value read from
 * the script buffer.
 *
 * @param battleCtx
 * @param[out] msgParams
 */
void BattleMessageParams_Make(BattleContext *battleCtx, BattleMessageParams *msgParams)
{
    int tagCount = 0;

    msgParams->id = BattleScript_Read(battleCtx);
    msgParams->tags = BattleScript_Read(battleCtx);

    switch (msgParams->tags) {
    case TAG_NONE:
        tagCount = 0;
        break;

    case TAG_NONE_SIDE_CONSCIOUS:
    case TAG_NICKNAME:
    case TAG_MOVE:
    case TAG_STAT:
    case TAG_ITEM:
    case TAG_NUMBER:
    case TAG_NUMBERS:
    case TAG_TRNAME:
        tagCount = 1;
        break;

    case TAG_NICKNAME_NICKNAME:
    case TAG_NICKNAME_MOVE:
    case TAG_NICKNAME_ABILITY:
    case TAG_NICKNAME_STAT:
    case TAG_NICKNAME_TYPE:
    case TAG_NICKNAME_POKE:
    case TAG_NICKNAME_ITEM:
    case TAG_NICKNAME_POFFIN:
    case TAG_NICKNAME_NUM:
    case TAG_NICKNAME_TRNAME:
    case TAG_NICKNAME_BOX:
    case TAG_MOVE_SIDE:
    case TAG_MOVE_NICKNAME:
    case TAG_MOVE_MOVE:
    case TAG_ABILITY_NICKNAME:
    case TAG_ITEM_MOVE:
    case TAG_NUMBER_NUMBER:
    case TAG_TRNAME_TRNAME:
    case TAG_TRNAME_NICKNAME:
    case TAG_TRNAME_ITEM:
    case TAG_TRNAME_NUM:
    case TAG_TRCLASS_TRNAME:
        tagCount = 2;
        break;

    case TAG_NICKNAME_NICKNAME_MOVE:
    case TAG_NICKNAME_NICKNAME_ABILITY:
    case TAG_NICKNAME_NICKNAME_ITEM:
    case TAG_NICKNAME_MOVE_MOVE:
    case TAG_NICKNAME_MOVE_NUMBER:
    case TAG_NICKNAME_ABILITY_NICKNAME:
    case TAG_NICKNAME_ABILITY_MOVE:
    case TAG_NICKNAME_ABILITY_ITEM:
    case TAG_NICKNAME_ABILITY_STAT:
    case TAG_NICKNAME_ABILITY_TYPE:
    case TAG_NICKNAME_ABILITY_STATUS:
    case TAG_NICKNAME_ABILITY_NUMBER:
    case TAG_NICKNAME_ITEM_NICKNAME:
    case TAG_NICKNAME_ITEM_MOVE:
    case TAG_NICKNAME_ITEM_STAT:
    case TAG_NICKNAME_ITEM_STATUS:
    case TAG_NICKNAME_BOX_BOX:
    case TAG_ITEM_NICKNAME_FLAVOR:
    case TAG_TRNAME_NICKNAME_NICKNAME:
    case TAG_TRCLASS_TRNAME_NICKNAME:
    case TAG_TRCLASS_TRNAME_ITEM:
        tagCount = 3;
        break;

    case TAG_NICKNAME_ABILITY_NICKNAME_MOVE:
    case TAG_NICKNAME_ABILITY_NICKNAME_ABILITY:
    case TAG_NICKNAME_ABILITY_NICKNAME_STAT:
    case TAG_NICKNAME_ITEM_NICKNAME_ITEM:
    case TAG_TRNAME_NICKNAME_TRNAME_NICKNAME:
    case TAG_TRCLASS_TRNAME_NICKNAME_NICKNAME:
    case TAG_TRCLASS_TRNAME_NICKNAME_TRNAME:
    case TAG_TRCLASS_TRNAME_TRCLASS_TRNAME:
        tagCount = 4;
        break;

    case TAG_TRCLASS_TRNAME_NICKNAME_TRCLASS_TRNAME_NICKNAME:
        tagCount = 6;
        break;

    default:
        GF_ASSERT("FALSE");
        break;
    }

    for (int i = 0; i < tagCount; i++) {
        msgParams->params[i] = BattleScript_Read(battleCtx);
    }
}

/**
 * @brief Populate a BattleMessage struct from the input BattleMessageParams struct.
 *
 * @param battleSys
 * @param battleCtx
 * @param msgParams
 * @param[out] msg
 */
void BattleMessage_Make(BattleSystem *battleSys, BattleContext *battleCtx, BattleMessageParams *msgParams, BattleMessage *msg)
{
    msg->id = msgParams->id;
    msg->tags = msgParams->tags;

    switch (msg->tags) {
    case TAG_NONE:
        break;

    case TAG_NONE_SIDE_CONSCIOUS:
        msg->params[0] = BattleScript_Battler(battleSys, battleCtx, msgParams->params[0]);
        break;

    case TAG_NICKNAME:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        break;

    case TAG_MOVE:
        msg->params[0] = BattleMessage_MoveTag(battleCtx, msgParams->params[0]);
        break;

    case TAG_STAT:
        msg->params[0] = BattleMessage_StatTag(battleCtx, msgParams->params[0]);
        break;

    case TAG_ITEM:
        msg->params[0] = BattleMessage_ItemTag(battleCtx, msgParams->params[0]);
        break;

    case TAG_NUMBER:
    case TAG_NUMBERS:
        msg->params[0] = BattleMessage_NumTag(battleCtx, msgParams->params[0]);
        break;

    case TAG_TRNAME:
        msg->params[0] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[0]);
        break;

    case TAG_NICKNAME_NICKNAME:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[1]);
        break;

    case TAG_NICKNAME_MOVE:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_MoveTag(battleCtx, msgParams->params[1]);
        break;

    case TAG_NICKNAME_ABILITY:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_AbilityTag(battleSys, battleCtx, msgParams->params[1]);
        break;

    case TAG_NICKNAME_STAT:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_StatTag(battleCtx, msgParams->params[1]);
        break;

    case TAG_NICKNAME_TYPE:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_TypeTag(battleCtx, msgParams->params[1]);
        break;

    case TAG_NICKNAME_POKE:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_PokeTag(battleSys, battleCtx, msgParams->params[1]);
        break;

    case TAG_NICKNAME_ITEM:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_ItemTag(battleCtx, msgParams->params[1]);
        break;

    case TAG_NICKNAME_POFFIN:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_PoffinTag(battleCtx, msgParams->params[1]);
        break;

    case TAG_NICKNAME_NUM:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_NumTag(battleCtx, msgParams->params[1]);
        break;

    case TAG_NICKNAME_TRNAME:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[1]);
        break;

    case TAG_NICKNAME_BOX:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = msgParams->params[1];
        break;

    case TAG_MOVE_SIDE:
        msg->params[0] = BattleMessage_MoveTag(battleCtx, msgParams->params[0]);
        msg->params[1] = BattleScript_Battler(battleSys, battleCtx, msgParams->params[1]);
        break;

    case TAG_MOVE_NICKNAME:
        msg->params[0] = BattleMessage_MoveTag(battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[1]);
        break;

    case TAG_MOVE_MOVE:
        msg->params[0] = BattleMessage_MoveTag(battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_MoveTag(battleCtx, msgParams->params[1]);
        break;

    case TAG_ABILITY_NICKNAME:
        msg->params[0] = BattleMessage_AbilityTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[1]);
        break;

    case TAG_ITEM_MOVE:
        msg->params[0] = BattleMessage_ItemTag(battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_MoveTag(battleCtx, msgParams->params[1]);
        break;

    case TAG_NUMBER_NUMBER:
        msg->params[0] = BattleMessage_NumTag(battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_NumTag(battleCtx, msgParams->params[1]);
        break;

    case TAG_TRNAME_TRNAME:
        msg->params[0] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[1]);
        break;

    case TAG_TRNAME_NICKNAME:
        msg->params[0] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[1]);
        break;

    case TAG_TRNAME_ITEM:
        msg->params[0] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_ItemTag(battleCtx, msgParams->params[1]);
        break;

    case TAG_TRNAME_NUM:
        msg->params[0] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_NumTag(battleCtx, msgParams->params[1]);
        break;

    case TAG_TRCLASS_TRNAME:
        msg->params[0] = BattleMessage_TrainerClassTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[1]);
        break;

    case TAG_NICKNAME_NICKNAME_MOVE:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_MoveTag(battleCtx, msgParams->params[2]);
        break;

    case TAG_NICKNAME_NICKNAME_ABILITY:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_AbilityTag(battleSys, battleCtx, msgParams->params[2]);
        break;

    case TAG_NICKNAME_NICKNAME_ITEM:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_ItemTag(battleCtx, msgParams->params[2]);
        break;

    case TAG_NICKNAME_MOVE_MOVE:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_MoveTag(battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_MoveTag(battleCtx, msgParams->params[2]);
        break;

    case TAG_NICKNAME_MOVE_NUMBER:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_MoveTag(battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_NumTag(battleCtx, msgParams->params[2]);
        break;

    case TAG_NICKNAME_ABILITY_NICKNAME:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_AbilityTag(battleSys, battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[2]);
        break;

    case TAG_NICKNAME_ABILITY_MOVE:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_AbilityTag(battleSys, battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_MoveTag(battleCtx, msgParams->params[2]);
        break;

    case TAG_NICKNAME_ABILITY_ITEM:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_AbilityTag(battleSys, battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_ItemTag(battleCtx, msgParams->params[2]);
        break;

    case TAG_NICKNAME_ABILITY_STAT:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_AbilityTag(battleSys, battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_StatTag(battleCtx, msgParams->params[2]);
        break;

    case TAG_NICKNAME_ABILITY_TYPE:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_AbilityTag(battleSys, battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_TypeTag(battleCtx, msgParams->params[2]);
        break;

    case TAG_NICKNAME_ABILITY_STATUS:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_AbilityTag(battleSys, battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_StatusTag(battleCtx, msgParams->params[2]);
        break;

    case TAG_NICKNAME_ABILITY_NUMBER:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_AbilityTag(battleSys, battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_NumTag(battleCtx, msgParams->params[2]);
        break;

    case TAG_NICKNAME_ITEM_NICKNAME:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_ItemTag(battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[2]);
        break;

    case TAG_NICKNAME_ITEM_MOVE:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_ItemTag(battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_MoveTag(battleCtx, msgParams->params[2]);
        break;

    case TAG_NICKNAME_ITEM_STAT:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_ItemTag(battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_StatTag(battleCtx, msgParams->params[2]);
        break;

    case TAG_NICKNAME_ITEM_STATUS:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_ItemTag(battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_StatusTag(battleCtx, msgParams->params[2]);
        break;

    case TAG_NICKNAME_BOX_BOX:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = msgParams->params[1];
        msg->params[2] = msgParams->params[2];
        break;

    case TAG_ITEM_NICKNAME_FLAVOR:
        msg->params[0] = BattleMessage_ItemTag(battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_FlavorTag(battleCtx, msgParams->params[2]);
        break;

    case TAG_TRNAME_NICKNAME_NICKNAME:
        msg->params[0] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[2]);
        break;

    case TAG_TRCLASS_TRNAME_NICKNAME:
        msg->params[0] = BattleMessage_TrainerClassTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[2]);
        break;

    case TAG_TRCLASS_TRNAME_ITEM:
        msg->params[0] = BattleMessage_TrainerClassTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_ItemTag(battleCtx, msgParams->params[2]);
        break;

    case TAG_NICKNAME_ABILITY_NICKNAME_MOVE:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_AbilityTag(battleSys, battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[2]);
        msg->params[3] = BattleMessage_MoveTag(battleCtx, msgParams->params[3]);
        break;

    case TAG_NICKNAME_ABILITY_NICKNAME_ABILITY:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_AbilityTag(battleSys, battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[2]);
        msg->params[3] = BattleMessage_AbilityTag(battleSys, battleCtx, msgParams->params[3]);
        break;

    case TAG_NICKNAME_ABILITY_NICKNAME_STAT:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_AbilityTag(battleSys, battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[2]);
        msg->params[3] = BattleMessage_StatTag(battleCtx, msgParams->params[3]);
        break;

    case TAG_NICKNAME_ITEM_NICKNAME_ITEM:
        msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_ItemTag(battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[2]);
        msg->params[3] = BattleMessage_ItemTag(battleCtx, msgParams->params[3]);
        break;

    case TAG_TRNAME_NICKNAME_TRNAME_NICKNAME:
        msg->params[0] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[2]);
        msg->params[3] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[3]);
        break;

    case TAG_TRCLASS_TRNAME_NICKNAME_NICKNAME:
        msg->params[0] = BattleMessage_TrainerClassTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[2]);
        msg->params[3] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[3]);
        break;

    case TAG_TRCLASS_TRNAME_NICKNAME_TRNAME:
        msg->params[0] = BattleMessage_TrainerClassTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[2]);
        msg->params[3] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[3]);
        break;

    case TAG_TRCLASS_TRNAME_TRCLASS_TRNAME:
        msg->params[0] = BattleMessage_TrainerClassTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_TrainerClassTag(battleSys, battleCtx, msgParams->params[2]);
        msg->params[3] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[3]);
        break;

    case TAG_TRCLASS_TRNAME_NICKNAME_TRCLASS_TRNAME_NICKNAME:
        msg->params[0] = BattleMessage_TrainerClassTag(battleSys, battleCtx, msgParams->params[0]);
        msg->params[1] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[1]);
        msg->params[2] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[2]);
        msg->params[3] = BattleMessage_TrainerClassTag(battleSys, battleCtx, msgParams->params[3]);
        msg->params[4] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[4]);
        msg->params[5] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[5]);
        break;

    default:
        GF_ASSERT("FALSE");
        break;
    }
}

/**
 * @brief Build a name tag mask.
 *
 * @param battleSys
 * @param battleCtx
 * @param battlerIn The battler whose name will be applied to the tag mask
 * @return The constructed tag mask
 */
int BattleMessage_NameTag(BattleSystem *battleSys, BattleContext *battleCtx, int battlerIn)
{
    int battler = BattleScript_Battler(battleSys, battleCtx, battlerIn);
    int tag = battler;

    if (battlerIn == BTLSCR_SWITCHED_MON_AFTER) {
        tag |= battleCtx->switchedPartySlot[battler] << 8;
    } else {
        tag |= battleCtx->selectedPartySlot[battler] << 8;
    }

    return tag;
}

/**
 * @brief Tag the move for a battler.
 *
 * @param battleCtx
 * @param battlerIn The battler whose move will be applied to the tag
 * @return The tagged move
 */
int BattleMessage_MoveTag(BattleContext *battleCtx, int battlerIn)
{
    int move;
    switch (battlerIn) {
    case BTLSCR_ATTACKER:
        move = battleCtx->moveCur;
        break;

    case BTLSCR_MSG_TEMP:
        move = battleCtx->msgMoveTemp;
        break;

    default:
        break;
    }

    return move;
}

/**
 * @brief Tag the held item for a battler.
 *
 * @param battleCtx
 * @param battlerIn The battler whose held item will be applied to the tag
 * @return The tagged held item
 */
int BattleMessage_ItemTag(BattleContext *battleCtx, int battlerIn)
{
    int item;
    switch (battlerIn) {
    case BTLSCR_ATTACKER:
        item = battleCtx->battleMons[battleCtx->attacker].heldItem;
        BattleAI_SetHeldItem(battleCtx, battleCtx->attacker, item);
        break;

    case BTLSCR_DEFENDER:
        item = battleCtx->battleMons[battleCtx->defender].heldItem;
        BattleAI_SetHeldItem(battleCtx, battleCtx->defender, item);
        break;

    case BTLSCR_MSG_BATTLER_TEMP:
        item = battleCtx->battleMons[battleCtx->msgBattlerTemp].heldItem;
        BattleAI_SetHeldItem(battleCtx, battleCtx->msgBattlerTemp, item);
        break;

    case BTLSCR_MSG_TEMP:
        item = battleCtx->msgItemTemp;
        break;

    default:
        break;
    }

    return item;
}

/**
 * @brief Tag a number.
 *
 * @param battleCtx
 * @param battlerIn Battler input; only BTLSCR_MSG_TEMP will produce a non-zero result
 * @return The tagged number
 */
int BattleMessage_NumTag(BattleContext *battleCtx, int battlerIn)
{
    int num;
    if (battlerIn == BTLSCR_MSG_TEMP) {
        num = battleCtx->msgTemp;
    }

    return num;
}

/**
 * @brief Tag a type.
 *
 * @param battleCtx
 * @param battlerIn Battler input; only BTLSCR_MSG_TEMP will produce a non-Normal result
 * @return The tagged type
 */
int BattleMessage_TypeTag(BattleContext *battleCtx, int battlerIn)
{
    int type;
    if (battlerIn == BTLSCR_MSG_TEMP) {
        type = battleCtx->msgTemp;
    }

    return type;
}

/**
 * @brief Tag the ability for a battler.
 *
 * @param battleSys
 * @param battleCtx
 * @param battlerIn The battler whose ability will be applied to the tag
 * @return The tagged ability
 */
int BattleMessage_AbilityTag(BattleSystem *battleSys, BattleContext *battleCtx, int battlerIn)
{
    int ability, battler;
    if (battlerIn == BTLSCR_MSG_TEMP) {
        ability = battleCtx->msgAbilityTemp;
    } else {
        battler = BattleScript_Battler(battleSys, battleCtx, battlerIn);
        ability = battleCtx->battleMons[battler].ability;
        BattleAI_SetAbility(battleCtx, battler, ability);
    }

    return ability;
}

/**
 * @brief Tag a stat-name value.
 *
 * @param battleCtx
 * @param battlerIn Battler input; only BTLSCR_MSG_TEMP will produce a non-HP result
 * @return The tagged stat-name
 */
int BattleMessage_StatTag(BattleContext *battleCtx, int battlerIn)
{
    int status;
    if (battlerIn == BTLSCR_MSG_TEMP) {
        status = battleCtx->msgTemp;
    }

    return status;
}

/**
 * @brief Tag a status-name value.
 *
 * @param battleCtx
 * @param battlerIn Battler input; only BTLSCR_MSG_TEMP will produce a non-empty result
 * @return The tagged status-name
 */
int BattleMessage_StatusTag(BattleContext *battleCtx, int battlerIn)
{
    int status;
    if (battlerIn == BTLSCR_MSG_TEMP) {
        status = battleCtx->msgTemp;
    }

    return status;
}

/**
 * @brief Build a name tag mask.
 *
 * This is, strangely, identical to BattleMessage_NameTag, save for not supporting
 * switched mons.
 *
 * @param battleSys
 * @param battleCtx
 * @param battlerIn The battler whose name will be applied to the tag mask
 * @return The constructed tag mask
 */
int BattleMessage_PokeTag(BattleSystem *battleSys, BattleContext *battleCtx, int battlerIn)
{
    int battler = BattleScript_Battler(battleSys, battleCtx, battlerIn);
    int tag = battler;
    tag |= battleCtx->selectedPartySlot[battler] << 8;

    return tag;
}

/**
 * @brief Tag a poffin-name value.
 *
 * @param battleCtx
 * @param battlerIn Battler input; only BTLSCR_MSG_TEMP will produce a non-empty result
 * @return The tagged poffin-name
 */
int BattleMessage_PoffinTag(BattleContext *battleCtx, int battlerIn)
{
    int poffin;
    if (battlerIn == BTLSCR_MSG_TEMP) {
        poffin = battleCtx->msgTemp;
    }

    return poffin;
}

/**
 * @brief Tag a flavor-name value.
 *
 * @param battleCtx
 * @param battlerIn Battler input; only BTLSCR_MSG_TEMP will produce a non-empty result
 * @return The tagged flavor-name
 */
int BattleMessage_FlavorTag(BattleContext *battleCtx, int battlerIn)
{
    int flavor;
    if (battlerIn == BTLSCR_MSG_TEMP) {
        flavor = battleCtx->msgTemp;
    }

    return flavor;
}

/**
 * @brief Tag a trainer class value.
 *
 * @param battleSys
 * @param battleCtx
 * @param battlerIn
 * @return The tagged trainer class value.
 */
int BattleMessage_TrainerClassTag(BattleSystem *battleSys, BattleContext *battleCtx, int battlerIn)
{
    return BattleScript_Battler(battleSys, battleCtx, battlerIn);
}

/**
 * @brief Tag a trainer name.
 *
 * @param battleSys
 * @param battleCtx
 * @param battlerIn
 * @return The tagged trainer name.
 */
int BattleMessage_TrainerNameTag(BattleSystem *battleSys, BattleContext *battleCtx, int battlerIn)
{
    return BattleScript_Battler(battleSys, battleCtx, battlerIn);
}

extern const SpriteTemplate sSpriteTemplate_LevelUpStar;

extern const SpriteTemplate sSpriteTemplate_LevelUpPokeIcon;

void BattleScript_LoadPartyLevelUpIcon(BattleSystem *battleSys, BattleScriptTaskData *data, Pokemon *mon);

void BattleScript_FreePartyLevelUpIcon(BattleSystem *battleSys, BattleScriptTaskData *data);

/**
 * @brief Update friendship value for a fainting battler.
 *
 * The highest-level battler is chosen to determine how much friendship to
 * deduct.
 *
 * @param battleSys
 * @param battleCtx
 * @param faintingBattler
 */
void BattleScript_UpdateFriendship(BattleSystem *battleSys, BattleContext *battleCtx, int faintingBattler);

/**
 * @brief Notify the AI context of a battler's ability after it is announced
 * in any fashion.
 *
 * @param battleCtx
 * @param battler
 * @param ability
 */
void BattleAI_SetAbility(BattleContext *battleCtx, u8 battler, u8 ability);

/**
 * @brief Notify the AI context of a battler's held item after it is announced
 * in any fashion.
 *
 * @param battleCtx
 * @param battler
 * @param item
 */
void BattleAI_SetHeldItem(BattleContext *battleCtx, u8 battler, u16 item);
