/* TradeRoom_FreePartyIconGraphics: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/trade_room/defs.h"
#include "constants/pokemon.h"
#include "heap.h"
#include "party.h"

int Party_GetCount(Party *party);

void TradeRoom_FreePartyIconGraphics(TradeRoom *tradeRoom)
{
    int i;

    for (i = 0; i < Party_GetCount(tradeRoom->playerParty); i++) {
        Heap_Free(tradeRoom->iconGraphicsBuffers[i]);
    }

    for (i = 0; i < Party_GetCount(tradeRoom->partnerParty); i++) {
        Heap_Free(tradeRoom->iconGraphicsBuffers[i + MAX_PARTY_SIZE]);
    }
}
