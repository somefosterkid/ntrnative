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
u8 BattleRecording_ReadByte(u8 *inputBuffer, u8 *byteOffset, u16 *byteCount);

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

void ov11_02230FCC(BattleSystem *battleSys)
{
    NNSG2dImageProxy *imageProxy;
    int bgTileX, bgTileY, spriteTileX, spriteTileY, colorIdx, pixelIdx;
    u8 *objCharPtr;

    battleSys->bgTileSnapshot = Heap_Alloc(HEAP_ID_BATTLE, 0x10000);
    battleSys->bgPaletteSnapshot = Heap_Alloc(HEAP_ID_BATTLE, 0x200);

    MI_CpuCopy32((void *)(HW_BG_VRAM + 0x10000), battleSys->bgTileSnapshot, 0x10000);
    MI_CpuCopy32(PaletteData_GetUnfadedBuffer(battleSys->paletteData, 0), battleSys->bgPaletteSnapshot, HW_BG_PLTT_SIZE);

    objCharPtr = G2_GetOBJCharPtr();
    imageProxy = Sprite_GetImageProxy(battleSys->terrains[1].managedSprite->sprite);
    objCharPtr += imageProxy->vramLocation.baseAddrOfVram[NNS_G2D_VRAM_TYPE_2DMAIN];

    for (bgTileY = 20; bgTileY < 20 + 8; bgTileY++) {
        for (bgTileX = 16; bgTileX < 32; bgTileX++) {
            spriteTileX = bgTileX - 16;
            spriteTileY = bgTileY - 20;

            for (pixelIdx = 0; pixelIdx < 0x40; pixelIdx++) {
                if (spriteTileX < 8) {
                    if (pixelIdx & 1) {
                        colorIdx = (objCharPtr[spriteTileY * 0x100 + spriteTileX * 0x20 + pixelIdx / 2] & 0xf0) >> 4;
                    } else {
                        colorIdx = (objCharPtr[spriteTileY * 0x100 + spriteTileX * 0x20 + pixelIdx / 2] & 0xf);
                    }
                } else {
                    if (pixelIdx & 1) {
                        colorIdx = (objCharPtr[0x700 + spriteTileY * 0x100 + spriteTileX * 0x20 + pixelIdx / 2] & 0xf0) >> 4;
                    } else {
                        colorIdx = (objCharPtr[0x700 + spriteTileY * 0x100 + spriteTileX * 0x20 + pixelIdx / 2] & 0xf);
                    }
                }

                if (colorIdx) {
                    battleSys->bgTileSnapshot[bgTileY * 0x800 + bgTileX * 0x40 + pixelIdx] = colorIdx + 0x70;
                }
            }
        }
    }

    objCharPtr = G2_GetOBJCharPtr();
    imageProxy = Sprite_GetImageProxy(battleSys->terrains[0].managedSprite->sprite);
    objCharPtr += imageProxy->vramLocation.baseAddrOfVram[NNS_G2D_VRAM_TYPE_2DMAIN];

    for (pixelIdx = 0; pixelIdx < 0x40 * 32; pixelIdx++) {
        if (pixelIdx & 1) {
            colorIdx = (objCharPtr[pixelIdx / 2] & 0xf0) >> 4;
        } else {
            colorIdx = (objCharPtr[pixelIdx / 2] & 0xf);
        }

        if (colorIdx) {
            battleSys->bgTileSnapshot[19 * 0x800 + pixelIdx] = colorIdx + 0x70;
        }
    }

    for (bgTileY = 28; bgTileY < 28 + 4; bgTileY++) {
        for (bgTileX = 0; bgTileX < 24; bgTileX++) {
            spriteTileX = bgTileX;
            spriteTileY = bgTileY - 28;

            for (pixelIdx = 0; pixelIdx < 0x40; pixelIdx++) {
                if (pixelIdx & 1) {
                    colorIdx = (objCharPtr[0x400 + (spriteTileX / 8) * 0x400 + ((spriteTileX % 8) * 0x20) + (spriteTileY * 0x100) + pixelIdx / 2] & 0xf0) >> 4;
                } else {
                    colorIdx = (objCharPtr[0x400 + (spriteTileX / 8) * 0x400 + ((spriteTileX % 8) * 0x20) + (spriteTileY * 0x100) + pixelIdx / 2] & 0xf);
                }

                if (colorIdx) {
                    battleSys->bgTileSnapshot[bgTileY * 0x800 + bgTileX * 0x40 + pixelIdx] = colorIdx + 0x70;
                }
            }
        }
    }

    Bg_LoadTiles(battleSys->bgConfig, 3, battleSys->bgTileSnapshot, 0x10000, 0);

    Terrain_Destroy(&battleSys->terrains[0]);
    Terrain_Destroy(&battleSys->terrains[1]);
}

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
