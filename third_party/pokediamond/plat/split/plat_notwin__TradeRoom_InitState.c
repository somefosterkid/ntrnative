/* TradeRoom_InitState: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/trade_room/defs.h"
#include "constants/heap.h"
#include "constants/pokemon.h"
#include "heap.h"
#include "message.h"
#include "overlay_manager.h"
#include "party.h"
#include "trainer_info.h"
#include "unk_02038F8C.h"

int TradeRoom_HandleBrowseInput(TradeRoom *tradeRoom);

void TradeRoom_InitState(TradeRoom *tradeRoom, ApplicationManager *appMan) {
    TradeRoomArgs *trArgs = ApplicationManager_Args(appMan);

    tradeRoom->args = trArgs;
    tradeRoom->unk_6CC = 4;
    tradeRoom->subAppActive = 0;
    tradeRoom->yesNoMenuStep = 0;
    tradeRoom->unk_16C = MAX_PARTY_SIZE;
    tradeRoom->unk_170 = MAX_PARTY_SIZE;
    tradeRoom->selectedSlot[0] = 0;
    tradeRoom->selectedSlot[1] = MAX_PARTY_SIZE;
    tradeRoom->subStepResult = 0;
    tradeRoom->phase = 0;
    tradeRoom->connectStep = 0;
    tradeRoom->subStepCallback = TradeRoom_HandleBrowseInput;
    tradeRoom->partnerSyncStatus[0] = 0;
    tradeRoom->partnerSyncStatus[1] = 0;
    tradeRoom->didConfirmTrade = 0;
    tradeRoom->pendingPreviewLoadSide = 0;
    tradeRoom->lastSyncedValue = -1;
    tradeRoom->lastSyncedCmd = -1;
    tradeRoom->staggerCountdown = 0;
    tradeRoom->connectionTimeoutArmed = 0;
    tradeRoom->connectionTimeoutFrames = 0;
    tradeRoom->playerParty = trArgs->party;
    tradeRoom->palPad = trArgs->palPad;
    tradeRoom->saveData = trArgs->saveData;
    tradeRoom->partnerParty = Heap_Alloc(HEAP_ID_TRADE_ROOM, Party_SaveSize());

    Party_InitWithCapacity(tradeRoom->partnerParty, MAX_PARTY_SIZE);
    memset(tradeRoom->partnerParty, 0xff, Party_SaveSize());

    tradeRoom->playerNameStr = TrainerInfo_NameNewString(trArgs->trainerInfo, 26);
    tradeRoom->itemLabelStr = MessageLoader_GetNewString(tradeRoom->msgLoader, 40);

    WiFiHistory_FlagGeonetLinkInfo(trArgs->wiFiHistory);
}
