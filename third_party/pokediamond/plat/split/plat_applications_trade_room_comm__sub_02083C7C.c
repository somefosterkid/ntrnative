#include "applications/trade_room/comm.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/comm_cmd_table.h"

#include "applications/trade_room/application.h"
#include "applications/trade_room/defs.h"
#include "field/field_system.h"

#include "communication_system.h"
#include "pal_pad.h"
#include "party.h"
#include "ribbon_save_data.h"
#include "unk_02032798.h"

void TradeRoom_ReceivePalPad(int senderNetId, int unused, void *data, void *fieldSystem);
void TradeRoom_ReceiveChatotCry(int senderNetId, int unused, void *data, void *fieldSystem);
void TradeRoom_ReceiveStaggerDelay(int senderNetId, int unused, void *data, void *fieldSystem);
void TradeRoom_ReceiveRibbonData(int senderNetId, int unused, void *data, void *fieldSystem);
int TradeRoom_MirrorPartnerSlot(u8 slot);
int TradeRoom_PartyPacketSize(void);
int TradeRoom_PalPadPacketSize(void);
u8 *TradeRoom_GetHugeTransferBuffer(int side, void *fieldSystem, int requestedSize);
int TradeRoom_ChatotCryPacketSize(void);
int TradeRoom_RibbonPacketSize(void);

// clang-format off
extern const CommCmdTable sTradeRoomCommHandlers[];
// clang-format on

void TradeRoom_RegisterCommHandlers(void *fieldSystem);

int TradeRoom_MirrorPartnerSlot(u8 slot);

void TradeRoom_ReceivePartyChunk(int senderNetId, int unused, void *data, void *fieldSystemPtr);

void TradeRoom_ReceiveCursorSync(int senderNetId, int unused, void *data, void *fieldSystem);

void TradeRoom_ReceiveStatusSync(int senderNetId, int unused, void *data, void *fieldSystem);

void TradeRoom_ReceiveUnusedCmd25(int senderNetId, int unused, void *data, void *fieldSystem);

void TradeRoom_ReceiveUnusedCmd26(int senderNetId, int unused, void *data, void *fieldSystem);

void TradeRoom_ReceivePartyAck(int senderNetId, int unused, void *data, void *fieldSystem);

void TradeRoom_ReceiveUnusedCmd30(int senderNetId, int unused, void *data, void *fieldSystem);

void TradeRoom_ReceiveStaggerDelay(int senderNetId, int unused, void *data, void *fieldSystemPtr);

void TradeRoom_ReceiveRibbonData(int senderNetId, int unused, void *data, void *fieldSystemPtr)
{
    FieldSystem *fieldSystem = (FieldSystem *)fieldSystemPtr;
    u8 *localRibbons = SaveData_GetRibbons(fieldSystem->saveData);
    u8 *partnerRibbons = (u8 *)data;

    if (CommSys_CurNetId() == senderNetId) {
        return;
    }

    for (int i = 0; i < RIBBONS_SAVE_SIZE; i++) {
        if (partnerRibbons[i] != 0) {
            if (localRibbons[i] != partnerRibbons[i]) {
                localRibbons[i] = partnerRibbons[i];
            }
        }
    }
}

void TradeRoom_ReceivePalPad(int senderNetId, int unused, void *data, void *fieldSystemPtr)
{
    TradeRoom *tradeRoom = ((FieldSystem *)fieldSystemPtr)->tradeRoom;

    if (CommSys_CurNetId() != senderNetId) {
        PalPad_PushEntries(tradeRoom->palPad, (PalPad *)data, 1, HEAP_ID_TRADE_ROOM);
        tradeRoom->commMilestone = TRADE_MILESTONE_PALPAD_RECEIVED;
    }
}

void TradeRoom_ReceiveChatotCry(int senderNetId, int unused, void *data, void *fieldSystemPtr)
{
    TradeRoom *tradeRoom = ((FieldSystem *)fieldSystemPtr)->tradeRoom;

    if (CommSys_CurNetId() != senderNetId) {
        MI_CpuCopyFast(data, tradeRoom->chatotCryBuffer[senderNetId], CHATOT_CRY_SIZE);
        tradeRoom->commMilestone = TRADE_MILESTONE_CHATOT_CRY_RECEIVED;
        sub_02031400(0);
    }
}

void TradeRoom_AttachToFieldSystem(FieldSystem *fieldSystem, TradeRoom *tradeRoom);

int TradeRoom_ChatotCryPacketSize(void);

int TradeRoom_RibbonPacketSize(void);

int TradeRoom_PalPadPacketSize(void);

int TradeRoom_PartyPacketSize(void);

u8 *TradeRoom_GetHugeTransferBuffer(int side, void *fieldSystem, int requestedSize);
