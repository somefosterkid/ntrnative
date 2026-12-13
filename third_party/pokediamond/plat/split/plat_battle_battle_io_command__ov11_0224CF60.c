#include "battle/battle_io_command.h"

#include <nitro.h>
#include <string.h>

#include "constants/battle/battle_controller.h"
#include "generated/battle_boot_states.h"

#include "struct_decls/battle_system.h"
#include "struct_defs/battler_data.h"
#include "struct_defs/move_animation.h"

#include "battle/battle_context.h"
#include "battle/battle_controller.h"
#include "battle/battle_display.h"
#include "battle/battle_subscreen.h"
#include "battle/battle_system.h"
#include "battle/common.h"
#include "battle/healthbox.h"
#include "battle/idle_bounce_anim.h"
#include "battle/message_defs.h"
#include "battle/party_gauge.h"
#include "battle_anim/ov12_02235E94.h"
#include "battle_anim/ov12_022380BC.h"
#include "battle_anim/struct_ov12_02237728.h"

#include "bg_window.h"
#include "character_sprite.h"
#include "flags.h"
#include "heap.h"
#include "narc.h"
#include "palette.h"
#include "party.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "sprite_system.h"

typedef void (*BattleCommandPtr)(BattleSystem *, BattlerData *);

BattlerData *BattlerData_New(BattleSystem *battleSys, BattlerInitData *battlerInitData);
void BattleSystem_ExecuteBattlerCommand(BattleSystem *battleSys, BattlerData *battlerData);
void BattlerData_Delete(BattleSystem *battleSys, BattlerData *battlerData, int renderMode);
void BattlerData_InitSendOutBallThrow(BattleSystem *battleSys, BattlerData *battlerData, int ballID, int unused);
void BtlIOCmd_None(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_SetupUI(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_SetEncounter(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_ShowEncounter(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_ShowPokemon(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_ReturnPokemon(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_OpenCaptureBall(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_DeletePokemon(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_SetTrainerEncounter(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_ThrowTrainerBall(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_SlideTrainerOut(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_SlideTrainerIn(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_SlideHealthBoxIn(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_SlideHealthBoxOut(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_SetCommandSelection(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_ShowMoveSelectMenu(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_ShowTargetSelectMenu(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_ShowBagMenu(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_ShowPartyMenu(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_ShowYesNoMenu(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_PrintAttackMessage(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_PrintBattleMessage(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_SetMoveAnimation(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_FlickerBattler(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_UpdateHPGauge(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_UpdateExpGauge(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_PlayFaintingSequence(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_PlaySound(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_FadeOut(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_ToggleVanish(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_SetStatusIcon(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_PrintTrainerMessage(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_PrintRecallMessage(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_PrintSendOutMessage(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_PrintBattleStartMessage(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_PrintLeadMonMessage(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_PlayLevelUpAnimation(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_SetAlertMessage(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_RefreshHPGauge(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_UpdatePartyMon(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_SlideInPanel(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_StopGaugeAnimation(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_RefreshPartyStatus(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_ForgetMove(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_SetMosaic(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_ChangeWeatherForm(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_UpdateBg(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_ClearTouchScreen(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_ShowBattleStartPartyGauge(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_HideBattleStartPartyGauge(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_ShowPartyGauge(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_HidePartyGauge(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_LoadPartyGaugeGraphics(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_FreePartyGaugeGraphics(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_IncrementRecord(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_PrintLinkWaitMessage(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_RestoreSprite(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_SpriteToOAM(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_OAMToSprite(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_PrintResultMessage(BattleSystem *battleSys, BattlerData *battlerData);
static void BtlIOCmd_PrintEscapeMessage(BattleSystem *battleSys, BattlerData *battlerData);
static void BtlIOCmd_PrintForfeitMessage(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_RefreshSprite(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_FlyMoveHitSoundEffect(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_PlayMusic(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_SubmitResult(BattleSystem *battleSys, BattlerData *battlerData);
void BtlIOCmd_ClearMessageBox(BattleSystem *battleSys, BattlerData *battlerData);
void ZeroDataBuffer(BattlerData *battlerData);

extern const u8 sBallThrowTypes[];

BattlerData *BattlerData_New(BattleSystem *battleSys, BattlerInitData *battlerInitData);

void BattlerData_InitSendOutBallThrow(BattleSystem *battleSys, BattlerData *battlerData, int ballID, int unused);

extern const BattleCommandPtr sBattleCommands[];

void BattleSystem_ExecuteBattlerCommand(BattleSystem *battleSys, BattlerData *battlerData);

void BattlerData_Delete(BattleSystem *battleSys, BattlerData *battlerData, int renderMode);

void BtlIOCmd_None(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_SetupUI(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_SetEncounter(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_ShowEncounter(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_ShowPokemon(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_ReturnPokemon(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_OpenCaptureBall(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_DeletePokemon(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_SetTrainerEncounter(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_ThrowTrainerBall(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_SlideTrainerOut(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_SlideTrainerIn(BattleSystem *battleSys, BattlerData *battlerData);

/**
 * @brief Slide a healthbox in on the screen.
 *
 * @param battleSys
 * @param battlerData
 */
void BtlIOCmd_SlideHealthBoxIn(BattleSystem *battleSys, BattlerData *battlerData);

/**
 * @brief Slide a healthbox out of the screen.
 *
 * @param battleSys
 * @param battlerData
 */
void BtlIOCmd_SlideHealthBoxOut(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_SetCommandSelection(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_ShowMoveSelectMenu(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_ShowTargetSelectMenu(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_ShowBagMenu(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_ShowPartyMenu(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_ShowYesNoMenu(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_PrintAttackMessage(BattleSystem *battleSys, BattlerData *battlerData);

/**
 * @brief Print a message to the screen.
 *
 * @param battleSys
 * @param battlerData
 */
void BtlIOCmd_PrintBattleMessage(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_SetMoveAnimation(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_FlickerBattler(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_UpdateHPGauge(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_UpdateExpGauge(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_PlayFaintingSequence(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_PlaySound(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_FadeOut(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_ToggleVanish(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_SetStatusIcon(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_PrintTrainerMessage(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_PrintRecallMessage(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_PrintSendOutMessage(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_PrintBattleStartMessage(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_PrintLeadMonMessage(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_PlayLevelUpAnimation(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_SetAlertMessage(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_RefreshHPGauge(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_UpdatePartyMon(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_SlideInPanel(BattleSystem *battleSys, BattlerData *battlerData)
{
    u32 battleType = BattleSystem_GetBattleType(battleSys);
    BattleSubscreen *btlSubscreen = BattleSystem_GetBattleSubscreen(battleSys);

    if (battlerData->bootState == BATTLER_BOOT_STATE_NORMAL) {
        if ((battleType & BATTLE_TYPE_2vs2)
            || ((battleType & BATTLE_TYPE_2vs2) == FALSE && battlerData->battlerType != BATTLER_TYPE_PLAYER_SIDE_SLOT_2)) {
            BattleSubscreen_StartPanelSlide(btlSubscreen, -0xd00, 0);
        }
    }

    BattleController_EmitClearCommand(battleSys, battlerData->battler, battlerData->data[0]);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_StopGaugeAnimation(BattleSystem *battleSys, BattlerData *battlerData)
{
    Healthbox_Deactivate(&battlerData->healthbox);
    BattlerData_StopIdleBounceAnim(battlerData);
    BattleController_EmitClearCommand(battleSys, battlerData->battler, battlerData->data[0]);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_RefreshPartyStatus(BattleSystem *battleSys, BattlerData *battlerData)
{
    RefreshPartyStatusMessage *message = (RefreshPartyStatusMessage *)&battlerData->data[0];
    Pokemon *mon;
    int i, partyCount, ability;
    u32 clearedStatus = 0;
    partyCount = BattleSystem_GetPartyCount(battleSys, battlerData->battler);

    for (i = 0; i < partyCount; i++) {
        mon = BattleSystem_GetPartyPokemon(battleSys, battlerData->battler, i);

        if (message->ability == ABILITY_MOLD_BREAKER) {
            ability = ABILITY_NONE;
        } else {
            ability = Pokemon_GetValue(mon, MON_DATA_ABILITY, NULL);
        }

        if (message->move != MOVE_HEAL_BELL || (message->move == MOVE_HEAL_BELL && ability != ABILITY_SOUNDPROOF)) {
            Pokemon_SetValue(mon, 0x9f, (u8 *)&clearedStatus);
        }
    }

    BattleController_EmitClearCommand(battleSys, battlerData->battler, message->command);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_ForgetMove(BattleSystem *battleSys, BattlerData *battlerData)
{
    ForgetMoveMessage *message = (ForgetMoveMessage *)&battlerData->data[0];

    BattleDisplay_InitTaskForgetMove(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_SetMosaic(BattleSystem *battleSys, BattlerData *battlerData)
{
    MosaicSetMessage *message = (MosaicSetMessage *)&battlerData->data[0];

    BattleDisplay_InitTaskSetMosaic(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_ChangeWeatherForm(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_UpdateBg(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_ClearTouchScreen(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_ShowBattleStartPartyGauge(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_HideBattleStartPartyGauge(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_ShowPartyGauge(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_HidePartyGauge(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_LoadPartyGaugeGraphics(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_FreePartyGaugeGraphics(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_IncrementRecord(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_PrintLinkWaitMessage(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_RestoreSprite(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_SpriteToOAM(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_OAMToSprite(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_PrintResultMessage(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_PrintEscapeMessage(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_PrintForfeitMessage(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_RefreshSprite(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_FlyMoveHitSoundEffect(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_PlayMusic(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_SubmitResult(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_ClearMessageBox(BattleSystem *battleSys, BattlerData *battlerData);

void ZeroDataBuffer(BattlerData *battlerData);
