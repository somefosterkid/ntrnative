#include "scrcmd_mystery_gift.h"

#include <nitro.h>
#include <string.h>

#include "constants/heap.h"
#include "constants/species.h"
#include "generated/items.h"
#include "generated/mystery_gift_delivery_stages.h"

#include "field/field_system.h"
#include "underground/defs.h"

#include "bag.h"
#include "ball_seal_info.h"
#include "battle_regulation.h"
#include "field_script_context.h"
#include "heap.h"
#include "inlines.h"
#include "math_util.h"
#include "mystery_gift.h"
#include "party.h"
#include "pokemon.h"
#include "poketch.h"
#include "ribbon.h"
#include "ribbon_save_data.h"
#include "save_catchrecords.h"
#include "save_player.h"
#include "script_manager.h"
#include "string_gf.h"
#include "string_template.h"
#include "system_vars.h"
#include "trainer_info.h"
#include "underground.h"
#include "unk_02017038.h"
#include "unk_020298BC.h"
#include "unk_02054884.h"
#include "unk_02092494.h"
#include "vars_flags.h"

#include "res/text/bank/mystery_gift_deliveryman.h"

#define RANDOMIZE_PERSONALITY          0
#define RANDOMIZE_PERSONALITY_NO_SHINY 1
#define RANDOMIZE_IVS                  0

typedef struct {
    FieldSystem *fieldSystem;
    StringTemplate *stringTemplate;
    GiftData *giftData;
} MystGiftGiveMsgFormatter;

typedef BOOL (*CheckCanReceiveFuncPtr)(FieldSystem *fieldSystem, GiftData *giftData);
typedef void (*GiveFuncPtr)(FieldSystem *fieldSystem, GiftData *giftData);
typedef void (*PrepareReceivedGiftMsgFuncPtr)(MystGiftGiveMsgFormatter *formatter, u16 *outTextBank, u16 *outStringID);
typedef void (*PrepareCannotReceiveMsgFuncPtr)(MystGiftGiveMsgFormatter *formatter, u16 *outTextBank, u16 *outStringID);

typedef struct {
    CheckCanReceiveFuncPtr checkCanReceive;
    GiveFuncPtr give;
    PrepareReceivedGiftMsgFuncPtr prepReceivedGiftMsg;
    PrepareCannotReceiveMsgFuncPtr prepCannotReceiveMsg;
} GiftHandler;

extern const GiftHandler giftHandlers[MYST_GIFT_TYPE_MAX - 1];

void MystGiftGiveMsgFormatter_Init(MystGiftGiveMsgFormatter *formatter, FieldSystem *fieldSystem, StringTemplate *strTemplate, GiftData *giftData);

int GetCurrentPgtType(FieldSystem *fieldSystem);

GiftData *GetCurrentPgtData(FieldSystem *fieldSystem);

void FreeCurrentPgt(FieldSystem *fieldSystem);

BOOL ScrCmd_MysteryGiftGive(ScriptContext *ctx);

BOOL CanReceivePokemon(FieldSystem *fieldSystem, GiftData *dummy);

void GenerateManaphyEgg(FieldSystem *fieldSystem, GiftData *dummy);

void PrepReceivedManaphyEggMsg(MystGiftGiveMsgFormatter *formatter, u16 *outTextBank, u16 *outStringID);

void GivePokemon(FieldSystem *fieldSystem, GiftData *dummy);

void PrepReceivedPokemonMsg(MystGiftGiveMsgFormatter *formatter, u16 *outTextBank, u16 *outStringID);

void PrepCannotReceivePokemonMsg(MystGiftGiveMsgFormatter *formatter, u16 *outTextBank, u16 *outStringID);

void GiveEgg(FieldSystem *fieldSystem, GiftData *giftData);

void PrepReceivedEggMsg(MystGiftGiveMsgFormatter *formatter, u16 *outTextBank, u16 *outStringID);

BOOL CanReceiveItem(FieldSystem *fieldSystem, GiftData *dummy);

void GiveItem(FieldSystem *fieldSystem, GiftData *dummy);

void PrepReceivedItemMsg(MystGiftGiveMsgFormatter *formatter, u16 *outTextBank, u16 *outStringID);

void PrepCannotReceiveItemMsg(MystGiftGiveMsgFormatter *formatter, u16 *outTextBank, u16 *outStringID);

BOOL CanReceiveBattleReg(FieldSystem *fieldSystem, GiftData *dummy);

void GiveBattleReg(FieldSystem *fieldSystem, GiftData *dummy);

void PrepReceivedRulesMsg(MystGiftGiveMsgFormatter *formatter, u16 *outTextBank, u16 *outStringID);

void PrepCannotReceiveRulesMsg(MystGiftGiveMsgFormatter *formatter, u16 *outTextBank, u16 *outStringID);

BOOL CanReceiveDecorationGood(FieldSystem *fieldSystem, GiftData *dummy);

void GiveDecorationGood(FieldSystem *fieldSystem, GiftData *dummy);

void PrepReceivedDecoGoodMsg(MystGiftGiveMsgFormatter *formatter, u16 *outTextBank, u16 *outStringID);

void PrepCannotReceiveDecoGood(MystGiftGiveMsgFormatter *formatter, u16 *outTextBank, u16 *outStringID);

BOOL CanReceiveCosmetic(FieldSystem *fieldSystem, GiftData *dummy)
{
    GiftData *giftData = GetCurrentPgtData(fieldSystem);
    int type = giftData->cosmeticGiftData.type;
    int id = giftData->cosmeticGiftData.id;

    switch (type) {
    case MG_COSMETICS_SEAL:
        return SealCase_CheckSealCount(SaveData_GetSealCase(fieldSystem->saveData), id, 1);
    case MG_COSMETICS_ACCESSORY:
        return TRUE;
    case MG_COSMETICS_BACKDROP:
        return TRUE;
    }

    return FALSE;
}

void GiveCosmetic(FieldSystem *fieldSystem, GiftData *dummy)
{
    GiftData *giftData = GetCurrentPgtData(fieldSystem);
    int type = giftData->cosmeticGiftData.type;
    int id = giftData->cosmeticGiftData.id;

    switch (type) {
    case MG_COSMETICS_SEAL:
        GiveOrTakeSeal(SaveData_GetSealCase(fieldSystem->saveData), id, 1);
        break;
    case MG_COSMETICS_ACCESSORY:
        FashionCase_AddAccessory(ImageClips_GetFashionCase(SaveData_GetImageClips(fieldSystem->saveData)), id, 1);
        break;
    case MG_COSMETICS_BACKDROP:
        FashionCase_AddBackdrop(ImageClips_GetFashionCase(SaveData_GetImageClips(fieldSystem->saveData)), id);
        break;
    }
}

void PrepReceivedCosmeticMsg(MystGiftGiveMsgFormatter *formatter, u16 *outTextBank, u16 *outStringID);

void PrepCannotReceiveCosmeticMsg(MystGiftGiveMsgFormatter *formatter, u16 *outTextBank, u16 *outStringID);

BOOL CanReceiveMemberCard(FieldSystem *fieldSystem, GiftData *dummy);

void InitDarkraiEvent(FieldSystem *fieldSystem, GiftData *dummy);

void PrepReceivedMemberCardMsg(MystGiftGiveMsgFormatter *formatter, u16 *outTextBank, u16 *outStringID);

void PrepCannotReceiveMemberCardMsg(MystGiftGiveMsgFormatter *formatter, u16 *outTextBank, u16 *outStringID);

BOOL CanReceiveOaksLetter(FieldSystem *fieldSystem, GiftData *dummy);

void InitShayminEvent(FieldSystem *fieldSystem, GiftData *dummy);

void PrepReceivedOaksLetterMsg(MystGiftGiveMsgFormatter *formatter, u16 *outTextBank, u16 *outStringID);

void PrepCannotReceivedOaksLetterMsg(MystGiftGiveMsgFormatter *formatter, u16 *outTextBank, u16 *outStringID);

BOOL CanReceiveSecretKey(FieldSystem *fieldSystem, GiftData *dummy);

void InitRotomEvent(FieldSystem *fieldSystem, GiftData *dummy);

void PrepReceivedSecretKeyMsg(MystGiftGiveMsgFormatter *formatter, u16 *outTextBank, u16 *outStringID);

void PrepCannotReceiveSecretKeyMsg(MystGiftGiveMsgFormatter *formatter, u16 *outTextBank, u16 *outStringID);

BOOL CanReceiveAzureFlute(FieldSystem *fieldSystem, GiftData *dummy);

void InitArceusEvent(FieldSystem *fieldSystem, GiftData *dummy);

void PrepReceivedAzureFluteMsg(MystGiftGiveMsgFormatter *formatter, u16 *outTextBank, u16 *outStringID);

void PrepCannotReceiveAzureFluteMsg(MystGiftGiveMsgFormatter *formatter, u16 *outTextBank, u16 *outStringID);

BOOL CanReceivePoketchApp(FieldSystem *fieldSystem, GiftData *dummy);

void GivePoketchApp(FieldSystem *fieldSystem, GiftData *dummy);

void PrepReceivedPoketchAppMsg(MystGiftGiveMsgFormatter *formatter, u16 *outTextBank, u16 *outStringID);

void PrepCannotReceivePoketchAppMsg(MystGiftGiveMsgFormatter *formatter, u16 *outTextBank, u16 *outStringID);

// Mystery Gift type 0 has no handler because it signals an empty Wonder Card/PGT slot
extern const GiftHandler giftHandlers[MYST_GIFT_TYPE_MAX - 1];
