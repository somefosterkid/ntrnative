#include "unk_02064E4C.h"

#include "global.h"

#include "msgdata/msg.naix"

#include "font.h"
#include "map_header.h"
#include "msgdata.h"

void MapHeader_LoadString(struct MsgData *msgData, u16 map_sec, struct String *dest) {
    ReadMsgDataIntoString(msgData, map_sec, dest);
    sub_02002E14(0, dest, 0);
}

void MapHeader_LoadName(u32 map_no, enum HeapID heapID, struct String *dest) {
    struct MsgData *msgData = NewMsgDataFromNarc(MSGDATA_LOAD_LAZY, NARC_MSGDATA_MSG, NARC_msg_narc_0382_bin, heapID);
    u16 map_sec = MapHeader_GetMapSec(map_no);

    MapHeader_LoadString(msgData, map_sec, dest);

    DestroyMsgData(msgData);
}
