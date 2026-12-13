/* TradeRoom_ExecuteTrade: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/trade_room/defs.h"
#include "communication_system.h"
#include "constants/heap.h"
#include "generated/pokemon_data_params.h"
#include "generated/species.h"
#include "heap.h"
#include "party.h"
#include "struct_defs/pokemon.h"
#include "unk_02092494.h"

Pokemon *AllocMonZeroed(enum HeapID heapID);
void Chatot_Invalidate(ChatotCry *chatotCry);
void CopyPokemonToPokemon(Pokemon *src, Pokemon *dest);
u32 GameStats_Inc(GameRecords *records, int id);
u32 GetMonData(Pokemon *mon, enum PokemonDataParam param, void *dest);
Pokemon *Party_GetMonByIndex(const Party *party, int slot);
BOOL Party_HasMon(const Party *party, int species);
void PlayerProfile_Copy(const TrainerInfo *src, TrainerInfo *dst);
void Pokemon_RemoveCapsule(Pokemon *mon);
ChatotCry *Save_Chatot_Get(SaveData *saveData);
void SetMonData(Pokemon *mon, enum PokemonDataParam param, const void *value);
void TradeRoom_RecordTradeInJournal(JournalEntry *journalEntry, Pokemon *mon);
void sub_0202C144(SaveData *saveData, const Pokemon *mon);
TrainerInfo *sub_0202DFA4(int netId);

void TradeRoom_ExecuteTrade(Party *sender, Party *receiver, int senderSlot, int receiverSlot, TradeRoomArgs *trArgs) {
    u8 friendship;
    Pokemon *sendingMon = AllocMonZeroed(HEAP_ID_26);
    Pokemon *receivingMon = AllocMonZeroed(HEAP_ID_26);

    CopyPokemonToPokemon(Party_GetMonByIndex(sender, senderSlot), sendingMon);
    CopyPokemonToPokemon(Party_GetMonByIndex(receiver, receiverSlot), receivingMon);

    if (GetMonData(receivingMon, MON_DATA_IS_EGG, NULL) == 0) {
        friendship = 70;
        SetMonData(receivingMon, MON_DATA_FRIENDSHIP, &friendship);
    }

    UpdateMonStatusAndTrainerInfo(receivingMon, sub_0202DFA4(CommSys_CurNetId()), 5, 0, HEAP_ID_FIELD);
    Pokemon_RemoveCapsule(receivingMon);
    CopyPokemonToPokemon(sendingMon, trArgs->sendingMon);
    CopyPokemonToPokemon(receivingMon, trArgs->receivingMon);
    PlayerProfile_Copy(sub_0202DFA4(CommSys_CurNetId() ^ 1), trArgs->partnerTrainerInfoCopy);
    trArgs->receivingPartySlot = senderSlot;

    if (Party_HasMon(sender, SPECIES_CHATOT) == 0) {
        Chatot_Invalidate(Save_Chatot_Get(trArgs->saveData));
    }

    sub_0202C144(trArgs->saveData, receivingMon);
    CopyPokemonToPokemon(receivingMon, Party_GetMonByIndex(sender, senderSlot));
    CopyPokemonToPokemon(sendingMon, Party_GetMonByIndex(receiver, receiverSlot));
    TradeRoom_RecordTradeInJournal(trArgs->journalEntry, receivingMon);
    GameStats_Inc(trArgs->records, 0x13);
    Heap_Free(sendingMon);
    Heap_Free(receivingMon);
}
