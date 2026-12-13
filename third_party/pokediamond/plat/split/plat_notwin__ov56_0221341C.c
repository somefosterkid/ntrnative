/* ov56_0221341C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/heap.h"
#include "font.h"
#include "message.h"
#include "nintendo_wfc/main.h"
#include "nitro/fs/archive.h"
#include "save_player.h"
#include "savedata.h"
#include "string_gf.h"
#include "text.h"
#include "trainer_info.h"
#include "wifi_list.h"

#include "../notwin/ov56_02213388.h"

void ov56_0221341C(UnkStruct_ov56_0221341C *arg0) {
    struct String *name;
    s32 v;
    u32 color = 0x10200;

    name = TrainerInfo_NameNewString(SaveData_GetTrainerInfo(arg0->unk_C4), HEAP_ID_54);
    if (Window_IsInUse(&arg0->unk_34C) == 0) {
        String_Free(name);
        return;
    }
    Window_FillTilemap(&arg0->unk_34C, 0);
    Text_AddPrinterWithParamsAndColor(&arg0->unk_34C, 0, name, 0, 0, 0xFF, 0x10200, NULL);
    String_Free(name);
    switch (arg0->unk_04->unk_1B) {
    case 1:
        color = 0x20E00;
        if (NintendoWFC_GetHostFriendIdx() == -1) {
            MessageLoader_GetString(arg0->unk_CC, 0x1A, arg0->unk_158);
        } else {
            v = sub_0202822C(arg0->unk_00, NintendoWFC_GetHostFriendIdx(), 8);
            if (v == 0) {
                color = 0x50600;
            } else if (v == 1) {
                color = 0x30400;
            }
            String_CopyChars(arg0->unk_158, sub_0202AEF0(arg0->unk_00, NintendoWFC_GetHostFriendIdx()));
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        MessageLoader_GetString(arg0->unk_CC, 0x17, arg0->unk_158);
        color = 0x20E00;
        break;
    case 9:
        MessageLoader_GetString(arg0->unk_CC, 0x3B, arg0->unk_158);
        break;
    case 10:
        MessageLoader_GetString(arg0->unk_CC, 0x3C, arg0->unk_158);
        break;
    case 11:
        MessageLoader_GetString(arg0->unk_CC, 0x3A, arg0->unk_158);
        break;
    case 12:
        MessageLoader_GetString(arg0->unk_CC, 0x3E, arg0->unk_158);
        break;
    case 13:
        MessageLoader_GetString(arg0->unk_CC, 0x3F, arg0->unk_158);
        break;
    case 14:
        MessageLoader_GetString(arg0->unk_CC, 0x3D, arg0->unk_158);
        break;
    case 8:
        MessageLoader_GetString(arg0->unk_CC, 0x19, arg0->unk_158);
        color = 0x20E00;
        break;
    case 15:
        MessageLoader_GetString(arg0->unk_CC, 0x18, arg0->unk_158);
        break;
    case 16:
        MessageLoader_GetString(arg0->unk_CC, 0x2D, arg0->unk_158);
        break;
    default:
        return;
    }
    Text_AddPrinterWithParamsAndColor(&arg0->unk_34C, 0, arg0->unk_158, 0x9C - Font_CalcMaxLineWidth(FONT_SYSTEM, arg0->unk_158, 0), 0, 0xFF, color, NULL);
    Window_CopyToVRAM(&arg0->unk_34C);
}
