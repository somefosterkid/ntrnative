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
static int TradeRoom_PartyPacketSize(void);
static int TradeRoom_PalPadPacketSize(void);
static u8 *TradeRoom_GetHugeTransferBuffer(int side, void *fieldSystem, int requestedSize);
static int TradeRoom_ChatotCryPacketSize(void);
static int TradeRoom_RibbonPacketSize(void);

// clang-format off
extern const CommCmdTable sTradeRoomCommHandlers[];
// clang-format on

void TradeRoom_RegisterCommHandlers(void *fieldSystem);

int TradeRoom_MirrorPartnerSlot(u8 slot);

void TradeRoom_ReceivePartyChunk(int senderNetId, int unused, void *data, void *fieldSystemPtr);

void TradeRoom_ReceiveCursorSync(int senderNetId, int unused, void *data, void *fieldSystem)
{
    TradeRoom *tradeRoom = ((FieldSystem *)fieldSystem)->tradeRoom;
    u8 *receivedSlot = (u8 *)data;

    if (senderNetId != CommSys_CurNetId()) {
        tradeRoom->selectedSlot[1] = TradeRoom_MirrorPartnerSlot(*receivedSlot);
    }
}

void TradeRoom_ReceiveStatusSync(int senderNetId, int unused, void *data, void *fieldSystem);

void TradeRoom_ReceiveUnusedCmd25(int senderNetId, int unused, void *data, void *fieldSystem);

void TradeRoom_ReceiveUnusedCmd26(int senderNetId, int unused, void *data, void *fieldSystem);

void TradeRoom_ReceivePartyAck(int senderNetId, int unused, void *data, void *fieldSystem);

void TradeRoom_ReceiveUnusedCmd30(int senderNetId, int unused, void *data, void *fieldSystem);

void TradeRoom_ReceiveStaggerDelay(int senderNetId, int unused, void *data, void *fieldSystemPtr);

void TradeRoom_ReceiveRibbonData(int senderNetId, int unused, void *data, void *fieldSystemPtr);

void TradeRoom_ReceivePalPad(int senderNetId, int unused, void *data, void *fieldSystemPtr);

void TradeRoom_ReceiveChatotCry(int senderNetId, int unused, void *data, void *fieldSystemPtr);

void TradeRoom_AttachToFieldSystem(FieldSystem *fieldSystem, TradeRoom *tradeRoom);

int TradeRoom_ChatotCryPacketSize(void);

int TradeRoom_RibbonPacketSize(void);

int TradeRoom_PalPadPacketSize(void);

int TradeRoom_PartyPacketSize(void);

u8 *TradeRoom_GetHugeTransferBuffer(int side, void *fieldSystem, int requestedSize);
