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

void InitShayminEvent(FieldSystem *fieldSystem, GiftData *dummy)
{
    Bag *bag = SaveData_GetBag(fieldSystem->saveData);
    GiftData *giftData = GetCurrentPgtData(fieldSystem);
    VarsFlags *varsFlags = SaveData_GetVarsFlags(fieldSystem->saveData);

    Bag_TryAddItem(bag, ITEM_OAKS_LETTER, 1, HEAP_ID_FIELD3);
    SystemVars_SetDistributionEventMagic(varsFlags, DISTRIBUTION_EVENT_SHAYMIN);
}
