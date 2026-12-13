#include "constants/battle/battle_controller.h"

#include <nitro.h>
#include <string.h>

#include "constants/pokemon.h"
#include "constants/species.h"
#include "generated/genders.h"

#include "struct_decls/battle_system.h"
#include "struct_defs/battle_system.h"
#include "struct_defs/battler_data.h"
#include "struct_defs/move_animation.h"

#include "battle/battle_context.h"
#include "battle/battle_controller.h"
#include "battle/battle_controller_player.h"
#include "battle/battle_lib.h"
#include "battle/battle_system.h"
#include "battle/common.h"
#include "battle/message_defs.h"

#include "communication_system.h"
#include "flags.h"
#include "move_table.h"
#include "party.h"
#include "pokemon.h"
#include "unk_0202F1D4.h"
#include "unk_0207A6DC.h"

void BattleController_SendLocalMessage(BattleSystem *battleSys, int recipient, int battler, void *message, u8 size);
void SendMessage(BattleSystem *battleSys, int recipient, int battler, void *message, u8 size);
void PartyGaugeData_New(BattleSystem *battleSys, BattleContext *battleCtx, PartyGaugeData *partyGauge, int command, int battler);

/**
 * @brief Sends a message in a single player battle
 *
 * @param battleSys
 * @param recipient
 * @param battler
 * @param message
 * @param size
 */
void BattleController_SendLocalMessage(BattleSystem *battleSys, int recipient, int battler, void *message, u8 size);

/**
 * @brief Recieves a message in a single player battle
 *
 * @param battleSys
 * @param data
 *
 * @return Whether or not the message was successfully recieved
 */
BOOL BattleController_RecvLocalMessage(BattleSystem *battleSys, void *message);

/**
 * @brief Tries to recieve a message in a single player battle, exits with no response if the read index is caught up to the write index
 *
 * @param battleSys
 * @param recipient
 */
void BattleController_TryRecvLocalMessage(BattleSystem *battleSys, int recipient);

/**
 * @brief Sends a message to a recipient (server or client)
 *
 *  If sending to a server, battler will be the responder's id
 *  If sending to a client, battler will be the affected battler's id (?)
 *  If sending to a server queue, battler will be removed from the server's queue
 *
 * @param battleSys
 * @param recipient
 * @param battler
 * @param message
 * @param size
 */
void SendMessage(BattleSystem *battleSys, int recipient, int battler, void *message, u8 size);

/**
 * @brief Emits a message to set up the battle UI
 *
 * @param battleSys
 * @param battler
 */
void BattleController_EmitSetupBattleUI(BattleSystem *battleSys, int battler);

/**
 * @brief Emits a message to set a wild encounter
 *
 * @param battleSys
 * @param battler
 */
void BattleController_EmitSetEncounter(BattleSystem *battleSys, int battler);

/**
 * @brief Emits a message to show a wild encounter
 *
 * @param battleSys
 * @param battler
 */
void BattleController_EmitShowEncounter(BattleSystem *battleSys, int battler);

/**
 * @brief Emits a message to show a Pokemon
 *
 * @param battleSys
 * @param battler
 * @param capturedBall
 * @param param3
 */
void BattleController_EmitShowPokemon(BattleSystem *battleSys, int battler, int capturedBall, int quickSendOut)
{
    MonShowMessage message;
    int i;

    message.command = BATTLE_COMMAND_SHOW_POKEMON;

    if (battleSys->battleCtx->battleMons[battler].statusVolatile & VOLATILE_CONDITION_TRANSFORM) {
        message.gender = battleSys->battleCtx->battleMons[battler].moveEffectsData.transformedGender;
        message.personality = battleSys->battleCtx->battleMons[battler].moveEffectsData.transformedPID;
    } else {
        message.gender = battleSys->battleCtx->battleMons[battler].gender;
        message.personality = battleSys->battleCtx->battleMons[battler].personality;
    }

    message.isShiny = battleSys->battleCtx->battleMons[battler].isShiny;
    message.species = battleSys->battleCtx->battleMons[battler].species;
    message.cryModulation = Battler_CryModulation(battleSys->battleCtx, battler, BattleSystem_GetBattlerType(battleSys, battler), 0);
    message.selectedPartySlot = battleSys->battleCtx->selectedPartySlot[battler];
    message.formNum = battleSys->battleCtx->battleMons[battler].formNum;

    if (capturedBall) {
        message.capturedBall = capturedBall;
    } else {
        message.capturedBall = battleSys->battleCtx->battleMons[battler].capturedBall;
    }

    message.isQuickSendOut = quickSendOut;
    message.isSubstitute = (battleSys->battleCtx->battleMons[battler].statusVolatile & VOLATILE_CONDITION_SUBSTITUTE) != 0;

    BattleSystem_GetBattleParticipantMask(battleSys, battler, message.selectedPartySlot);

    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        message.moves[i] = BattleMon_Get(battleSys->battleCtx, battler, BATTLEMON_MOVE_1 + i, NULL);
        message.curPP[i] = BattleMon_Get(battleSys->battleCtx, battler, BATTLEMON_CUR_PP_1 + i, NULL);
        message.maxPP[i] = BattleMon_Get(battleSys->battleCtx, battler, BATTLEMON_MAX_PP_1 + i, NULL);
    }

    BattleMon_Get(battleSys->battleCtx, battler, BATTLEMON_NICKNAME, &message.nickname);

    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        message.battleMonSpecies[i] = battleSys->battleCtx->battleMons[i].species;
        message.battleMonIsShiny[i] = battleSys->battleCtx->battleMons[i].isShiny;
        message.battleMonFormNums[i] = battleSys->battleCtx->battleMons[i].formNum;

        if (battleSys->battleCtx->battleMons[i].statusVolatile & VOLATILE_CONDITION_TRANSFORM) {
            message.battleMonGenders[i] = battleSys->battleCtx->battleMons[i].moveEffectsData.transformedGender;
            message.battleMonPersonalities[i] = battleSys->battleCtx->battleMons[i].moveEffectsData.transformedPID;
        } else {
            message.battleMonGenders[i] = battleSys->battleCtx->battleMons[i].gender;
            message.battleMonPersonalities[i] = battleSys->battleCtx->battleMons[i].personality;
        }
    }

    SendMessage(battleSys, COMM_RECIPIENT_CLIENT, battler, &message, sizeof(MonShowMessage));
}

/**

 *
 * @param battleSys
 * @param battleCtx
 * @param battler
 */
void BattleController_EmitReturnPokemon(BattleSystem *battleSys, BattleContext *battleCtx, int battler)
{
    MonReturnMessage message;
    int face;
    int formNum;
    int i;

    if (battleSys->battlers[battler]->battlerType & BATTLER_TYPE_SOLO_ENEMY) {
        face = FACE_FRONT;
    } else {
        face = FACE_BACK;
    }

    formNum = battleSys->battleCtx->battleMons[battler].formNum;
    message.command = BATTLE_COMMAND_RETURN_POKEMON;

    if (battleSys->battleCtx->battleMons[battler].statusVolatile & VOLATILE_CONDITION_TRANSFORM) {
        message.yOffset = LoadPokemonSpriteYOffset(battleSys->battleCtx->battleMons[battler].species, battleSys->battleCtx->battleMons[battler].moveEffectsData.transformedGender, face, formNum, battleSys->battleCtx->battleMons[battler].moveEffectsData.transformedPID);
    } else {
        message.yOffset = LoadPokemonSpriteYOffset(battleSys->battleCtx->battleMons[battler].species, battleSys->battleCtx->battleMons[battler].gender, face, formNum, battleSys->battleCtx->battleMons[battler].personality);
    }

    message.capturedBall = battleSys->battleCtx->battleMons[battler].capturedBall;
    message.isSubstitute = (battleSys->battleCtx->battleMons[battler].statusVolatile & VOLATILE_CONDITION_SUBSTITUTE) != 0;

    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        message.battleMonSpecies[i] = battleCtx->battleMons[i].species;
        message.battleMonIsShiny[i] = battleCtx->battleMons[i].isShiny;
        message.battleMonFormNums[i] = battleCtx->battleMons[i].formNum;

        if (battleCtx->battleMons[i].statusVolatile & VOLATILE_CONDITION_TRANSFORM) {
            message.battleMonGenders[i] = battleCtx->battleMons[i].moveEffectsData.transformedGender;
            message.battleMonPersonalities[i] = battleCtx->battleMons[i].moveEffectsData.transformedPID;
        } else {
            message.battleMonGenders[i] = battleCtx->battleMons[i].gender;
            message.battleMonPersonalities[i] = battleCtx->battleMons[i].personality;
        }
    }

    SendMessage(battleSys, COMM_RECIPIENT_CLIENT, battler, &message, sizeof(MonReturnMessage));
}

/**
 * @brief Emits a message to set up the animation to try and catch a Pokemon with a given Poke Ball
 *
 * @param battleSystem
 * @param battler
 * @param ball
 */
void BattleController_EmitOpenCaptureBall(BattleSystem *battleSys, int battler, int ball)
{
    OpenCaptureBallMessage message;
    int face;
    int formNum;

    if (battleSys->battlers[battler]->battlerType & BATTLER_TYPE_SOLO_ENEMY) {
        face = FACE_FRONT;
    } else {
        face = FACE_BACK;
    }

    formNum = battleSys->battleCtx->battleMons[battler].formNum;
    message.command = BATTLE_COMMAND_OPEN_CAPTURE_BALL;

    if (battleSys->battleCtx->battleMons[battler].statusVolatile & VOLATILE_CONDITION_TRANSFORM) {
        message.yOffset = LoadPokemonSpriteYOffset(battleSys->battleCtx->battleMons[battler].species, battleSys->battleCtx->battleMons[battler].moveEffectsData.transformedGender, face, formNum, battleSys->battleCtx->battleMons[battler].moveEffectsData.transformedPID);
    } else {
        message.yOffset = LoadPokemonSpriteYOffset(battleSys->battleCtx->battleMons[battler].species, battleSys->battleCtx->battleMons[battler].gender, face, formNum, battleSys->battleCtx->battleMons[battler].personality);
    }

    message.ball = ball;
    SendMessage(battleSys, COMM_RECIPIENT_CLIENT, battler, &message, sizeof(OpenCaptureBallMessage));
}

/**
 * @brief Emits a message to delete a Pokemon's sprite
 *
 * @param battleSys
 * @param battler
 */
void BattleController_EmitDeletePokemon(BattleSystem *battleSys, int battler)
{
    int command = BATTLE_COMMAND_DELETE_POKEMON;
    SendMessage(battleSys, COMM_RECIPIENT_CLIENT, battler, &command, sizeof(int));
}

/**
 * @brief Emits a message to set a trainer encounter
 *
 * @param battleSystem
 * @param battler
 */
void BattleController_EmitSetTrainerEncounter(BattleSystem *battleSys, int battler)
{
    TrainerEncounterMessage message;

    message.command = BATTLE_COMMAND_SET_TRAINER_ENCOUNTER;
    message.trainerType = battleSys->trainers[battler].header.trainerType;
    message.unread = battleSys->unwritten[battler];

    SendMessage(battleSys, COMM_RECIPIENT_CLIENT, battler, &message, sizeof(TrainerEncounterMessage));
}

/**
 * @brief Emits a message for a trainer to throw a Pokeball
 *
 * @param battleSys
 * @param battler
 * @param ballTypeIn
 */
void BattleController_EmitThrowTrainerBall(BattleSystem *battleSys, int battler, int ballTypeIn)
{
    TrainerThrowBallMessage message;

    message.command = BATTLE_COMMAND_THROW_TRAINER_BALL;
    message.ballTypeIn = ballTypeIn;
    message.selectedPartySlot = battleSys->battleCtx->selectedPartySlot[BattleSystem_GetPartner(battleSys, battler)];

    SendMessage(battleSys, COMM_RECIPIENT_CLIENT, battler, &message, sizeof(TrainerThrowBallMessage));
}

/**
 * @brief Emits a message to slide out a trainer sprite
 *
 * @param battleSys
 * @param battler
 */
void BattleController_EmitSlideTrainerOut(BattleSystem *battleSys, int battler)
{
    int command = BATTLE_COMMAND_SLIDE_TRAINER_OUT;

    SendMessage(battleSys, COMM_RECIPIENT_CLIENT, battler, &command, sizeof(int));
}

/**
 * @brief Emits a message to slide in a trainer sprite
 *
 * @param battleSys
 * @param battler
 * @param posIn
 */
void BattleController_EmitSlideTrainerIn(BattleSystem *battleSys, int battler, int posIn)
{
    TrainerSlideInMessage message;

    message.command = BATTLE_COMMAND_SLIDE_TRAINER_IN;
    message.trainerType = battleSys->trainers[battler].header.trainerType;
    message.unread = battleSys->unwritten[battler];
    message.posIn = posIn;

    SendMessage(battleSys, COMM_RECIPIENT_CLIENT, battler, &message, sizeof(TrainerSlideInMessage));
}

/**
 * @brief Emits a message to slide the healthbox in for a given battler
 *
 * @param battleSys
 * @param battleCtx
 * @param battler
 * @param delay     Optional frame-delay to wait until execution.
 */
void BattleController_EmitSlideHealthBoxIn(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int delay);

/**
 * @brief Emits a message to slide the healthbox out for a given battler
 *
 * @param battleSys
 * @param battler
 */
void BattleController_EmitSlideHealthBoxOut(BattleSystem *battleSys, int battler);

/**
 * @brief Emits a message to set the lower menu to the command selection screen
 *
 * @param battleSys
 * @param battleCtx
 * @param battler
 * @param partySlot
 */
void BattleController_EmitSetCommandSelection(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int partySlot);

void BattleController_EmitSelectedCommand(BattleSystem *battleSys, int battler, int command);

/**
 * @brief Emits a message to show the move selection menu
 *
 * @param battleSys
 * @param battleCtx
 * @param battler
 */
void BattleController_EmitShowMoveSelectMenu(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

void BattleController_EmitSelectedMove(BattleSystem *battleSys, int battler, int command);

/**
 * @brief Emits a message to show the target selection menu
 *
 * @param battleSys
 * @param battleCtx
 * @param range
 * @param battler
 */
void BattleCommand_EmitShowTargetSelectMenu(BattleSystem *battleSys, BattleContext *battleCtx, int range, int battler);

void BattleController_EmitSelectedTarget(BattleSystem *battleSys, int battler, int command);

/**
 * @brief Emits a message to bring up the bag menu
 *
 * @param battleSys
 * @param battleCtx
 * @param battler
 */
void BattleController_EmitShowBagMenu(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

void BattleController_EmitSelectedBagItem(BattleSystem *battleSys, int battler, BattleItemUse message);

/**
 * @brief Emits a message to show the party menu
 *
 * @param battleSys
 * @param battleCtx
 * @param battler
 * @param listMode
 * @param canSwitch
 * @param doublesSelection
 */
void BattleController_EmitShowPartyMenu(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int listMode, int canSwitch, int doublesSelection);

void BattleController_EmitPartyMenuResult(BattleSystem *battleSys, int battler, int command);

/**
 * @brief Emits a message to show the yes/no menu
 *
 * @param battleSys
 * @param battleCtx
 * @param battler
 * @param promptMsg
 * @param tesnoType
 * @param move
 * @param nickname
 */
void BattleController_EmitShowYesNoMenu(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int promptMsg, int yesNoType, int move, int nickname);

/**
 * @brief Emits a message to print a text message related to the current move
 *
 * @param battleSys
 * @param battleCtx
 */
void BattleController_EmitPrintAttackMessage(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Emits a BattleMessage to the I/O queue for display on the screen.
 *
 * @param battleSys
 * @param battleCtx
 * @param battleMsg
 */
void BattleController_EmitPrintMessage(BattleSystem *battleSys, BattleContext *battleCtx, BattleMessage *battleMsg);

/**
 * @brief Emits a message to play a move animation for the current move
 *
 * @param battleSys
 * @param battleCtx
 * @param param2
 */
void BattleController_EmitPlayMoveAnimation(BattleSystem *battleSys, BattleContext *battleCtx, u16 move);

/**
 * @brief Emits a message to play a move animation for the current move, using the given attacker and defender
 *
 * @param battleSys
 * @param battleCtx
 * @param param2
 * @param attacker
 * @param defender
 */
void BattleController_EmitPlayMoveAnimationA2D(BattleSystem *battleSys, BattleContext *battleCtx, u16 move, int attacker, int defender);

/**
 * @brief Emits a message to flicker the specified battler's sprite
 *
 * @param battleSys
 * @param battler
 * @param unused
 */
void BattleController_EmitFlickerBattlerSprite(BattleSystem *battleSys, int battler, u32 unused);

/**
 * @brief Emits a message to update the HP Gauge
 *
 * @param battleSys
 * @param battleCtx
 * @param battler
 */
void BattleController_EmitUpdateHPGauge(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

/**
 * @brief Emits a message to update the EXP Gauge
 *
 * @param battleSys
 * @param battleCtx
 * @param battler
 * @param curExp
 */
void BattleController_EmitUpdateExpGauge(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int curExp);

/**
 * @brief Emits a message to play the Pokemon fainting animation
 *
 * @param battleSys
 * @param battleCtx
 * @param battler
 */
void BattleController_EmitPlayFaintingSequence(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

/**
 * @brief Emits a message to play a sound with the given ID
 *
 * @param battleSys
 * @param battleCtx
 * @param sdatID
 * @param battler
 */
void BattleController_EmitPlaySound(BattleSystem *battleSys, BattleContext *battleCtx, int sdatID, int battler);

/**
 * @brief Emits a message to fade out the screen
 *
 * @param battleSys
 * @param battleCtx
 */
void BattleController_EmitFadeOut(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Emits a message to fade out the screen
 *
 * @param battleSys
 * @param battler
 * @param toggle
 */
void BattleController_EmitToggleVanish(BattleSystem *battleSys, int battler, int toggle);

/**
 * @brief Emits a message to set the status icon on the battler's HealthBox
 *
 * @param battleSys
 * @param battler
 * @param status
 */
void BattleController_EmitSetStatusIcon(BattleSystem *battleSys, int battler, int status);

/**
 * @brief Emits a message to print a trainer's (text) message
 *
 * @param battleSys
 * @param battler
 * @param msg
 */
void BattleController_EmitTrainerMessage(BattleSystem *battleSys, int battler, int msg);

/**
 * @brief Emits a message to play a status effect's animation
 *
 * @param battleSys
 * @param battleCtx
 * @param battler
 * @param secondaryAnimID
 */
void BattleController_EmitPlayStatusEffect(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int secondaryAnimID);

/**
 * @brief Emits a message to play a status effect's animation, with a specified attacker and defender
 *
 * @param battleSys
 * @param battleCtx
 * @param attacker
 * @param defender
 * @param secondaryAnimID
 */
void BattleController_EmitPlayStatusEffectAToD(BattleSystem *battleSys, BattleContext *battleCtx, int attacker, int defender, int secondaryAnimID);

/**
 * @brief Emits a message to print a recall (text) message
 *
 * @param battleSys
 * @param battleCtx
 * @param battler
 * @param partySlot
 */
void BattleController_EmitRecallMessage(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int partySlot);

/**
 * @brief Emits a message to print a send out (text) message
 *
 * @param battleSys
 * @param battleCtx
 * @param battler
 * @param partySlot
 */
void BattleController_EmitSendOutMessage(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int partySlot);

/**
 * @brief Emits a message to print a battle start (text) message
 *
 * @param battleSys
 * @param battleCtx
 * @param battler
 */
void BattleController_EmitBattleStartMessage(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

/**
 * @brief Emits a message ot print a lead mon (text) message
 *
 * @param battleSys
 * @param battleCtx
 * @param battler
 */
void BattleController_EmitLeadMonMessage(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

/**
 * @brief Emits a message to play the level up animation
 *
 * @param battleSys
 * @param battler
 */
void BattleController_EmitPlayLevelUpAnimation(BattleSystem *battleSys, int battler);

/**
 * @brief Emits a message to print an alert (text) message
 *
 * @param battleSys
 * @param battler
 * @param msg
 */
void BattleController_EmitSetAlertMessage(BattleSystem *battleSys, int battler, BattleMessage msg);

void BattleController_EmitAlertMessageAck(BattleSystem *battleSys, int battler);

/**
 * @brief Emits a message to refresh the HP Gauge
 *
 * @param battleSys
 * @param battleCtx
 * @param battler
 */
void BattleController_EmitRefreshHPGauge(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

/**
 * @brief Emits a message to update a BattleMon struct, usually after a form change, level up, or item change
 *
 * @param battleSys
 * @param battleCtx
 * @param battler
 */
void BattleController_EmitUpdatePartyMon(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

void BattleController_EmitSlideInPanel(BattleSystem *battleSys, int battler);

/**
 * @brief Emits a message to stop gauge animations
 *
 * @param battleSys
 * @param battler
 */
void BattleController_EmitStopGaugeAnimation(BattleSystem *battleSys, int battler);

/**
 * @brief Emits a message to refresh the whole party's status
 *
 * @param battleSys
 * @param battleCtx
 * @param battler
 * @param move
 */
void BattleController_EmitRefreshPartyStatus(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int move);

/**
 * @brief Emits a message to forget a move to learn a new one
 *
 * @param battleSys
 * @param battler
 * @param move
 * @param slot
 */
void BattleController_EmitForgetMove(BattleSystem *battleSys, int battler, int move, int slot);

/**
 * @brief Emits a message to set a Pokemon's sprite to play the mosaic animation
 *
 * @param battleSys
 * @param battler
 * @param intensity
 * @param wait
 */
void BattleController_EmitSetMosaic(BattleSystem *battleSys, int battler, int intensity, int wait);

/**
 * @brief Emits a message to change a Pokemon's form based on the weath
 *
 * @param battleSys
 * @param battler
 */
void BattleController_EmitChangeWeatherForm(BattleSystem *battleSys, int battler);

/**
 * @brief Emits a message to update the BG layer
 *
 * @param battleSys
 * @param battler
 */
void BattleController_EmitUpdateBG(BattleSystem *battleSys, int battler);

/**
 * @brief Emits a message to clear the touchscreen
 *
 * @param battleSys
 * @param battler
 */
void BattleController_EmitClearTouchScreen(BattleSystem *battleSys, int battler);

/**
 * @brief Emits a message to show the party gauge at the start of the battle
 *
 * @param battleSys
 * @param battler
 */
void BattleController_EmitShowBattleStartPartyGauge(BattleSystem *battleSys, int battler);

/**
 * @brief Emits a message to hide the party gauge at the start of the battle
 *
 * @param battleSys
 * @param battler
 */
void BattleController_EmitHideBattleStartPartyGauge(BattleSystem *battleSys, int battler);

/**
 * @brief Emits a message to show the party gauge when a Pokemon is sent in
 *
 * @param battleSys
 * @param battler
 */
void BattleController_EmitShowPartyGauge(BattleSystem *battleSys, int battler);

/**
 * @brief Emits a message to hide the party gauge after a Pokemon is sent in
 *
 * @param battleSys
 * @param battler
 */
void BattleController_EmitHidePartyGauge(BattleSystem *battleSys, int battler);

/**
 * @brief Emits a message to load the party gauge graphics
 *
 * @param battleSys
 */
void BattleController_EmitLoadPartyGaugeGraphics(BattleSystem *battleSys);

/**
 * @brief Emits a message to free the party gauge graphics
 *
 * @param battleSys
 */
void BattleController_EmitFreePartyGaugeGraphics(BattleSystem *battleSys);

/**
 * @brief Emits a message to increment the given record
 *
 * @param battleSys
 * @param battler
 * @param battlerType
 * @param record
 */
void BattleController_EmitIncrementRecord(BattleSystem *battleSys, int battler, int battlerType, int record);

/**
 * @brief Emits a message to print the wait (text) message when in a link battle
 *
 * @param battleSys
 * @param battelr
 */
void BattleController_EmitPrintLinkWaitMessage(BattleSystem *battleSys, int battler);

/**
 * @brief Emits a message to restore a move animation's sprite
 *
 * @param battleSys
 * @param battleCtx
 * @param battler
 */
void BattleController_EmitRestoreSprite(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

/**
 * @brief Emits a message to convert a sprite to an OAM
 *
 * @param battleSys
 * @param battler
 */
void BattleController_EmitSpriteToOAM(BattleSystem *battleSys, int battler);

/**
 * @brief Emits a message to convert an OAM to a sprite
 *
 * @param battleSys
 * @param battler
 */
void BattleController_EmitOAMToSprite(BattleSystem *battleSys, int battler);

/**
 * @brief Emits a message to print the results (text) message
 *
 * @param battleSys
 */
void BattleController_EmitResultMessage(BattleSystem *battleSys);

/**
 * @brief Emits a message to print the flee (text) message
 *
 * @param battleSys
 * @param battleCtx
 */
void BattleController_EmitEscapeMessage(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Emits a message to print the forfeir (text) message
 *
 * @param battleSys
 */
void BattleController_EmitForfeitMessage(BattleSystem *battleSys);

/**
 * @brief Emits a message to print the refresh a sprite
 *
 * @param battleSys
 * @param battleCtx
 * @param battler
 */
void BattleController_EmitRefreshSprite(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

/**
 * @brief Emits a message to print the play the hit sound effect for a second turn move
 *
 * @param battleSys
 * @param battleCtx
 * @param battler
 */
void BattleController_EmitPlayMoveHitSoundEffect(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

/**
 * @brief Emits a message to play a given background music
 *
 * @param battleSys
 * @param battler
 * @param bgmID
 */
void BattleController_EmitPlayMusic(BattleSystem *battleSys, int battler, int bgmID);

/**
 * @brief Emits a message to submit a battle result
 *
 * @param battleSys
 */
void BattleController_EmitSubmitResult(BattleSystem *battleSys);

/**
 * @brief Emits a message to clear the (text) message box
 *
 * @param battleSys
 */
void BattleController_EmitClearMessageBox(BattleSystem *battleSys);

/**
 * @brief Emits a message to clear the given command in the server queue in a multiplayer game
 *
 * @param battleSys
 * @param battler
 * @param command
 */
void BattleController_EmitClearCommand(BattleSystem *battleSys, int battler, int command);

/**
 * @brief Recieves a message in a link battle
 *
 * @param battleSys
 * @param data
 *
 * @return Whether or not the message was successfully recieved
 */
BOOL BattleController_RecvCommMessage(BattleSystem *battleSys, void *data);

/**
 * @brief Initializes MoveAnimation structs, output to the animation parameter
 *
 * @param battleSys
 * @param battleCtx
 * @param animation
 * @param param3
 * @param param4
 * @param attacker
 * @param defender
 * @param move
 */
void BattleController_SetMoveAnimation(BattleSystem *battleSys, BattleContext *battleCtx, MoveAnimation *animation, int animMode, int secondaryAnimID, int attacker, int defender, u16 move);

static inline void PartyGaugeData_Fill(BattleContext *battleCtx, PartyGaugeData *partyGauge, Party *party, int battler, int slot)
{
    for (int i = 0; i < Party_GetCurrentCount(party); i++) {
        Pokemon *mon = Party_GetPokemonBySlotIndex(party, battleCtx->partyOrder[battler][i]);
        int species = Pokemon_GetValue(mon, MON_DATA_SPECIES_OR_EGG, NULL);

        if (species && species != SPECIES_EGG) {
            if (Pokemon_GetValue(mon, MON_DATA_HP, NULL)) {
                if (Pokemon_GetValue(mon, MON_DATA_STATUS, NULL)) {
                    partyGauge->status[slot] = STOCK_STATUS_HAS_STATUS_CONDITION;
                } else {
                    partyGauge->status[slot] = STOCK_STATUS_MON_ALIVE;
                }
            } else {
                partyGauge->status[slot] = STOCK_STATUS_MON_FAINTED;
            }

            slot++;
        }
    }
}

void PartyGaugeData_New(BattleSystem *battleSys, BattleContext *battleCtx, PartyGaugeData *partyGauge, int command, int battler);
