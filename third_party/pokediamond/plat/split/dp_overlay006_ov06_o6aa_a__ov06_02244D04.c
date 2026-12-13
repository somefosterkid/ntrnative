#include <nitro.h>

#include "overlay104/frontier_opponents.h"

#include "charcode.h"
#include "charcode_util.h"
#include "field_battle_data_transfer.h"
#include "heap.h"
#include "party.h"
#include "pokemon.h"

void ov06_02244388(FrontierPokemon *frontierMon, Pokemon *mon);

void ov06_02244D04(FieldBattleDTO *battleDTO, FrontierOpponent *opponent, int numMons, int battlerId, enum HeapID heapID)
{
    EasyChatSentence *sentence;
    Pokemon *mon;
    int i;

    battleDTO->trainerIDs[battlerId] = opponent->trainer.trainerID;
    battleDTO->trainer[battlerId].header.trainerType = opponent->trainer.trainerType;

    CharCode_Copy(&battleDTO->trainer[battlerId].name[0], &opponent->trainer.trainerName[0]);

    sentence = (EasyChatSentence *)&opponent->trainer.winMsg[0];
    battleDTO->trainer[battlerId].winMsg = *sentence;

    sentence = (EasyChatSentence *)&opponent->trainer.loseMsg[0];
    battleDTO->trainer[battlerId].loseMsg = *sentence;

    mon = Pokemon_New(heapID);

    for (i = 0; i < numMons; i++) {
        ov06_02244388(&opponent->pokemon[i], mon);
        Party_AddPokemon(battleDTO->parties[battlerId], mon);
    }

    Heap_Free(mon);
}
