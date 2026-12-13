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

void BtlIOCmd_SetEncounter(BattleSystem *battleSys, BattlerData *battlerData)
{
    MonEncounterMessage *message = (MonEncounterMessage *)&battlerData->data[0];

    BattleDisplay_InitTaskSetEncounter(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_ShowEncounter(BattleSystem *battleSys, BattlerData *battlerData)
{
    MonShowMessage *message = (MonShowMessage *)&battlerData->data[0];

    BattleDisplay_InitTaskShowEncounter(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_ShowPokemon(BattleSystem *battleSys, BattlerData *battlerData)
{
    MonShowMessage *message = (MonShowMessage *)&battlerData->data[0];

    BattleDisplay_InitTaskShowPokemon(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_ReturnPokemon(BattleSystem *battleSys, BattlerData *battlerData)
{
    MonReturnMessage *message = (MonReturnMessage *)&battlerData->data[0];

    BattleDisplay_InitTaskReturnPokemon(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_OpenCaptureBall(BattleSystem *battleSys, BattlerData *battlerData)
{
    OpenCaptureBallMessage *message = (OpenCaptureBallMessage *)&battlerData->data[0];

    BattleDisplay_InitTaskOpenCaptureBall(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_DeletePokemon(BattleSystem *battleSys, BattlerData *battlerData)
{
    PokemonSprite_Delete(battlerData->monSprite);
    BattleController_EmitClearCommand(battleSys, battlerData->battler, BATTLE_COMMAND_DELETE_POKEMON);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_SetTrainerEncounter(BattleSystem *battleSys, BattlerData *battlerData)
{
    TrainerEncounterMessage *message = (TrainerEncounterMessage *)&battlerData->data[0];

    BattleDisplay_InitTaskSetTrainerEncounter(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_ThrowTrainerBall(BattleSystem *battleSys, BattlerData *battlerData)
{
    TrainerThrowBallMessage *message = (TrainerThrowBallMessage *)&battlerData->data[0];

    BattleDisplay_InitTaskThrowTrainerBall(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_SlideTrainerOut(BattleSystem *battleSys, BattlerData *battlerData)
{
    BattleDisplay_InitTaskSlideTrainerOut(battleSys, battlerData);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_SlideTrainerIn(BattleSystem *battleSys, BattlerData *battlerData)
{
    TrainerSlideInMessage *message = (TrainerSlideInMessage *)&battlerData->data[0];

    BattleDisplay_InitTaskSlideTrainerIn(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

/**
 * @brief Slide a healthbox in on the screen.
 *
 * @param battleSys
 * @param battlerData
 */
void BtlIOCmd_SlideHealthBoxIn(BattleSystem *battleSys, BattlerData *battlerData)
{
    HealthBoxData *healthboxData = (HealthBoxData *)&battlerData->data[0];

    BattleDisplay_InitTaskSlideHealthBoxIn(battleSys, battlerData, healthboxData);
    ZeroDataBuffer(battlerData);
}

/**
 * @brief Slide a healthbox out of the screen.
 *
 * @param battleSys
 * @param battlerData
 */
void BtlIOCmd_SlideHealthBoxOut(BattleSystem *battleSys, BattlerData *battlerData)
{
    BattleDisplay_InitTaskSlideHealthBoxOut(battleSys, battlerData);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_SetCommandSelection(BattleSystem *battleSys, BattlerData *battlerData)
{
    CommandSetMessage *message = (CommandSetMessage *)&battlerData->data[0];

    BattleSystem_SetUnread_2440(battleSys, message->switchingOrCanPickCommandMask);
    BattleDisplay_InitTaskSetCommandSelection(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_ShowMoveSelectMenu(BattleSystem *battleSys, BattlerData *battlerData)
{
    MoveSelectMenuMessage *message = (MoveSelectMenuMessage *)&battlerData->data[0];

    BattleDisplay_InitTaskShowMoveSelectMenu(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_ShowTargetSelectMenu(BattleSystem *battleSys, BattlerData *battlerData)
{
    TargetSelectMenuMessage *message = (TargetSelectMenuMessage *)&battlerData->data[0];

    BattleDisplay_InitTaskShowTargetSelectMenu(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_ShowBagMenu(BattleSystem *battleSys, BattlerData *battlerData)
{
    BagMenuMessage *message = (BagMenuMessage *)&battlerData->data[0];

    BattleDisplay_InitTaskShowBagMenu(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_ShowPartyMenu(BattleSystem *battleSys, BattlerData *battlerData)
{
    PartyMenuMessage *message = (PartyMenuMessage *)&battlerData->data[0];

    BattleDisplay_InitTaskShowPartyMenu(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_ShowYesNoMenu(BattleSystem *battleSys, BattlerData *battlerData)
{
    YesNoMenuMessage *message = (YesNoMenuMessage *)&battlerData->data[0];

    BattleDisplay_InitTaskShowYesNoMenu(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_PrintAttackMessage(BattleSystem *battleSys, BattlerData *battlerData)
{
    AttackMsgMessage *message = (AttackMsgMessage *)&battlerData->data[0];

    BattleDisplay_PrintAttackMessage(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

/**
 * @brief Print a message to the screen.
 *
 * @param battleSys
 * @param battlerData
 */
void BtlIOCmd_PrintBattleMessage(BattleSystem *battleSys, BattlerData *battlerData)
{
    BattleMessage *battleMsg = (BattleMessage *)&battlerData->data[0];

    BattleDisplay_PrintMessage(battleSys, battlerData, battleMsg);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_SetMoveAnimation(BattleSystem *battleSys, BattlerData *battlerData)
{
    MoveAnimation *moveAnim = (MoveAnimation *)&battlerData->data[0];

    BattleDisplay_InitTaskSetMoveAnimation(battleSys, battlerData, moveAnim);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_FlickerBattler(BattleSystem *battleSys, BattlerData *battlerData)
{
    if (PokemonSprite_GetAttribute(battlerData->monSprite, MON_SPRITE_HIDE) == TRUE) {
        BattleController_EmitClearCommand(battleSys, battlerData->battler, BATTLE_COMMAND_FLICKER_BATTLER);
    } else {
        BattleDisplay_InitTaskFlickerBattler(battleSys, battlerData);
    }

    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_UpdateHPGauge(BattleSystem *battleSys, BattlerData *battlerData)
{
    HPGaugeUpdateMessage *message = (HPGaugeUpdateMessage *)&battlerData->data[0];

    BattleDisplay_InitTaskUpdateHPGauge(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_UpdateExpGauge(BattleSystem *battleSys, BattlerData *battlerData)
{
    ExpGaugeUpdateMessage *message = (ExpGaugeUpdateMessage *)&battlerData->data[0];

    BattleDisplay_InitTaskUpdateExpGauge(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_PlayFaintingSequence(BattleSystem *battleSys, BattlerData *battlerData)
{
    FaintingSequenceMessage *message = (FaintingSequenceMessage *)&battlerData->data[0];

    BattleDisplay_InitTaskPlayFaintingSequence(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_PlaySound(BattleSystem *battleSys, BattlerData *battlerData)
{
    PlaySoundMessage *message = (PlaySoundMessage *)&battlerData->data[0];

    BattleDisplay_PlaySound(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_FadeOut(BattleSystem *battleSys, BattlerData *battlerData)
{
    BattleDisplay_InitTaskFadeOut(battleSys, battlerData);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_ToggleVanish(BattleSystem *battleSys, BattlerData *battlerData)
{
    ToggleVanishMessage *message = (ToggleVanishMessage *)&battlerData->data[0];

    BattleDisplay_InitTaskToggleVanish(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_SetStatusIcon(BattleSystem *battleSys, BattlerData *battlerData)
{
    SetStatusIconMessage *message = (SetStatusIconMessage *)&battlerData->data[0];

    BattleDisplay_SetStatusIcon(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_PrintTrainerMessage(BattleSystem *battleSys, BattlerData *battlerData)
{
    TrainerMsgMessage *message = (TrainerMsgMessage *)&battlerData->data[0];

    BattleDisplay_PrintTrainerMessage(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_PrintRecallMessage(BattleSystem *battleSys, BattlerData *battlerData)
{
    RecallMsgMessage *message = (RecallMsgMessage *)&battlerData->data[0];

    BattleDisplay_PrintRecallMessage(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_PrintSendOutMessage(BattleSystem *battleSys, BattlerData *battlerData)
{
    SendOutMsgMessage *message = (SendOutMsgMessage *)&battlerData->data[0];

    BattleDisplay_PrintSendOutMessage(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_PrintBattleStartMessage(BattleSystem *battleSys, BattlerData *battlerData)
{
    BattleDisplay_PrintBattleStartMessage(battleSys, battlerData);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_PrintLeadMonMessage(BattleSystem *battleSys, BattlerData *battlerData)
{
    LeadMonMsgMessage *message = (LeadMonMsgMessage *)&battlerData->data[0];

    BattleDisplay_PrintLeadMonMessage(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_PlayLevelUpAnimation(BattleSystem *battleSys, BattlerData *battlerData)
{
    BattleDisplay_InitTaskPlayLevelUpAnimation(battleSys, battlerData);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_SetAlertMessage(BattleSystem *battleSys, BattlerData *battlerData)
{
    AlertMsgMessage *message = (AlertMsgMessage *)&battlerData->data[0];

    BattleDisplay_SetAlertMessage(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

void BtlIOCmd_RefreshHPGauge(BattleSystem *battleSys, BattlerData *battlerData)
{
    RefreshHPGaugeMessage *message = (RefreshHPGaugeMessage *)&battlerData->data[0];

    BattleDisplay_RefreshHPGauge(battleSys, battlerData, message);
    ZeroDataBuffer(battlerData);
}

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

void BtlIOCmd_PrintEscapeMessage(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_PrintForfeitMessage(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_RefreshSprite(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_FlyMoveHitSoundEffect(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_PlayMusic(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_SubmitResult(BattleSystem *battleSys, BattlerData *battlerData);

void BtlIOCmd_ClearMessageBox(BattleSystem *battleSys, BattlerData *battlerData);

void ZeroDataBuffer(BattlerData *battlerData);
