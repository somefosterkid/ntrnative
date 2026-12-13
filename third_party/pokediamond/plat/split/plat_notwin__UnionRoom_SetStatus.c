/* UnionRoom_SetStatus: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "struct_defs/species.h"
#include "struct_defs/union_room_game_info.h"
#include "unk_02033200.h"

void MI_CpuFill8(void *dest, u8 data, u32 size);
void sub_02052B2C(UnionRoomGameInfo *gameInfo, int unused);
void sub_0202F0B8(void);

void UnionRoom_SetStatus(u32 status)
{
    UnionRoomGameInfo gameInfo;

    MI_CpuFill8(&gameInfo, 0, sizeof(UnionRoomGameInfo));

    switch (status) {
    case 11:
        sub_02052B2C(&gameInfo, 2);
        break;
    case 5:
    case 6:
    case 7:
        sub_02052B2C(&gameInfo, 2);
        break;
    case 8:
        sub_02052B2C(&gameInfo, 5);
        break;
    case 1:
        sub_02052B2C(&gameInfo, 4);
        break;
    case 9:
        sub_02052B2C(&gameInfo, 5);
        break;
    case 2:
        sub_02052B2C(&gameInfo, 4);
        break;
    case 10:
        sub_02052B2C(&gameInfo, 4);
        break;
    case 3:
        sub_02052B2C(&gameInfo, 4);
        break;
    }

    gameInfo.activity = status;
    sub_020340C4(&gameInfo);
    sub_0202F0B8();
}
