#include "pch/global_pch.h"

#define BattleSystem_GetMapHeader ov11_022302B0
#define BattleSystem_GetPartner ov11_022302BC
#define FlagIndex MaskOfFlagNo
#define Item_LoadParam GetItemAttr
#define Pokemon_GetValue GetMonData
#define Pokemon_IncreaseValue AddMonData
#define Pokemon_SetValue SetMonData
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
#include "../notwin/battle_lib_dp.h"
#include "../notwin/pokemon_data_dp.h"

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

u8 BattleMessage_Print(BattleSystem *battleSys, MessageLoader *msgLoader, BattleMessage *battleMsg, int renderDelay);

u8 BattleMessage_PrintToWindow(BattleSystem *battleSys, Window *window, MessageLoader *msgLoader, BattleMessage *battleMsg, int xOffset, int yOffset, int flags, int alignWidth, int renderDelay);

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
void BattleMessage_CheckSide(BattleSystem *battleSys, BattleMessage *battleMsg);

/**
 * @brief Fill formatting buffers with data from the battle message parameters, according
 * to the message's tag.
 *
 * @param battleSys
 * @param battleMsg
 */
void BattleMessage_FillFormatBuffers(BattleSystem *battleSys, BattleMessage *battleMsg);

void BattleMessage_SetNickname(BattleSystem *battleSys, u32 idx, int nicknameTag);

void BattleMessage_SetMoveName(BattleSystem *battleSys, u32 idx, int moveID);

void BattleMessage_SetItemName(BattleSystem *battleSys, u32 idx, int itemID);

void BattleMessage_SetNumber(BattleSystem *battleSys, u32 idx, int num);

void BattleMessage_SetNumberDigits(BattleSystem *battleSys, u32 idx, int num, int digits);

void BattleMessage_SetTypeName(BattleSystem *battleSys, u32 idx, int type);

void BattleMessage_SetAbilityName(BattleSystem *battleSys, u32 idx, enum Ability ability);

void BattleMessage_StatName(BattleSystem *battleSys, u32 idx, int stat);

void BattleMessage_SetStatusName(BattleSystem *battleSys, u32 idx, int status);

void BattleMessage_SetPokemonName(BattleSystem *battleSys, u32 idx, int monTag);

void BattleMessage_SetPoffinName(BattleSystem *battleSys, u32 idx, int poffin);

void BattleMessage_SetFlavorName(BattleSystem *battleSys, u32 idx, int flavor);

void BattleMessage_SetTrainerClassName(BattleSystem *battleSys, u32 idx, int battler);

void BattleMessage_SetTrainerName(BattleSystem *battleSys, u32 idx, int battler);

void BattleMessage_SetPCBoxName(BattleSystem *battleSys, u32 idx, int boxIdx);

/**
 * @brief Load the requested message and format it into a string to be printed to the screen.
 *
 * @param battleSys
 * @param msgLoader
 * @param battleMsg
 */
void BattleMessage_Format(BattleSystem *battleSys, MessageLoader *msgLoader, BattleMessage *battleMsg);

BOOL BattleMessage_Callback(TextPrinterTemplate *unused, u16 soundCommand);

BOOL BattleSystem_UseBagItem(BattleSystem *battleSys, int battler, int partySlot, int moveSlot, int item)
{
    // must maintain this order of declarations to match
    BattleContext *battleCtx = battleSys->battleCtx;
    Pokemon *mon;
    BOOL result = FALSE;
    int param;
    int selectedSlot = BattleContext_Get(battleSys, battleCtx, BATTLECTX_SELECTED_PARTY_SLOT, battler);

    int targetSlot;
    if (BattleSystem_GetBattleType(battleSys) == BATTLE_TYPE_TRAINER_DOUBLES
        || ((BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_TAG)
            && (BattleSystem_GetBattlerType(battleSys, battler) & BATTLER_THEM) == FALSE)) {
        targetSlot = BattleContext_Get(battleSys, battleCtx, BATTLECTX_SELECTED_PARTY_SLOT, BattleSystem_GetPartner(battleSys, battler));
        if (targetSlot == partySlot) {
            battler = BattleSystem_GetPartner(battleSys, battler);
        }
    } else {
        targetSlot = selectedSlot;
    }

    mon = BattleSystem_GetPartyPokemon(battleSys, battler, partySlot);
    int friendship = 0;

    if (Item_LoadParam(item, ITEM_PARAM_HEAL_SLEEP, HEAP_ID_BATTLE)) {
        param = Pokemon_GetValue(mon, MON_DATA_STATUS_DP, NULL);
        if (param & MON_CONDITION_SLEEP) {
            param &= ~MON_CONDITION_SLEEP;
            Pokemon_SetValue(mon, MON_DATA_STATUS_DP, &param);

            if (selectedSlot == partySlot || targetSlot == partySlot) {
                param = BattleMon_Get(battleCtx, battler, BATTLEMON_STATUS, NULL);
                param &= ~MON_CONDITION_SLEEP;
                BattleMon_Set(battleCtx, battler, BATTLEMON_STATUS, &param);

                param = BattleMon_Get(battleCtx, battler, BATTLEMON_VOLATILE_STATUS, NULL);
                param &= ~VOLATILE_CONDITION_NIGHTMARE;
                BattleMon_Set(battleCtx, battler, BATTLEMON_VOLATILE_STATUS, &param);
            }

            result = TRUE;
        }
    }

    if (Item_LoadParam(item, ITEM_PARAM_HEAL_POISON, HEAP_ID_BATTLE)) {
        param = Pokemon_GetValue(mon, MON_DATA_STATUS_DP, NULL);
        if (param & MON_CONDITION_ANY_POISON) {
            param &= ~MON_CONDITION_ANY_POISON;
            Pokemon_SetValue(mon, MON_DATA_STATUS_DP, &param);

            if (selectedSlot == partySlot || targetSlot == partySlot) {
                param = BattleMon_Get(battleCtx, battler, BATTLEMON_STATUS, NULL);
                param &= ~MON_CONDITION_ANY_POISON;
                BattleMon_Set(battleCtx, battler, BATTLEMON_STATUS, &param);
            }

            result = TRUE;
        }
    }

    if (Item_LoadParam(item, ITEM_PARAM_HEAL_BURN, HEAP_ID_BATTLE)) {
        param = Pokemon_GetValue(mon, MON_DATA_STATUS_DP, NULL);
        if (param & MON_CONDITION_BURN) {
            param &= ~MON_CONDITION_BURN;
            Pokemon_SetValue(mon, MON_DATA_STATUS_DP, &param);

            if (selectedSlot == partySlot || targetSlot == partySlot) {
                param = BattleMon_Get(battleCtx, battler, BATTLEMON_STATUS, NULL);
                param &= ~MON_CONDITION_BURN;
                BattleMon_Set(battleCtx, battler, BATTLEMON_STATUS, &param);
            }

            result = TRUE;
        }
    }

    if (Item_LoadParam(item, ITEM_PARAM_HEAL_FREEZE, HEAP_ID_BATTLE)) {
        param = Pokemon_GetValue(mon, MON_DATA_STATUS_DP, NULL);
        if (param & MON_CONDITION_FREEZE) {
            param &= ~MON_CONDITION_FREEZE;
            Pokemon_SetValue(mon, MON_DATA_STATUS_DP, &param);

            if (selectedSlot == partySlot || targetSlot == partySlot) {
                param = BattleMon_Get(battleCtx, battler, BATTLEMON_STATUS, NULL);
                param &= ~MON_CONDITION_FREEZE;
                BattleMon_Set(battleCtx, battler, BATTLEMON_STATUS, &param);
            }

            result = TRUE;
        }
    }

    if (Item_LoadParam(item, ITEM_PARAM_HEAL_PARALYSIS, HEAP_ID_BATTLE)) {
        param = Pokemon_GetValue(mon, MON_DATA_STATUS_DP, NULL);
        if (param & MON_CONDITION_PARALYSIS) {
            param &= ~MON_CONDITION_PARALYSIS;
            Pokemon_SetValue(mon, MON_DATA_STATUS_DP, &param);

            if (selectedSlot == partySlot || targetSlot == partySlot) {
                param = BattleMon_Get(battleCtx, battler, BATTLEMON_STATUS, NULL);
                param &= ~MON_CONDITION_PARALYSIS;
                BattleMon_Set(battleCtx, battler, BATTLEMON_STATUS, &param);
            }

            result = TRUE;
        }
    }

    if (Item_LoadParam(item, ITEM_PARAM_HEAL_CONFUSION, HEAP_ID_BATTLE)
        && (selectedSlot == partySlot || targetSlot == partySlot)) {
        param = BattleMon_Get(battleCtx, battler, BATTLEMON_VOLATILE_STATUS, NULL);
        if (param & VOLATILE_CONDITION_CONFUSION) {
            param &= ~VOLATILE_CONDITION_CONFUSION;
            BattleMon_Set(battleCtx, battler, BATTLEMON_VOLATILE_STATUS, &param);
            result = TRUE;
        }
    }

    if (Item_LoadParam(item, ITEM_PARAM_HEAL_ATTRACT, HEAP_ID_BATTLE)
        && (selectedSlot == partySlot || targetSlot == partySlot)) {
        param = BattleMon_Get(battleCtx, battler, BATTLEMON_VOLATILE_STATUS, NULL);
        if (param & VOLATILE_CONDITION_ATTRACT) {
            param &= ~VOLATILE_CONDITION_ATTRACT;
            BattleMon_Set(battleCtx, battler, BATTLEMON_VOLATILE_STATUS, &param);
            result = TRUE;
        }
    }

    if (Item_LoadParam(item, ITEM_PARAM_GUARD_SPEC, HEAP_ID_BATTLE)) {
        param = BattleContext_Get(battleSys, battleCtx, BATTLECTX_SIDE_MIST_TURNS, battler);
        if (param == 0) {
            param = BattleContext_Get(battleSys, battleCtx, BATTLECTX_SIDE_CONDITIONS_MASK, battler);
            param |= SIDE_CONDITION_MIST;

            BattleContext_Set(battleSys, battleCtx, BATTLECTX_SIDE_CONDITIONS_MASK, battler, param);
            BattleContext_Set(battleSys, battleCtx, BATTLECTX_SIDE_MIST_TURNS, battler, 5);
            result = TRUE;
        }
    }

    if (Item_LoadParam(item, ITEM_PARAM_ATK_STAGES, HEAP_ID_BATTLE)
        && (selectedSlot == partySlot || targetSlot == partySlot)
        && BattleMon_Get(battleCtx, battler, BATTLEMON_ATTACK_STAGE, NULL) < MAX_STAT_STAGE) {
        Battler_AddVal(battleCtx, battler, BATTLEMON_ATTACK_STAGE, 1);
        result = TRUE;
    }

    if (Item_LoadParam(item, ITEM_PARAM_DEF_STAGES, HEAP_ID_BATTLE)
        && (selectedSlot == partySlot || targetSlot == partySlot)
        && BattleMon_Get(battleCtx, battler, BATTLEMON_DEFENSE_STAGE, NULL) < MAX_STAT_STAGE) {
        Battler_AddVal(battleCtx, battler, BATTLEMON_DEFENSE_STAGE, 1);
        result = TRUE;
    }

    if (Item_LoadParam(item, ITEM_PARAM_SPATK_STAGES, HEAP_ID_BATTLE)
        && (selectedSlot == partySlot || targetSlot == partySlot)
        && BattleMon_Get(battleCtx, battler, BATTLEMON_SP_ATTACK_STAGE, NULL) < MAX_STAT_STAGE) {
        Battler_AddVal(battleCtx, battler, BATTLEMON_SP_ATTACK_STAGE, 1);
        result = TRUE;
    }

    if (Item_LoadParam(item, ITEM_PARAM_SPDEF_STAGES, HEAP_ID_BATTLE)
        && (selectedSlot == partySlot || targetSlot == partySlot)
        && BattleMon_Get(battleCtx, battler, BATTLEMON_SP_DEFENSE_STAGE, NULL) < MAX_STAT_STAGE) {
        Battler_AddVal(battleCtx, battler, BATTLEMON_SP_DEFENSE_STAGE, 1);
        result = TRUE;
    }

    if (Item_LoadParam(item, ITEM_PARAM_SPEED_STAGES, HEAP_ID_BATTLE)
        && (selectedSlot == partySlot || targetSlot == partySlot)
        && BattleMon_Get(battleCtx, battler, BATTLEMON_SPEED_STAGE, NULL) < MAX_STAT_STAGE) {
        Battler_AddVal(battleCtx, battler, BATTLEMON_SPEED_STAGE, 1);
        result = TRUE;
    }

    if (Item_LoadParam(item, ITEM_PARAM_ACC_STAGES, HEAP_ID_BATTLE)
        && (selectedSlot == partySlot || targetSlot == partySlot)
        && BattleMon_Get(battleCtx, battler, BATTLEMON_ACCURACY_STAGE, NULL) < MAX_STAT_STAGE) {
        Battler_AddVal(battleCtx, battler, BATTLEMON_ACCURACY_STAGE, 1);
        result = TRUE;
    }

    if (Item_LoadParam(item, ITEM_PARAM_CRIT_STAGES, HEAP_ID_BATTLE)
        && (selectedSlot == partySlot || targetSlot == partySlot)) {
        param = BattleMon_Get(battleCtx, battler, BATTLEMON_VOLATILE_STATUS, NULL);

        if ((param & VOLATILE_CONDITION_FOCUS_ENERGY) == FALSE) {
            param |= VOLATILE_CONDITION_FOCUS_ENERGY;
            BattleMon_Set(battleCtx, battler, BATTLEMON_VOLATILE_STATUS, &param);
            result = TRUE;
        }
    }

    if (Item_LoadParam(item, ITEM_PARAM_PP_RESTORE, HEAP_ID_BATTLE)) {
        param = Item_LoadParam(item, ITEM_PARAM_PP_RESTORED, HEAP_ID_BATTLE);

        if (Pokemon_GetValue(mon, MON_DATA_MOVE1_PP + moveSlot, NULL) != Pokemon_GetValue(mon, MON_DATA_MOVE1_MAX_PP + moveSlot, NULL)) {
            Pokemon_IncreaseValue(mon, MON_DATA_MOVE1_PP + moveSlot, param);

            // Don't permit restoring PP on copied moves
            if ((selectedSlot == partySlot || targetSlot == partySlot)
                && (BattleMon_Get(battleCtx, battler, BATTLEMON_VOLATILE_STATUS, NULL) & VOLATILE_CONDITION_TRANSFORM) == FALSE
                && (BattleMon_Get(battleCtx, battler, BATTLEMON_MIMICKED_MOVE_SLOT, NULL) & FlagIndex(moveSlot)) == FALSE) {
                Battler_AddVal(battleCtx, battler, BATTLEMON_CUR_PP_1 + moveSlot, param);
            }

            result = TRUE;
        }
    }

    if (Item_LoadParam(item, ITEM_PARAM_PP_RESTORE_ALL, HEAP_ID_BATTLE)) {
        param = Item_LoadParam(item, ITEM_PARAM_PP_RESTORED, HEAP_ID_BATTLE);

        for (moveSlot = 0; moveSlot < LEARNED_MOVES_MAX; moveSlot++) {
            if (Pokemon_GetValue(mon, MON_DATA_MOVE1_PP + moveSlot, NULL) != Pokemon_GetValue(mon, MON_DATA_MOVE1_MAX_PP + moveSlot, NULL)) {
                Pokemon_IncreaseValue(mon, MON_DATA_MOVE1_PP + moveSlot, param);

                if ((selectedSlot == partySlot || targetSlot == partySlot)
                    && (BattleMon_Get(battleCtx, battler, BATTLEMON_VOLATILE_STATUS, NULL) & VOLATILE_CONDITION_TRANSFORM) == FALSE
                    && (BattleMon_Get(battleCtx, battler, BATTLEMON_MIMICKED_MOVE_SLOT, NULL) & FlagIndex(moveSlot)) == FALSE) {
                    Battler_AddVal(battleCtx, battler, BATTLEMON_CUR_PP_1 + moveSlot, param);
                }

                result = TRUE;
            }
        }
    }

    if (Item_LoadParam(item, ITEM_PARAM_HP_RESTORE, HEAP_ID_BATTLE)) {
        param = 0;

        if (Item_LoadParam(item, ITEM_PARAM_REVIVE, HEAP_ID_BATTLE)) {
            if (Pokemon_GetValue(mon, MON_DATA_HP_DP, NULL) == 0) {
                param = 1;
            }
        } else {
            param = Pokemon_GetValue(mon, MON_DATA_HP_DP, NULL);
        }

        if (param && Pokemon_GetValue(mon, MON_DATA_HP_DP, NULL) != Pokemon_GetValue(mon, MON_DATA_MAX_HP_DP, NULL)) {
            param = Item_LoadParam(item, ITEM_PARAM_HP_RESTORED, HEAP_ID_BATTLE);

            switch (param) {
            case 0xFF:
                param = Pokemon_GetValue(mon, MON_DATA_MAX_HP_DP, NULL);
                break;

            case 0xFE:
                param = Pokemon_GetValue(mon, MON_DATA_MAX_HP_DP, NULL) / 2;

                if (param == 0) {
                    param = 1;
                }
                break;

            case 0xFD:
                param = Pokemon_GetValue(mon, MON_DATA_MAX_HP_DP, NULL) * 25 / 100;

                if (param == 0) {
                    param = 1;
                }
                break;

            default:
                break;
            }

            Pokemon_IncreaseValue(mon, MON_DATA_HP_DP, param);

            if (Item_LoadParam(item, ITEM_PARAM_REVIVE, HEAP_ID_BATTLE) == FALSE) {
                if (BattleSystem_GetBattlerSide(battleSys, battler)) {
                    BattleMon_Set(battleCtx, battler, BATTLEMON_ITEM_HP_RECOVERY, &param);
                } else if (selectedSlot == partySlot || targetSlot == partySlot) {
                    Battler_AddVal(battleCtx, battler, BATTLEMON_CUR_HP, param);
                }
            }

            result = TRUE;
        }
    }

    if (Item_LoadParam(item, ITEM_PARAM_GIVE_FRIENDSHIP_LOW, HEAP_ID_BATTLE)
        && Pokemon_GetValue(mon, MON_DATA_FRIENDSHIP, NULL) < 100
        && result == TRUE) {
        friendship = Item_LoadParam(item, ITEM_PARAM_FRIENDSHIP_LOW, HEAP_ID_BATTLE);
    }

    if (Item_LoadParam(item, ITEM_PARAM_GIVE_FRIENDSHIP_MED, HEAP_ID_BATTLE)
        && Pokemon_GetValue(mon, MON_DATA_FRIENDSHIP, NULL) >= 100
        && Pokemon_GetValue(mon, MON_DATA_FRIENDSHIP, NULL) < 200
        && result == TRUE) {
        friendship = Item_LoadParam(item, ITEM_PARAM_FRIENDSHIP_MED, HEAP_ID_BATTLE);
    }

    if (Item_LoadParam(item, ITEM_PARAM_GIVE_FRIENDSHIP_HIGH, HEAP_ID_BATTLE)
        && Pokemon_GetValue(mon, MON_DATA_FRIENDSHIP, NULL) >= 200
        && result == TRUE) {
        friendship = Item_LoadParam(item, ITEM_PARAM_FRIENDSHIP_HIGH, HEAP_ID_BATTLE);
    }

    if (friendship) {
        if (friendship > 0) {
            if (Pokemon_GetValue(mon, MON_DATA_POKEBALL_DP, NULL) == ITEM_LUXURY_BALL) {
                friendship++;
            }

            if (Pokemon_GetValue(mon, MON_DATA_EGG_LOCATION_DP, NULL) == BattleSystem_GetMapHeader(battleSys)) {
                friendship++;
            }

            param = Pokemon_GetValue(mon, MON_DATA_HELD_ITEM, NULL);
            if (Item_LoadParam(item, ITEM_PARAM_HOLD_EFFECT, HEAP_ID_BATTLE) == HOLD_EFFECT_FRIENDSHIP_UP) {
                friendship = friendship * 150 / 100;
            }
        }

        Pokemon_IncreaseValue(mon, MON_DATA_FRIENDSHIP, friendship);
        if (selectedSlot == partySlot || targetSlot == partySlot) {
            Battler_AddVal(battleCtx, battler, BATTLEMON_FRIENDSHIP, friendship);
        }
    }

    return result;
}
