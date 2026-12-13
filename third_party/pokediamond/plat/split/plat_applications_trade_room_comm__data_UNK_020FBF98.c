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
const CommCmdTable sTradeRoomCommHandlers[] = {
    [TRADE_CMD_SEND_PARTY - TRADE_CMD_SEND_PARTY]         = { TradeRoom_ReceivePartyChunk, TradeRoom_PartyPacketSize, TradeRoom_GetHugeTransferBuffer },
    [TRADE_CMD_SYNC_CURSOR - TRADE_CMD_SEND_PARTY]        = { TradeRoom_ReceiveCursorSync, CommPacketSizeOf_NetId },
    [TRADE_CMD_SYNC_STATUS - TRADE_CMD_SEND_PARTY]        = { TradeRoom_ReceiveStatusSync, CommPacketSizeOf_NetId },
    [25 - TRADE_CMD_SEND_PARTY]                           = { TradeRoom_ReceiveUnusedCmd25, CommPacketSizeOf_NetId },
    [26 - TRADE_CMD_SEND_PARTY]                           = { TradeRoom_ReceiveUnusedCmd26, CommPacketSizeOf_NetId },
    [TRADE_CMD_PARTY_RECEIVED_ACK - TRADE_CMD_SEND_PARTY] = { TradeRoom_ReceivePartyAck, CommPacketSizeOf_NetId },
    [TRADE_CMD_SEND_PALPAD - TRADE_CMD_SEND_PARTY]        = { TradeRoom_ReceivePalPad, TradeRoom_PalPadPacketSize, TradeRoom_GetHugeTransferBuffer },
    [TRADE_CMD_SEND_CHATOT_CRY - TRADE_CMD_SEND_PARTY]    = { TradeRoom_ReceiveChatotCry, TradeRoom_ChatotCryPacketSize, TradeRoom_GetHugeTransferBuffer },
    [30 - TRADE_CMD_SEND_PARTY]                           = { TradeRoom_ReceiveUnusedCmd30, CommPacketSizeOf_Nothing },
    [TRADE_CMD_STAGGER_DELAY - TRADE_CMD_SEND_PARTY]      = { TradeRoom_ReceiveStaggerDelay, CommPacketSizeOf_NetId },
    [TRADE_CMD_SEND_RIBBONS - TRADE_CMD_SEND_PARTY]       = { TradeRoom_ReceiveRibbonData, TradeRoom_RibbonPacketSize },
};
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

void TradeRoom_ReceiveRibbonData(int senderNetId, int unused, void *data, void *fieldSystemPtr);

void TradeRoom_ReceivePalPad(int senderNetId, int unused, void *data, void *fieldSystemPtr);

void TradeRoom_ReceiveChatotCry(int senderNetId, int unused, void *data, void *fieldSystemPtr);

void TradeRoom_AttachToFieldSystem(FieldSystem *fieldSystem, TradeRoom *tradeRoom);

int TradeRoom_ChatotCryPacketSize(void);

int TradeRoom_RibbonPacketSize(void);

int TradeRoom_PalPadPacketSize(void);

int TradeRoom_PartyPacketSize(void);

u8 *TradeRoom_GetHugeTransferBuffer(int side, void *fieldSystem, int requestedSize);
