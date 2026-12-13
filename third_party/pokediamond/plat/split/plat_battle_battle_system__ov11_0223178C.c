#include "battle/battle_system.h"

#include <nitro.h>
#include <string.h>

#include "constants/battle.h"
#include "constants/battle/backgrounds.h"
#include "constants/battle/battle_script.h"
#include "constants/game_options.h"
#include "constants/heap.h"
#include "constants/items.h"
#include "constants/rtc.h"
#include "generated/abilities.h"
#include "generated/species.h"
#include "generated/trainer_message_types.h"
#include "generated/trainer_score_events.h"

#include "struct_decls/battle_system.h"
#include "struct_defs/battle_system.h"
#include "struct_defs/battler_data.h"
#include "struct_defs/chatot_cry.h"
#include "struct_defs/trainer.h"

#include "battle/battle_context.h"
#include "battle/battle_display.h"
#include "battle/battle_lib.h"
#include "battle/battle_subscreen.h"
#include "battle/common.h"
#include "battle/healthbox.h"
#include "battle/party_gauge.h"
#include "battle/pokemon_sprite_data.h"
#include "battle/stop_recording_task_data.h"
#include "battle/terrain.h"
#include "battle_anim/battle_anim_system.h"

#include "bag.h"
#include "bg_window.h"
#include "easy_chat_sentence.h"
#include "enums.h"
#include "field_battle_data_transfer.h"
#include "flags.h"
#include "font.h"
#include "font_special_chars.h"
#include "game_options.h"
#include "game_records.h"
#include "heap.h"
#include "item.h"
#include "math_util.h"
#include "message.h"
#include "palette.h"
#include "party.h"
#include "pc_boxes.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_anim.h"
#include "pokemon_sprite.h"
#include "poketch.h"
#include "render_text.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_template.h"
#include "text.h"
#include "trainer_data.h"
#include "trainer_info.h"
#include "tv_segment.h"
#include "unk_0202F1D4.h"

void BattleMessage_CheckSide(BattleSystem *battleSys, BattleMessage *battleMsg);
void BattleMessage_FillFormatBuffers(BattleSystem *battleSys, BattleMessage *battleMsg);
void BattleMessage_Format(BattleSystem *battleSys, MessageLoader *msgLoader, BattleMessage *battleMsg);
BOOL BattleMessage_Callback(TextPrinterTemplate *unused, u16 soundCommand);
void BattleMessage_SetNickname(BattleSystem *battleSys, u32 idx, int nicknameTag);
void BattleMessage_SetMoveName(BattleSystem *battleSys, u32 idx, int moveID);
void BattleMessage_SetItemName(BattleSystem *battleSys, u32 idx, int itemID);
void BattleMessage_SetNumber(BattleSystem *battleSys, u32 idx, int num);
void BattleMessage_SetNumberDigits(BattleSystem *battleSys, u32 idx, int num, int digits);
void BattleMessage_SetTypeName(BattleSystem *battleSys, u32 idx, int type);
void BattleMessage_SetAbilityName(BattleSystem *battleSys, u32 idx, enum Ability ability);
void BattleMessage_StatName(BattleSystem *battleSys, u32 idx, int stat);
void BattleMessage_SetStatusName(BattleSystem *battleSys, u32 idx, int statis);
void BattleMessage_SetPokemonName(BattleSystem *battleSys, u32 idx, int monTag);
void BattleMessage_SetPoffinName(BattleSystem *battleSys, u32 idx, int poffin);
void BattleMessage_SetFlavorName(BattleSystem *battleSys, u32 idx, int flavor);
void BattleMessage_SetTrainerClassName(BattleSystem *battleSys, u32 idx, int battler);
void BattleMessage_SetTrainerName(BattleSystem *battleSys, u32 idx, int battler);
void BattleMessage_SetPCBoxName(BattleSystem *battleSys, u32 idx, int boxIdx);
static u8 BattleRecording_ReadByte(u8 *inputBuffer, u8 *byteOffset, u16 *byteCount);

BgConfig *BattleSystem_GetBgConfig(BattleSystem *battleSys);

Window *BattleSystem_GetWindow(BattleSystem *battleSys, int idx);

u32 BattleSystem_GetBattleType(BattleSystem *battleSys);

BattleContext *BattleSystem_GetBattleContext(BattleSystem *battleSys);

BattlerData *BattleSystem_GetBattlerData(BattleSystem *battleSys, int battler);

int BattleSystem_GetMaxBattlers(BattleSystem *battleSys);

Party *BattleSystem_GetParty(BattleSystem *battleSys, int battler);

int BattleSystem_GetPartyCount(BattleSystem *battleSys, int battler);

Pokemon *BattleSystem_GetPartyPokemon(BattleSystem *battleSys, int battler, int slot);

PokemonSpriteManager *BattleSystem_GetPokemonSpriteManager(BattleSystem *battleSys);

BattleAnimSystem *BattleSystem_GetBattleAnimSystem(BattleSystem *battleSys);

SpriteSystem *BattleSystem_GetSpriteSystem(BattleSystem *battleSys);

SpriteManager *BattleSystem_GetSpriteManager(BattleSystem *battleSys);

Terrain *BattleSystem_GetTerrainForSide(BattleSystem *battleSys, int side);

BattleSubscreen *BattleSystem_GetBattleSubscreen(BattleSystem *battleSys);

PartyGauge *BattleSystem_GetPartyGauge(BattleSystem *battleSys, enum PartyGaugeSide partyGaugeSide);

void BattleSystem_SetPartyGauge(BattleSystem *battleSys, enum PartyGaugeSide partyGaugeSide, PartyGauge *partyGauge);

FontSpecialCharsContext *BattleSystem_GetSpecialCharsHP(BattleSystem *battleSys);

FontSpecialCharsContext *BattleSystem_GetSpecialCharsLevel(BattleSystem *battleSys);

MessageLoader *BattleSystem_GetMessageLoader(BattleSystem *battleSys);

MessageLoader *BattleSystem_GetAttackMessageLoader(BattleSystem *battleSys);

PaletteData *BattleSystem_GetPaletteData(BattleSystem *battleSys);

Pokedex *BattleSystem_GetPokedex(BattleSystem *battleSys);

u8 *BattleSystem_GetServerMessage(BattleSystem *battleSys);

u8 *BattleSystem_GetClientMessage(BattleSystem *battleSys);

u16 *BattleSystem_GetServerReadIndex(BattleSystem *battleSys);

u16 *BattleSystem_GetServerWriteIndex(BattleSystem *battleSys);

u16 *BattleSystem_GetServerEndIndex(BattleSystem *battleSys);

u16 *BattleSystem_GetClientReadIndex(BattleSystem *battleSys);

u16 *BattleSystem_GetClientWriteIndex(BattleSystem *battleSys);

u16 *BattleSystem_GetClientEndIndex(BattleSystem *battleSys);

PokemonSpriteData *BattleSystem_GetPokemonSpriteData(BattleSystem *battleSys);

StringTemplate *BattleSystem_GetStringTemplate(BattleSystem *battleSys);

String *BattleSystem_GetMsgBuffer(BattleSystem *battleSys);

u16 Battler_GetTrainerID(BattleSystem *battleSys, int battler);

Trainer *BattleSystem_GetTrainer(BattleSystem *battleSys, int battler);

TrainerInfo *BattleSystem_GetTrainerInfo(BattleSystem *battleSys, int battler);

Bag *BattleSystem_GetBag(BattleSystem *battleSys);

BagCursor *BattleSystem_GetBagCursor(BattleSystem *battleSys);

u32 BattleSystem_GetTrainerGender(BattleSystem *battleSys, int battler);

int BattleSystem_GetBattlerOfType(BattleSystem *battleSys, int battlerType);

u8 BattleSystem_GetBattlerType(BattleSystem *battleSys, int battler);

u8 BattleSystem_GetBattlerSide(BattleSystem *battleSys, int battler);

PaletteAnimator *BattleSystem_GetPaletteAnimator(BattleSystem *battleSys);

PCBoxes *BattleSystem_GetPCBoxes(BattleSystem *battleSys);

enum BattleTerrain BattleSystem_GetTerrain(BattleSystem *battleSys);

enum BattleBackground BattleSystem_GetBackground(BattleSystem *battleSys);

int BattleSystem_GetMapHeader(BattleSystem *battleSys);

int BattleSystem_GetPartner(BattleSystem *battleSys, int battler);

int BattleSystem_GetEnemyInSlot(BattleSystem *battleSys, int attacker, int slot);

BOOL BattleSystem_UseBagItem(BattleSystem *battleSys, int battler, int partySlot, int moveSlot, int item);

u32 BattleSystem_GetBattleStatusMask(BattleSystem *battleSys);

enum TimeOfDay BattleSystem_GetTime(BattleSystem *battleSys);

int BattleSystem_GetBackgroundTimeOffset(BattleSystem *battleSys);


u16 Battle_FindEvolvingPartyMember(FieldBattleDTO *dto, int *outPartySlot, int *outEvoType);

u8 BattleSystem_IsInitialized(BattleSystem *battleSys);

u8 BattleSystem_GetSafariEscapeCount(BattleSystem *battleSys);

int BattleSystem_GetNumSafariBalls(BattleSystem *battleSys);

void BattleSystem_SetNumSafariBalls(BattleSystem *battleSys, int value);

Options *BattleSystem_GetOptions(BattleSystem *battleSys);

BOOL BattleSystem_AreAnimationsOn(BattleSystem *battleSys);

int BattleSystem_GetOptionsFrame(BattleSystem *battleSys);

u8 BattleSystem_GetTextSpeed(BattleSystem *battleSys);

int BattleSystem_GetBattleStyle(BattleSystem *battleSys);

PokemonAnimManager *BattleSystem_GetPokemonAnimManager(BattleSystem *battleSys);

ChatotCry *BattleSystem_GetChatotCry(BattleSystem *battleSys, int battler);

void BattleSystem_SetBurmyForm(BattleSystem *battleSys);

void BattleSystem_GetBattleParticipantMask(BattleSystem *battleSys, int battler, int partySlot);

void BattleSystem_EnqueuePokemonHistory(BattleSystem *battleSys, Pokemon *mon);

void BattleSystem_InitCaptureAttempt(BattleSystem *battleSys, Pokemon *mon);

void BattleSystem_BakeSpritesToBackground(BattleSystem *battleSys);

u8 *BattleSystem_GetBgTileSnapshot(BattleSystem *battleSys);

u16 *BattleSystem_GetBgPaletteSnapshot(BattleSystem *battleSys);

int BattleSystem_GetVisitedContestHall(BattleSystem *battleSys);

u16 *BattleSystem_GetSavedBgPalettes(BattleSystem *battleSys);

u16 *BattleSystem_GetSavedObjPalettes(BattleSystem *battleSys);

int BattleSystem_GetFieldWeather(BattleSystem *battleSys);

u8 BattleSystem_GetCatchingTutorialLowHP(BattleSystem *battleSys);

void BattleSystem_SetCatchingTutorialLowHP(BattleSystem *battleSys, u8 value);

int BattleSystem_GetMetBebe(BattleSystem *battleSys);

void BattleSystem_TryIncrementRecordValue(BattleSystem *battleSys, int id);

void BattleSystem_TryIncrementTrainerScoreCaughtSpecies(BattleSystem *battleSys);

void BattleSystem_SetCommandSelectionFlags(BattleSystem *battleSys, int flags);

void BattleSystem_SetUnread_2440(BattleSystem *battleSys, int param1);

WaitDial *BattleSystem_GetWaitDial(BattleSystem *battleSys);

void BattleSystem_SetWaitDial(BattleSystem *battleSys, WaitDial *waitDial);

PokemonSpriteData *BattleSystem_GetPokemonSpriteDataByIndex(BattleSystem *battleSys, int battler);

u8 *PokemonSpriteData_GetTiles(PokemonSpriteData *pokemonSpriteData, int idx);

void PokemonSpriteData_SetNarcID(PokemonSpriteData *pokemonSpriteData, int idx, int value);

void PokemonSpriteData_SetPalette(PokemonSpriteData *pokemonSpriteData, int idx, int value);

void PokemonSpriteData_SetYOffset(PokemonSpriteData *pokemonSpriteData, int idx, int value);

void BattleSystem_SetRenderMode(BattleSystem *battleSys, int renderMode);

void BattleSystem_SetLinkServerSenderStates(BattleSystem *battleSys, u8 *lssState);

void BattleSystem_SetLinkClientReceiverStates(BattleSystem *battleSys, u8 *lcrState);

void BattleSystem_SetLinkServerSenderState(BattleSystem *battleSys, u8 lssState);

void BattleSystem_SetLinkClientReceiverState(BattleSystem *battleSys, u8 lcrState);

void BattleSystem_SetCommandIsEndWait(BattleSystem *battleSys, u8 value);

void *BattleSystem_GetHealthBox(BattleSystem *battleSys, int battler);

void BattleSystem_CreateHealthboxes(BattleSystem *battleSys);

void BattleSystem_ShowHealthboxes(BattleSystem *battleSys);

void BattleSystem_HideHealthboxes(BattleSystem *battleSys);

void BattleSystem_DestroyHealthboxes(BattleSystem *battleSys);

u8 BattleSystem_GetResultMask(BattleSystem *battleSys);

void BattleSystem_SetResultMask(BattleSystem *battleSys, u8 value);

u8 BattleSystem_GetRedHPSoundFlag(BattleSystem *battleSys);

void BattleSystem_SetRedHPSoundFlag(BattleSystem *battleSys, u8 value);

u8 BattleSystem_GetRedHPSoundEffectDelay(BattleSystem *battleSys);

void BattleSystem_SetRedHPSoundEffectDelay(BattleSystem *battleSys, u8 value);

void BattleSystem_SetCaughtBattlerIndex(BattleSystem *battleSys, int value);

u16 BattleSystem_RandNext(BattleSystem *battleSys);

u32 BattleSystem_GetSeedDTO(BattleSystem *battleSys);

void BattleSystem_SetSeedDTO(BattleSystem *battleSys, u32 value);

void BattleSystem_Record(BattleSystem *battleSys, int battler, u8 action);

BOOL BattleSystem_ReadNextRecordedInput(BattleSystem *battleSys, int battler, u8 *outInput);

u8 BattleSystem_CollectNewRecordedInputs(BattleSystem *battleSys, u8 *outBuffer);

void BattleSystem_ReceiveRecordedInputs(BattleSystem *battleSys, u16 byteCount, u8 *inputBuffer);

u8 BattleRecording_ReadByte(u8 *inputBuffer, u8 *byteOffset, u16 *byteCount);

u16 BattleSystem_GetNetworkID(BattleSystem *battleSys);

int BattleSystem_GetLinkPlayerPositionForBattler(BattleSystem *battleSys, u16 battler);

u16 BattleSystem_GetTrainerItem(BattleSystem *battleSys, int battler, int itemIdx);

u32 BattleSystem_GetRecordingStopped(BattleSystem *battleSys);

void BattleSystem_SetStopRecording(BattleSystem *battleSys, int flag);

BOOL BattleSystem_IsPlaybackActive(BattleSystem *battleSys);

void BattleSystem_ShowStopPlaybackButton(BattleSystem *battleSys);

u8 BattleSystem_GetRecordedChatter(BattleSystem *battleSys, int battler);

void BattleSystem_SetBattlersByType(BattleSystem *battleSys, u8 *battlersByType);

void BattleSystem_SetBattlerTypes(BattleSystem *battleSys, u8 *battlerTypes);

void BattleSystem_PopulateMonSprites(BattleSystem *battleSys, PokemonSprite **monSprites);

void BattleSystem_SetHealthboxPriority(BattleSystem *battleSys, int priority);

u32 BattleSystem_CalcMoneyPenalty(Party *party, TrainerInfo *trainerInfo);

void BattleSystem_DexFlagSeen(BattleSystem *battleSys, int battler);

void BattleSystem_DexFlagCaught(BattleSystem *battleSys, int battler);

BOOL BattleSystem_HasCaughtSpecies(BattleSystem *battleSys, int species);

void Battle_SetDefaultBlend(void);

u8 BattleMessage_PrintTrainerMessage(BattleSystem *battleSys, int trainerID, int battler, enum TrainerMessageType msgType, int renderDelay);

u8 BattleMessage_Print(BattleSystem *battleSys, MessageLoader *msgLoader, BattleMessage *battleMsg, int renderDelay)
{
    Window *textWindow = BattleSystem_GetWindow(battleSys, 0);

    BattleMessage_CheckSide(battleSys, battleMsg);
    BattleMessage_FillFormatBuffers(battleSys, battleMsg);
    BattleMessage_Format(battleSys, msgLoader, battleMsg);

    Window_FillTilemap(textWindow, 0xFF);

    return Text_AddPrinterWithParams(textWindow, FONT_MESSAGE, battleSys->msgBuffer, 0, 0, renderDelay, BattleMessage_Callback);
}

u8 BattleMessage_PrintToWindow(BattleSystem *battleSys, Window *window, MessageLoader *msgLoader, BattleMessage *battleMsg, int xOffset, int yOffset, int flags, int alignWidth, int renderDelay)
{
    int xAdjust;

    BattleMessage_CheckSide(battleSys, battleMsg);
    BattleMessage_FillFormatBuffers(battleSys, battleMsg);
    BattleMessage_Format(battleSys, msgLoader, battleMsg);

    if (flags & 0x1) {
        Window_FillTilemap(window, 0xFF);
    }

    if (flags & 0x2) {
        xAdjust = alignWidth - Font_CalcStringWidth(FONT_SYSTEM, battleSys->msgBuffer, 0);
    } else {
        xAdjust = 0;
    }

    return Text_AddPrinterWithParams(window, FONT_SYSTEM, battleSys->msgBuffer, xOffset + xAdjust, yOffset, renderDelay, BattleMessage_Callback);
}

/**
 * @brief Check what side of the battle the incoming message applies to, and update
 * the message's bank ID as appropriate.
 *
 * This routine is responsible for shifting the message ID for messages that have
 * separate entries for the player, an enemy trainer, and a wild Pokemon.
 *
 * @param battleSys
 * @param battleMsg
 */
void BattleMessage_CheckSide(BattleSystem *battleSys, BattleMessage *battleMsg)
{
    u32 battleType = BattleSystem_GetBattleType(battleSys);

    if (battleMsg->tags & TAG_GLOBAL_MESSAGE) {
        return;
    }

    if (battleMsg->tags & TAG_SIDE_LOCAL_MESSAGE) {
        if (BattleSystem_GetBattlerSide(battleSys, battleMsg->battler)) {
            battleMsg->id++;
        }

        return;
    }

    switch (battleMsg->tags & BATTLE_MESSAGE_TAGS) {
    case TAG_NONE:
    case TAG_MOVE:
    case TAG_STAT:
    case TAG_ITEM:
    case TAG_NUMBER:
    case TAG_NUMBERS:
    case TAG_TRNAME:
    case TAG_MOVE_MOVE:
    case TAG_ITEM_MOVE:
    case TAG_NUMBER_NUMBER:
    case TAG_TRNAME_TRNAME:
    case TAG_TRNAME_NICKNAME:
    case TAG_TRNAME_ITEM:
    case TAG_TRNAME_NUM:
    case TAG_TRCLASS_TRNAME:
    case TAG_TRNAME_NICKNAME_NICKNAME:
    case TAG_TRCLASS_TRNAME_NICKNAME:
    case TAG_TRCLASS_TRNAME_ITEM:
    case TAG_TRNAME_NICKNAME_TRNAME_NICKNAME:
    case TAG_TRCLASS_TRNAME_NICKNAME_NICKNAME:
    case TAG_TRCLASS_TRNAME_NICKNAME_TRNAME:
    case TAG_TRCLASS_TRNAME_TRCLASS_TRNAME:
    case TAG_TRCLASS_TRNAME_NICKNAME_TRCLASS_TRNAME_NICKNAME:
        break;

    case TAG_NONE_SIDE_CONSCIOUS:
        if (BattleSystem_GetBattlerSide(battleSys, battleMsg->params[0] & 0xFF)) {
            battleMsg->id++;
        }
        break;

    case TAG_NICKNAME:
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
    case TAG_NICKNAME_MOVE_MOVE:
    case TAG_NICKNAME_MOVE_NUMBER:
    case TAG_NICKNAME_ABILITY_MOVE:
    case TAG_NICKNAME_ABILITY_ITEM:
    case TAG_NICKNAME_ABILITY_STAT:
    case TAG_NICKNAME_ABILITY_TYPE:
    case TAG_NICKNAME_ABILITY_STATUS:
    case TAG_NICKNAME_ABILITY_NUMBER:
    case TAG_NICKNAME_ITEM_MOVE:
    case TAG_NICKNAME_ITEM_STAT:
    case TAG_NICKNAME_ITEM_STATUS:
    case TAG_NICKNAME_BOX_BOX:
        if (BattleSystem_GetBattlerSide(battleSys, battleMsg->params[0] & 0xFF)) {
            battleMsg->id++;

            if (battleType & BATTLE_TYPE_TRAINER) {
                battleMsg->id++;
            }
        }
        break;

    case TAG_MOVE_SIDE:
        if (BattleSystem_GetBattlerSide(battleSys, battleMsg->params[1] & 0xFF)) {
            battleMsg->id++;
        }
        break;

    case TAG_MOVE_NICKNAME:
    case TAG_ABILITY_NICKNAME:
    case TAG_ITEM_NICKNAME_FLAVOR:
        if (BattleSystem_GetBattlerSide(battleSys, battleMsg->params[1] & 0xFF)) {
            battleMsg->id++;

            if (battleType & BATTLE_TYPE_TRAINER) {
                battleMsg->id++;
            }
        }
        break;

    case TAG_NICKNAME_NICKNAME:
    case TAG_NICKNAME_NICKNAME_MOVE:
    case TAG_NICKNAME_NICKNAME_ABILITY:
    case TAG_NICKNAME_NICKNAME_ITEM:
        if (BattleSystem_GetBattlerSide(battleSys, battleMsg->params[0] & 0xFF)) {
            battleMsg->id += 3;

            if (battleType & BATTLE_TYPE_TRAINER) {
                battleMsg->id += 2;
            }

            if (BattleSystem_GetBattlerSide(battleSys, battleMsg->params[1] & 0xFF)) {
                battleMsg->id++;
            }
        } else if (BattleSystem_GetBattlerSide(battleSys, battleMsg->params[1] & 0xFF)) {
            battleMsg->id++;

            if (battleType & BATTLE_TYPE_TRAINER) {
                battleMsg->id++;
            }
        }
        break;

    case TAG_NICKNAME_ABILITY_NICKNAME:
    case TAG_NICKNAME_ITEM_NICKNAME:
    case TAG_NICKNAME_ABILITY_NICKNAME_MOVE:
    case TAG_NICKNAME_ABILITY_NICKNAME_ABILITY:
    case TAG_NICKNAME_ABILITY_NICKNAME_STAT:
    case TAG_NICKNAME_ITEM_NICKNAME_ITEM:
        if (BattleSystem_GetBattlerSide(battleSys, battleMsg->params[0] & 0xFF)) {
            battleMsg->id += 3;

            if (battleType & BATTLE_TYPE_TRAINER) {
                battleMsg->id += 2;
            }

            if (BattleSystem_GetBattlerSide(battleSys, battleMsg->params[2] & 0xFF)) {
                battleMsg->id++;
            }
        } else if (BattleSystem_GetBattlerSide(battleSys, battleMsg->params[2] & 0xFF)) {
            battleMsg->id++;

            if (battleType & BATTLE_TYPE_TRAINER) {
                battleMsg->id++;
            }
        }
        break;

    default:
        GF_ASSERT(FALSE);
        break;
    }
}

/**
 * @brief Fill formatting buffers with data from the battle message parameters, according
 * to the message's tag.
 *
 * @param battleSys
 * @param battleMsg
 */
void BattleMessage_FillFormatBuffers(BattleSystem *battleSys, BattleMessage *battleMsg)
{
    switch (battleMsg->tags & BATTLE_MESSAGE_TAGS) {
    case TAG_NONE:
    case TAG_NONE_SIDE_CONSCIOUS:
        break;

    case TAG_NICKNAME:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        break;

    case TAG_MOVE:
    case TAG_MOVE_SIDE:
        BattleMessage_SetMoveName(battleSys, 0, battleMsg->params[0]);
        break;

    case TAG_STAT:
        BattleMessage_StatName(battleSys, 0, battleMsg->params[0]);
        break;

    case TAG_ITEM:
        BattleMessage_SetItemName(battleSys, 0, battleMsg->params[0]);
        break;

    case TAG_NUMBER:
        BattleMessage_SetNumber(battleSys, 0, battleMsg->params[0]);
        break;

    case TAG_NUMBERS:
        BattleMessage_SetNumberDigits(battleSys, 0, battleMsg->params[0], battleMsg->digits);
        break;

    case TAG_TRNAME:
        BattleMessage_SetTrainerName(battleSys, 0, battleMsg->params[0]);
        break;

    case TAG_NICKNAME_NICKNAME:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetNickname(battleSys, 1, battleMsg->params[1]);
        break;

    case TAG_NICKNAME_MOVE:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetMoveName(battleSys, 1, battleMsg->params[1]);
        break;

    case TAG_NICKNAME_ABILITY:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetAbilityName(battleSys, 1, battleMsg->params[1]);
        break;

    case TAG_NICKNAME_STAT:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_StatName(battleSys, 1, battleMsg->params[1]);
        break;

    case TAG_NICKNAME_TYPE:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetTypeName(battleSys, 1, battleMsg->params[1]);
        break;

    case TAG_NICKNAME_POKE:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetPokemonName(battleSys, 1, battleMsg->params[1]);
        break;

    case TAG_NICKNAME_ITEM:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetItemName(battleSys, 1, battleMsg->params[1]);
        break;

    case TAG_NICKNAME_POFFIN:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetPoffinName(battleSys, 1, battleMsg->params[1]);
        break;

    case TAG_NICKNAME_NUM:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetNumber(battleSys, 1, battleMsg->params[1]);
        break;

    case TAG_NICKNAME_TRNAME:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetTrainerName(battleSys, 1, battleMsg->params[1]);
        break;

    case TAG_NICKNAME_BOX:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetPCBoxName(battleSys, 1, battleMsg->params[1]);
        break;

    case TAG_MOVE_NICKNAME:
        BattleMessage_SetMoveName(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetNickname(battleSys, 1, battleMsg->params[1]);
        break;

    case TAG_MOVE_MOVE:
        BattleMessage_SetMoveName(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetMoveName(battleSys, 1, battleMsg->params[1]);
        break;

    case TAG_ABILITY_NICKNAME:
        BattleMessage_SetAbilityName(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetNickname(battleSys, 1, battleMsg->params[1]);
        break;

    case TAG_ITEM_MOVE:
        BattleMessage_SetItemName(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetMoveName(battleSys, 1, battleMsg->params[1]);
        break;

    case TAG_NUMBER_NUMBER:
        BattleMessage_SetNumber(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetNumber(battleSys, 1, battleMsg->params[1]);
        break;

    case TAG_TRNAME_TRNAME:
        BattleMessage_SetTrainerName(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetTrainerName(battleSys, 1, battleMsg->params[1]);
        break;

    case TAG_TRNAME_NICKNAME:
        BattleMessage_SetTrainerName(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetNickname(battleSys, 1, battleMsg->params[1]);
        break;

    case TAG_TRNAME_ITEM:
        BattleMessage_SetTrainerName(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetItemName(battleSys, 1, battleMsg->params[1]);
        break;

    case TAG_TRNAME_NUM:
        BattleMessage_SetTrainerName(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetNumber(battleSys, 1, battleMsg->params[1]);
        break;

    case TAG_TRCLASS_TRNAME:
        BattleMessage_SetTrainerClassName(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetTrainerName(battleSys, 1, battleMsg->params[1]);
        break;

    case TAG_NICKNAME_NICKNAME_MOVE:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetNickname(battleSys, 1, battleMsg->params[1]);
        BattleMessage_SetMoveName(battleSys, 2, battleMsg->params[2]);
        break;

    case TAG_NICKNAME_NICKNAME_ABILITY:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetNickname(battleSys, 1, battleMsg->params[1]);
        BattleMessage_SetAbilityName(battleSys, 2, battleMsg->params[2]);
        break;

    case TAG_NICKNAME_NICKNAME_ITEM:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetNickname(battleSys, 1, battleMsg->params[1]);
        BattleMessage_SetItemName(battleSys, 2, battleMsg->params[2]);
        break;

    case TAG_NICKNAME_MOVE_MOVE:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetMoveName(battleSys, 1, battleMsg->params[1]);
        BattleMessage_SetMoveName(battleSys, 2, battleMsg->params[2]);
        break;

    case TAG_NICKNAME_MOVE_NUMBER:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetMoveName(battleSys, 1, battleMsg->params[1]);
        BattleMessage_SetNumber(battleSys, 2, battleMsg->params[2]);
        break;

    case TAG_NICKNAME_ABILITY_NICKNAME:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetAbilityName(battleSys, 1, battleMsg->params[1]);
        BattleMessage_SetNickname(battleSys, 2, battleMsg->params[2]);
        break;

    case TAG_NICKNAME_ABILITY_MOVE:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetAbilityName(battleSys, 1, battleMsg->params[1]);
        BattleMessage_SetMoveName(battleSys, 2, battleMsg->params[2]);
        break;

    case TAG_NICKNAME_ABILITY_ITEM:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetAbilityName(battleSys, 1, battleMsg->params[1]);
        BattleMessage_SetItemName(battleSys, 2, battleMsg->params[2]);
        break;

    case TAG_NICKNAME_ABILITY_STAT:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetAbilityName(battleSys, 1, battleMsg->params[1]);
        BattleMessage_StatName(battleSys, 2, battleMsg->params[2]);
        break;

    case TAG_NICKNAME_ABILITY_TYPE:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetAbilityName(battleSys, 1, battleMsg->params[1]);
        BattleMessage_SetTypeName(battleSys, 2, battleMsg->params[2]);
        break;

    case TAG_NICKNAME_ABILITY_STATUS:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetAbilityName(battleSys, 1, battleMsg->params[1]);
        BattleMessage_SetStatusName(battleSys, 2, battleMsg->params[2]);
        break;

    case TAG_NICKNAME_ABILITY_NUMBER:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetAbilityName(battleSys, 1, battleMsg->params[1]);
        BattleMessage_SetNumber(battleSys, 2, battleMsg->params[2]);
        break;

    case TAG_NICKNAME_ITEM_NICKNAME:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetItemName(battleSys, 1, battleMsg->params[1]);
        BattleMessage_SetNickname(battleSys, 2, battleMsg->params[2]);
        break;

    case TAG_NICKNAME_ITEM_MOVE:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetItemName(battleSys, 1, battleMsg->params[1]);
        BattleMessage_SetMoveName(battleSys, 2, battleMsg->params[2]);
        break;

    case TAG_NICKNAME_ITEM_STAT:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetItemName(battleSys, 1, battleMsg->params[1]);
        BattleMessage_StatName(battleSys, 2, battleMsg->params[2]);
        break;

    case TAG_NICKNAME_ITEM_STATUS:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetItemName(battleSys, 1, battleMsg->params[1]);
        BattleMessage_SetStatusName(battleSys, 2, battleMsg->params[2]);
        break;

    case TAG_NICKNAME_BOX_BOX:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetPCBoxName(battleSys, 1, battleMsg->params[1]);
        BattleMessage_SetPCBoxName(battleSys, 2, battleMsg->params[2]);
        break;

    case TAG_ITEM_NICKNAME_FLAVOR:
        BattleMessage_SetItemName(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetNickname(battleSys, 1, battleMsg->params[1]);
        BattleMessage_SetFlavorName(battleSys, 2, battleMsg->params[2]);
        break;

    case TAG_TRNAME_NICKNAME_NICKNAME:
        BattleMessage_SetTrainerName(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetNickname(battleSys, 1, battleMsg->params[1]);
        BattleMessage_SetNickname(battleSys, 2, battleMsg->params[2]);
        break;

    case TAG_TRCLASS_TRNAME_NICKNAME:
        BattleMessage_SetTrainerClassName(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetTrainerName(battleSys, 1, battleMsg->params[1]);
        BattleMessage_SetNickname(battleSys, 2, battleMsg->params[2]);
        break;

    case TAG_TRCLASS_TRNAME_ITEM:
        BattleMessage_SetTrainerClassName(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetTrainerName(battleSys, 1, battleMsg->params[1]);
        BattleMessage_SetItemName(battleSys, 2, battleMsg->params[2]);
        break;

    case TAG_NICKNAME_ABILITY_NICKNAME_MOVE:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetAbilityName(battleSys, 1, battleMsg->params[1]);
        BattleMessage_SetNickname(battleSys, 2, battleMsg->params[2]);
        BattleMessage_SetMoveName(battleSys, 3, battleMsg->params[3]);
        break;

    case TAG_NICKNAME_ABILITY_NICKNAME_ABILITY:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetAbilityName(battleSys, 1, battleMsg->params[1]);
        BattleMessage_SetNickname(battleSys, 2, battleMsg->params[2]);
        BattleMessage_SetAbilityName(battleSys, 3, battleMsg->params[3]);
        break;

    case TAG_NICKNAME_ABILITY_NICKNAME_STAT:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetAbilityName(battleSys, 1, battleMsg->params[1]);
        BattleMessage_SetNickname(battleSys, 2, battleMsg->params[2]);
        BattleMessage_StatName(battleSys, 3, battleMsg->params[3]);
        break;

    case TAG_NICKNAME_ITEM_NICKNAME_ITEM:
        BattleMessage_SetNickname(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetItemName(battleSys, 1, battleMsg->params[1]);
        BattleMessage_SetNickname(battleSys, 2, battleMsg->params[2]);
        BattleMessage_SetItemName(battleSys, 3, battleMsg->params[3]);
        break;

    case TAG_TRNAME_NICKNAME_TRNAME_NICKNAME:
        BattleMessage_SetTrainerName(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetNickname(battleSys, 1, battleMsg->params[1]);
        BattleMessage_SetTrainerName(battleSys, 2, battleMsg->params[2]);
        BattleMessage_SetNickname(battleSys, 3, battleMsg->params[3]);
        break;

    case TAG_TRCLASS_TRNAME_NICKNAME_NICKNAME:
        BattleMessage_SetTrainerClassName(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetTrainerName(battleSys, 1, battleMsg->params[1]);
        BattleMessage_SetNickname(battleSys, 2, battleMsg->params[2]);
        BattleMessage_SetNickname(battleSys, 3, battleMsg->params[3]);
        break;

    case TAG_TRCLASS_TRNAME_NICKNAME_TRNAME:
        BattleMessage_SetTrainerClassName(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetTrainerName(battleSys, 1, battleMsg->params[1]);
        BattleMessage_SetNickname(battleSys, 2, battleMsg->params[2]);
        BattleMessage_SetTrainerName(battleSys, 3, battleMsg->params[3]);
        break;

    case TAG_TRCLASS_TRNAME_TRCLASS_TRNAME:
        BattleMessage_SetTrainerClassName(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetTrainerName(battleSys, 1, battleMsg->params[1]);
        BattleMessage_SetTrainerClassName(battleSys, 2, battleMsg->params[2]);
        BattleMessage_SetTrainerName(battleSys, 3, battleMsg->params[3]);
        break;

    case TAG_TRCLASS_TRNAME_NICKNAME_TRCLASS_TRNAME_NICKNAME:
        BattleMessage_SetTrainerClassName(battleSys, 0, battleMsg->params[0]);
        BattleMessage_SetTrainerName(battleSys, 1, battleMsg->params[1]);
        BattleMessage_SetNickname(battleSys, 2, battleMsg->params[2]);
        BattleMessage_SetTrainerClassName(battleSys, 3, battleMsg->params[3]);
        BattleMessage_SetTrainerName(battleSys, 4, battleMsg->params[4]);
        BattleMessage_SetNickname(battleSys, 5, battleMsg->params[5]);
        break;

    default:
        GF_ASSERT(FALSE);
        break;
    }
}

void BattleMessage_SetNickname(BattleSystem *battleSys, u32 idx, int nicknameTag)
{
    Pokemon *mon = BattleSystem_GetPartyPokemon(battleSys, nicknameTag & 0xFF, (nicknameTag & 0xFF00) >> 8);
    StringTemplate_SetNickname(battleSys->strFormatter, idx, &mon->box);
}

void BattleMessage_SetMoveName(BattleSystem *battleSys, u32 idx, int moveID)
{
    StringTemplate_SetMoveName(battleSys->strFormatter, idx, moveID);
}

void BattleMessage_SetItemName(BattleSystem *battleSys, u32 idx, int itemID)
{
    StringTemplate_SetItemName(battleSys->strFormatter, idx, itemID);
}

void BattleMessage_SetNumber(BattleSystem *battleSys, u32 idx, int num)
{
    StringTemplate_SetNumber(battleSys->strFormatter, idx, num, 5, PADDING_MODE_NONE, CHARSET_MODE_EN);
}

void BattleMessage_SetNumberDigits(BattleSystem *battleSys, u32 idx, int num, int digits)
{
    if (digits) {
        StringTemplate_SetNumber(battleSys->strFormatter, idx, num, digits, PADDING_MODE_SPACES, CHARSET_MODE_EN);
    } else {
        StringTemplate_SetNumber(battleSys->strFormatter, idx, num, 5, PADDING_MODE_SPACES, CHARSET_MODE_EN);
    }
}

void BattleMessage_SetTypeName(BattleSystem *battleSys, u32 idx, int type)
{
    StringTemplate_SetPokemonTypeName(battleSys->strFormatter, idx, type);
}

void BattleMessage_SetAbilityName(BattleSystem *battleSys, u32 idx, enum Ability ability)
{
    StringTemplate_SetAbilityName(battleSys->strFormatter, idx, ability);
}

void BattleMessage_StatName(BattleSystem *battleSys, u32 idx, int stat)
{
    StringTemplate_SetPokemonStatName(battleSys->strFormatter, idx, stat);
}

void BattleMessage_SetStatusName(BattleSystem *battleSys, u32 idx, int status)
{
    StringTemplate_SetStatusConditionName(battleSys->strFormatter, idx, status);
}

void BattleMessage_SetPokemonName(BattleSystem *battleSys, u32 idx, int monTag)
{
    Pokemon *mon = BattleSystem_GetPartyPokemon(battleSys, monTag & 0xFF, (monTag & 0xFF00) >> 8);
    StringTemplate_SetSpeciesName(battleSys->strFormatter, idx, &mon->box);
}

void BattleMessage_SetPoffinName(BattleSystem *battleSys, u32 idx, int poffin)
{
    return;
}

void BattleMessage_SetFlavorName(BattleSystem *battleSys, u32 idx, int flavor)
{
    StringTemplate_SetFlavorName(battleSys->strFormatter, idx, flavor);
}

void BattleMessage_SetTrainerClassName(BattleSystem *battleSys, u32 idx, int battler)
{
    Trainer *trainer = BattleSystem_GetTrainer(battleSys, battler);
    StringTemplate_SetTrainerClassNameBattle(battleSys->strFormatter, idx, trainer);
}

void BattleMessage_SetTrainerName(BattleSystem *battleSys, u32 idx, int battler)
{
    Trainer *trainer = BattleSystem_GetTrainer(battleSys, battler);
    StringTemplate_SetTrainerNameBattle(battleSys->strFormatter, idx, trainer);
}

void BattleMessage_SetPCBoxName(BattleSystem *battleSys, u32 idx, int boxIdx)
{
    StringTemplate_SetPCBoxName(battleSys->strFormatter, idx, battleSys->pcBoxes, boxIdx);
}

/**
 * @brief Load the requested message and format it into a string to be printed to the screen.
 *
 * @param battleSys
 * @param msgLoader
 * @param battleMsg
 */
void BattleMessage_Format(BattleSystem *battleSys, MessageLoader *msgLoader, BattleMessage *battleMsg)
{
    String *string = MessageLoader_GetNewString(msgLoader, battleMsg->id);
    StringTemplate_Format(battleSys->strFormatter, battleSys->msgBuffer, string);
    String_Free(string);
}

BOOL BattleMessage_Callback(TextPrinterTemplate *unused, u16 soundCommand)
{
    BOOL result = FALSE;

    switch (soundCommand) {
    case 1:
        result = Sound_IsAnyEffectPlaying();
        break;
    case 2:
        result = Sound_IsBGMPausedByFanfare();
        break;
    case 3:
        Sound_PlayFanfare(SEQ_FANFA5_sseq);
        break;
    case 4:
        Sound_PlayEffect(SEQ_SE_DP_KON_sseq);
        break;
    case 5:
        Sound_PlayFanfare(SEQ_FANFA1_sseq);
        break;
    default:
        break;
    }

    return result;
}
