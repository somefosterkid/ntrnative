/* ov56_0221375C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hv1), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "string_gf.h"
#include "struct_defs/wi_fi_list.h"

typedef struct UnkStruct_ov56_022138A4_sub {
    u8 unk_00[0x1B];
    u8 unk_1B;
    u8 unk_1C[5];
    u8 unk_21;
    u8 unk_22[2];
} UnkStruct_ov56_022138A4_sub;
typedef struct UnkStruct_ov56_022138A4 {
    struct WiFiList *unk_00;
    UnkStruct_ov56_022138A4_sub *unk_04;
    u8 unk_08[4];
    u8 unk_0C[0x20];
    u8 unk_2C[0x94];
    BgConfig *unk_C0;
    u8 unk_C4[8];
    struct MsgData *unk_CC;
    u8 unk_D0[4];
    String *unk_D4[0x20];
    u8 unk_154[4];
    String *unk_158;
    u8 unk_15C[0x220];
    Window unk_37C;
} UnkStruct_ov56_022138A4;
typedef struct UnkStruct_ov56_0221375C_tiles {
    u16 unk_00[4];
} UnkStruct_ov56_0221375C_tiles;

extern const UnkStruct_ov56_0221375C_tiles ov56_022162E0[8];
extern const UnkStruct_ov56_0221375C_tiles ov56_02216320[2];
void *GetBgTilemapBuffer(BgConfig *bgConfig, u8 bgId);

void ov56_0221375C(UnkStruct_ov56_022138A4 *app, u32 type, u32 flag, int x1, int y, int x2)
{
    UnkStruct_ov56_0221375C_tiles a, b, c, d, e, f, g;
    u16 *tiles;
    u16 *buf;
    u16 *tiles2;
    u32 add;
    int idx;

    g = ov56_022162E0[2];
    f = ov56_022162E0[1];
    e = ov56_022162E0[7];
    d = ov56_022162E0[0];
    c = ov56_022162E0[4];
    b = ov56_02216320[0];
    a = ov56_02216320[1];

    buf = GetBgTilemapBuffer(app->unk_C0, 0);
    add = 0;

    switch (type) {
    case 1:
        tiles = d.unk_00;
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
        add = 0x1000;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        tiles = g.unk_00;
        break;
    case 15:
        add = 0x1000;
    case 8:
        tiles = f.unk_00;
        break;
    case 16:
        tiles = e.unk_00;
        break;
    case 17:
        tiles = b.unk_00;
        break;
    default:
        tiles = a.unk_00;
        break;
    }

    idx = x1 + y * 32;
    buf[idx] = tiles[0] + add;
    buf[idx + 1] = tiles[1] + add;
    buf[idx + 0x20] = tiles[2] + add;
    buf[idx + 0x21] = tiles[3] + add;

    if (flag != 0) {
        tiles2 = a.unk_00;
    } else {
        tiles2 = c.unk_00;
    }

    idx = x2 + y * 32;
    buf[idx] = tiles2[0];
    buf[idx + 1] = tiles2[1];
    buf[idx + 0x20] = tiles2[2];
    buf[idx + 0x21] = tiles2[3];
}
