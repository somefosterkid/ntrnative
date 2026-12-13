#include "overlay006/npc_trade.h"

#include <nitro.h>
#include <string.h>

#include "constants/npc_trades.h"

#include "field/field_system.h"
#include "overlay006/struct_npc_trade_animation_template.h"

#include "graphics.h"
#include "heap.h"
#include "map_header.h"
#include "message.h"
#include "party.h"
#include "pokemon.h"
#include "save_catchrecords.h"
#include "save_player.h"
#include "string_gf.h"
#include "trainer_info.h"
#include "unk_020559DC.h"
#include "unk_02092494.h"

static inline String *NPCTrade_GetOTName(enum HeapID heapID, u32 npcTradeID);
String *NPCTrade_GetNickname(enum HeapID heapID, u32 npcTradeID);
void NPCTrade_CreateMon(Pokemon *mon, NPCTradeMon *npcTrade, u32 level, u32 npcTradeID, enum HeapID heapID, u32 mapID);

NPCTradeData *NPCTrade_Init(enum HeapID heapID, u32 npcTradeID)
{
    GF_ASSERT(npcTradeID < MAX_NPC_TRADES);

    NPCTradeData *data = Heap_Alloc(heapID, sizeof(NPCTradeData));
    memset(data, 0, sizeof(NPCTradeData));

    data->npcTradeMon = LoadMemberFromNARC(NARC_INDEX_FIELDDATA__POKEMON_TRADE__FLD_TRADE, npcTradeID, FALSE, heapID, FALSE);
    data->heapID = heapID;
    data->npcTradeID = npcTradeID;
    data->mon = Pokemon_New(heapID);
    data->trainerInfo = TrainerInfo_New(heapID);

    TrainerInfo_Init(data->trainerInfo);
    String *string = NPCTrade_GetOTName(heapID, npcTradeID);

    charcode_t otName[128];
    String_ToChars(string, otName, NELEMS(otName));
    String_Free(string);
    TrainerInfo_SetName(data->trainerInfo, otName);
    TrainerInfo_SetGender(data->trainerInfo, data->npcTradeMon->otGender);

    return data;
}

void NPCTrade_Free(NPCTradeData *data)
{
    Heap_Free(data->npcTradeMon);
    Heap_Free(data->mon);
    Heap_Free(data->trainerInfo);
    Heap_Free(data);
}

u32 NPCTrade_GetSpecies(const NPCTradeData *data)
{
    return data->npcTradeMon->species;
}

u32 NPCTrade_GetRequestedSpecies(const NPCTradeData *data)
{
    return data->npcTradeMon->requestedSpecies;
}

void NPCTrade_ReceiveMon(FieldSystem *fieldSystem, NPCTradeData *data, int slot);

void NPCTrade_FillAnimationTemplate(FieldSystem *fieldSystem, NPCTradeData *data, int slot, TradeAnimationTemplate *animationConfig, Pokemon *givingMon, Pokemon *receivingMon);

static inline String *NPCTrade_GetOTName(enum HeapID heapID, u32 npcTradeID)
{
    return NPCTrade_GetNickname(heapID, MAX_NPC_TRADES + npcTradeID);
}

String *NPCTrade_GetNickname(enum HeapID heapID, u32 npcTradeID);

void NPCTrade_CreateMon(Pokemon *mon, NPCTradeMon *npcTradeMon, u32 level, u32 npcTradeID, enum HeapID heapID, u32 mapID);
