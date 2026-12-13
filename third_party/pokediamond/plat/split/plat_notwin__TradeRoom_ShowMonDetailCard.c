/* TradeRoom_ShowMonDetailCard: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/trade_room/defs.h"
#include "applications/trade_room/helpers.h"
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/pokemon.h"
#include "dp_mon_data.h"
#include "generated/genders.h"
#include "generated/pokemon_data_params.h"
#include "item.h"
#include "message.h"
#include "party.h"
#include "pokemon.h"
#include "sprite.h"
#include "string_gf.h"
#include "struct_defs/pokemon.h"
#include "text.h"

extern const int sDetailCardSpriteLayout[6][3];
void TradeRoom_PrintMonNickname(Window *window, Party *party, int slot, int unused, int xOrCenter);
int TradeRoom_ResolveGenderIconState(TradeRoomMonDisplayData *displayData, Party *party, int slot, int genderValue);
void TradeRoom_SetSpritePosition(Sprite *sprite, int x, int y);

void TradeRoom_ShowMonDetailCard(Window *window, int side, Party *party, int slot, TradeRoom *tradeRoom) {
    Pokemon *mon = Party_GetPokemonBySlotIndex(party, slot);
    int yOffset = Pokemon_SpriteYOffset(mon, 2);

    Sprite_SetDrawFlag(tradeRoom->detailCardSprites[side], TRUE);
    TradeRoom_SetSpritePosition(tradeRoom->detailCardSprites[side], sDetailCardSpriteLayout[side][0], sDetailCardSpriteLayout[side][1] + yOffset + 192);

    if (side == 0) {
        Sprite_SetFlipMode(tradeRoom->detailCardSprites[side], tradeRoom->monDisplayData[slot].iconShouldFlip);
    }

    Sprite_SetAnim(tradeRoom->detailCardSprites[2 + side], tradeRoom->monDisplayData[slot].pokeBall + 6 - 1);
    Sprite_SetDrawFlag(tradeRoom->detailCardSprites[2 + side], TRUE);
    TradeRoom_PrintMonNickname(&window[26 + side], party, slot, 9, 6);

    int genderIconState = tradeRoom->monDisplayData[side * MAX_PARTY_SIZE + slot].gender;

    genderIconState = TradeRoom_ResolveGenderIconState(&tradeRoom->monDisplayData[side * MAX_PARTY_SIZE + slot], party, slot, genderIconState);

    if (tradeRoom->monDisplayData[side * MAX_PARTY_SIZE + slot].isEgg) {
        genderIconState = GENDER_NONE;
    }

    switch (genderIconState) {
    case GENDER_NONE:
        Sprite_SetDrawFlag(tradeRoom->detailCardSprites[4 + side], FALSE);
        break;
    case GENDER_MALE:
        Sprite_SetDrawFlag(tradeRoom->detailCardSprites[4 + side], TRUE);
        Sprite_SetAnim(tradeRoom->detailCardSprites[4 + side], 22 + 1);
        break;
    case GENDER_FEMALE:
        Sprite_SetDrawFlag(tradeRoom->detailCardSprites[4 + side], TRUE);
        Sprite_SetAnim(tradeRoom->detailCardSprites[4 + side], 22);
        break;
    }

    if (!tradeRoom->monDisplayData[side * MAX_PARTY_SIZE + slot].isEgg) {
        String *str = String_Init(10, HEAP_ID_TRADE_ROOM);
        Window_FillTilemap(&window[28 + side], 0);
        MessageLoader_GetString(tradeRoom->msgLoader, 39, str);
        TradeRoom_PrintStringInWindow(&window[28 + side], str, 9, TEXT_SPEED_NO_TRANSFER, 6, 0);

        u16 level = Pokemon_GetValue(Party_GetPokemonBySlotIndex(party, slot), MON_DATA_LEVEL, NULL);
        String_FormatInt(str, level, 3, 0, 1);
        TradeRoom_PrintStringInWindow(&window[28 + side], str, 9, TEXT_SPEED_INSTANT, 24 + 6, 0);
        String_Free(str);
    } else {
        Window_ClearAndCopyToVRAM(&window[28 + side]);
    }

    TradeRoom_PrintStringInWindow(&window[30 + side], tradeRoom->itemLabelStr, 7, TEXT_SPEED_INSTANT, 3, 0);

    u16 item = Pokemon_GetValue(Party_GetPokemonBySlotIndex(party, slot), MON_DATA_HELD_ITEM, NULL);
    Window_FillTilemap(&window[32 + side], 0);

    String *itemNameStr = String_Init(20, HEAP_ID_TRADE_ROOM);
    Item_LoadName(itemNameStr, item, HEAP_ID_TRADE_ROOM);
    TradeRoom_PrintStringInWindow(&window[32 + side], itemNameStr, 9, TEXT_SPEED_INSTANT, 3, 0);
    String_Free(itemNameStr);
}
