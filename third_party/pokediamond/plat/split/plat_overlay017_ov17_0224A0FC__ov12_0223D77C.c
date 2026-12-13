#include "overlay017/ov17_0224A0FC.h"

#include <cstdlib>
#include <nitro.h>
#include <string.h>

#include "overlay017/ov17_0223DAD0.h"
#include "overlay017/ov17_0223F118.h"
#include "overlay017/struct_ov17_0224A1EC.h"
#include "overlay017/struct_ov17_0224A8D4.h"
#include "overlay017/struct_ov17_0224ABFC.h"
#include "overlay017/struct_ov17_0224AE84.h"
#include "overlay017/struct_ov17_0224B058.h"
#include "overlay017/struct_ov17_0224B09C.h"
#include "overlay017/struct_ov17_0224B5C8.h"
#include "overlay017/struct_ov17_0224B7BC.h"
#include "overlay017/struct_ov17_0224BE50.h"
#include "overlay017/struct_ov17_0224C0C0.h"
#include "overlay017/struct_ov17_0224C384.h"
#include "overlay017/struct_ov17_0224C9A4.h"
#include "overlay017/struct_ov17_0224CAC0.h"
#include "overlay017/struct_ov17_0224CD84.h"
#include "overlay017/struct_ov17_0224DF54.h"
#include "overlay017/struct_ov17_0224EDE0.h"
#include "overlay017/struct_ov17_02253084.h"
#include "overlay017/struct_ov17_0225470C.h"
#include "overlay022/ov22_0225AF8C.h"
#include "overlay022/struct_ov22_0225AF8C.h"
#include "overlay022/struct_ov22_0225B1BC_decl.h"

#include "assert.h"
#include "bg_window.h"
#include "contest.h"
#include "game_options.h"
#include "heap.h"
#include "inlines.h"
#include "math_util.h"
#include "message.h"
#include "narc.h"
#include "palette.h"
#include "particle_system.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "render_window.h"
#include "sound_playback.h"
#include "spl.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "text.h"
#include "unk_02012744.h"
#include "unk_02094EDC.h"

#include "res/text/bank/contest_dance_competition.h"

typedef struct {
    UnkStruct_ov17_0224DF54 *unk_00;
    UnkStruct_ov17_0224B09C *unk_04;
    UnkStruct_ov17_0224ABFC *unk_08;
    u8 *unk_0C;
    u8 unk_10;
    u8 unk_11;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    fx32 unk_20;
    s32 unk_24;
    s32 unk_28;
} UnkStruct_ov17_0224C6B0;

typedef struct {
    UnkStruct_ov22_0225B1BC *unk_00;
    u8 *unk_04;
    GXRgb unk_08;
    GXRgb unk_0A;
    u16 unk_0C;
    u16 unk_0E;
    u8 unk_10;
} UnkStruct_ov17_0224CEE4;

void ov17_0224A8D4(SysTask *param0, void *param1);
void ov17_0224AA68(SysTask *param0, void *param1);
void ov17_0224B528(UnkStruct_ov17_0224DF54 *param0, int param1, int param2, int param3, int param4, int param5);
void ov17_0224B5F0(SysTask *param0, void *param1);
void ov17_0224BD00(UnkStruct_ov17_0224DF54 *param0);
void ov17_0224BD28(UnkStruct_ov17_0224DF54 *param0, int param1, int param2);
int ov17_0224BDF0(UnkStruct_ov17_0224DF54 *param0, int param1);
int ov17_0224BE24(UnkStruct_ov17_0224DF54 *param0, int param1);
void ov17_0224BE50(SysTask *param0, void *param1);
void ov17_0224BE64(UnkStruct_ov17_0224BE50 *param0);
void ov17_0224BF58(UnkStruct_ov17_0224BE50 *param0);
void ov17_0224C414(SysTask *param0, void *param1);
BOOL ov17_0224B7BC(UnkStruct_ov17_0224B7BC *param0, PokemonSprite *param1, UnkStruct_ov17_0224B09C *param2, int param3, int param4, int param5, UnkStruct_ov17_0224ABFC *param6, u32 param7);
BOOL ov17_0224B8D0(UnkStruct_ov17_0224B7BC *param0, PokemonSprite *param1, UnkStruct_ov17_0224B09C *param2, int param3, int param4, int param5, int param6, u32 param7);
BOOL ov17_0224BA50(UnkStruct_ov17_0224B7BC *param0, PokemonSprite *param1, UnkStruct_ov17_0224B09C *param2, int param3, int param4, int param5, int param6, u32 param7);
void ov17_0224ABFC(SysTask *param0, void *param1);
int ov17_0224B06C(int param0);
void ov17_0224AE84(SysTask *param0, void *param1);
void ov17_0224C718(SysTask *param0, void *param1);
void ov17_0224C89C(UnkStruct_ov17_0224DF54 *param0, const UnkStruct_ov17_0224EDE0 *param1);
void ov17_0224CA28(SysTask *param0, void *param1);
void ov17_0224CAC0(SPLEmitter *param0);
void ov17_0224CB00(UnkStruct_ov17_0224DF54 *param0, int param1, int param2);
void ov17_0224CB80(UnkStruct_ov17_0224DF54 *param0, int param1);
void ov17_0224CD84(UnkStruct_ov17_0224DF54 *param0, u32 param1, u32 param2, int param3, int param4, u16 param5);
void ov17_0224CD60(SysTask *param0, void *param1);
void ov17_0224CF4C(SysTask *param0, void *param1);
void ov17_0224C7B8(SysTask *param0, void *param1);

__attribute__((aligned(4))) static const struct {
    u16 unk_00;
    u16 unk_02;
} Unk_ov17_022546DC[] = {
    { 0x0, 0x0 },
    { 0x1F, 0x7 },
    { 0x7C00, 0x7 },
    { 0x3E0, 0x7 },
    { 0x27FF, 0x8 },
    { 0x0, 0x7 }
};

extern __attribute__((aligned(4))) const u8 Unk_ov17_022549C0[4];

extern __attribute__((aligned(4))) const s16 Unk_ov17_022546F4[CONTEST_NUM_PARTICIPANTS][3];

extern __attribute__((aligned(4))) const s16 Unk_ov17_022546CC[4][2];

extern __attribute__((aligned(4))) const u8 Unk_ov17_022549BC[4];

extern const SpriteTemplate Unk_ov17_02254760;

extern const SpriteTemplate Unk_ov17_02254794;

extern const SpriteTemplate Unk_ov17_022547C8;

extern const SpriteTemplate Unk_ov17_022547FC;

extern const SpriteTemplate Unk_ov17_02254830;

extern const SpriteTemplate Unk_ov17_02254864;

extern const SpriteTemplate Unk_ov17_0225472C;

extern const UnkStruct_ov17_0225470C Unk_ov17_0225470C[8];

extern __attribute__((aligned(4))) const s32 Unk_ov17_02254938[(16 * 2) + 1];

extern __attribute__((aligned(4))) const s32 Unk_ov17_022548D4[(12 * 2) + 1];

extern const s32 *const Unk_ov17_022546C4[2];

s16 ov17_0224A0FC(int contestantID);

s16 ov17_0224A10C(int contestantID);

s16 ov17_0224A120(int contestantID);

void ov17_0224A134(UnkStruct_ov17_0224DF54 *param0);

void ov17_0224A1EC(UnkStruct_ov17_0224A1EC *param0);

void ov17_0224A20C(SpriteSystem *param0, SpriteManager *param1);

void ov17_0224A210(SpriteManager *param0);

extern __attribute__((aligned(4))) const u16 Unk_ov17_02254898[30];

void ov17_0224A214(UnkStruct_ov17_0224A1EC *param0, int param1, int param2);

void ov17_0224A368(UnkStruct_ov17_0224A1EC *param0, int param1, int param2, int param3);

void ov17_0224A390(SpriteSystem *param0, SpriteManager *param1, NARC *param2);

void ov17_0224A428(SpriteManager *param0);

int ov17_0224A46C(UnkStruct_ov17_0224A1EC *param0, SpriteSystem *param1, SpriteManager *param2, int param3, int param4, int param5, int param6, int param7);

void ov17_0224A580(UnkStruct_ov17_0224A1EC *param0);

void ov17_0224A5A8(SpriteSystem *param0, SpriteManager *param1, NARC *param2);

void ov17_0224A5F8(SpriteManager *param0);

void ov17_0224A61C(UnkStruct_ov17_0224A1EC *param0, SpriteSystem *param1, SpriteManager *param2);

void ov17_0224A650(UnkStruct_ov17_0224A1EC *param0);

void ov17_0224A674(UnkStruct_ov17_0224A1EC *param0);

void ov17_0224A7B8(UnkStruct_ov17_0224A1EC *param0);

void ov17_0224A7E0(UnkStruct_ov17_0224A1EC *param0, SpriteSystem *param1, SpriteManager *param2, int param3, int param4, u8 param5);

void ov17_0224A8D4(SysTask *param0, void *param1);

void ov17_0224A95C(UnkStruct_ov17_0224A1EC *param0);

void ov17_0224A984(SpriteSystem *param0, SpriteManager *param1, NARC *param2);

void ov17_0224A9D4(SpriteManager *param0);

void ov17_0224A9F8(UnkStruct_ov17_0224A1EC *param0, SpriteSystem *param1, SpriteManager *param2);

void ov17_0224AA1C(UnkStruct_ov17_0224A1EC *param0);

void ov17_0224AA38(UnkStruct_ov17_0224DF54 *param0);

void ov17_0224AA58(UnkStruct_ov17_0224DF54 *param0);

void ov17_0224AA68(SysTask *param0, void *param1);

void ov17_0224AA94(SpriteSystem *param0, SpriteManager *param1, NARC *param2);

void ov17_0224AAE4(SpriteManager *param0);

void ov17_0224AB08(UnkStruct_ov17_0224A1EC *param0, SpriteSystem *param1, SpriteManager *param2);

void ov17_0224ABB0(UnkStruct_ov17_0224A1EC *param0);

void ov17_0224ABDC(UnkStruct_ov17_0224A1EC *param0, int param1);

void ov17_0224ABFC(SysTask *param0, void *param1);

void ov17_0224AC78(UnkStruct_ov17_0224ABFC *param0, int param1, int param2);

void ov17_0224AC80(SpriteSystem *param0, SpriteManager *param1, NARC *param2);

void ov17_0224ACD0(SpriteManager *param0);

void ov17_0224ACF4(UnkStruct_ov17_0224A1EC *param0, SpriteSystem *param1, SpriteManager *param2);

void ov17_0224ACF8(UnkStruct_ov17_0224A1EC *param0);

void ov17_0224ACFC(SpriteSystem *param0, SpriteManager *param1, NARC *param2);

void ov17_0224AD4C(SpriteManager *param0);

BOOL ov17_0224AD70(UnkStruct_ov17_0224DF54 *param0, int param1, int param2);

void ov17_0224AE84(SysTask *param0, void *param1);

void ov17_0224AF3C(UnkStruct_ov17_0224DF54 *param0, int param1, int param2, int param3);

void ov17_0224AFA8(SpriteSystem *param0, SpriteManager *param1, NARC *param2);

void ov17_0224AFF8(SpriteManager *param0);

BOOL ov17_0224B01C(UnkStruct_ov17_0224DF54 *param0);

void ov17_0224B058(UnkStruct_ov17_0224DF54 *param0);

void ov17_0224B068(UnkStruct_ov17_0224A1EC *param0, int param1);

int ov17_0224B06C(int param0);

void ov17_0224B09C(PokemonSprite *param0, UnkStruct_ov17_0224B09C *param1);

void ov17_0224B0CC(UnkStruct_ov17_0224A1EC *param0);

BOOL ov17_0224B0E8(UnkStruct_ov17_0224DF54 *param0, int param1, const UnkStruct_ov17_0224EDE0 *param2);

void ov17_0224B20C(UnkStruct_ov17_0224DF54 *param0, const UnkStruct_ov17_0224EDE0 *param1);

void ov17_0224B528(UnkStruct_ov17_0224DF54 *param0, int param1, int param2, int param3, int param4, int param5);

void ov17_0224B59C(UnkStruct_ov17_0224DF54 *param0);

void ov17_0224B5B8(UnkStruct_ov17_0224DF54 *param0);

BOOL ov17_0224B5C8(UnkStruct_ov17_0224DF54 *param0);

void ov17_0224B5F0(SysTask *param0, void *param1);

static inline void inline_ov17_0224B7BC(UnkStruct_ov17_0224B7BC *param0, PokemonSprite *param1, UnkStruct_ov17_0224B09C *param2, int param3, int param4, int param5)
{
    s32 v0, v1, v2, v3;
    s32 v4, v5;

    if (param3 == 0) {
        v4 = 100;
    } else {
        v4 = 40;
    }

    if (1) {
        v5 = (2 << 8) * param4;

        if (v5 > (100 << 8)) {
            v5 = (100 << 8);
        }

        v4 += v5 >> 8;
    }

    v0 = param0->unk_08 - param0->unk_00;
    v1 = param0->unk_0C - param0->unk_04;

    v0 = v0 * v4 / 100;
    v1 = v1 * v4 / 100;

    v2 = param0->unk_00 + v0;
    v3 = param0->unk_04 + v1;

    param2->unk_04 = v2 / 0x100;
    param2->unk_08 = v3 / 0x100;

    ov22_0225B100(param2->unk_00, param2->unk_04, param2->unk_08);
}

BOOL ov17_0224B7BC(UnkStruct_ov17_0224B7BC *param0, PokemonSprite *param1, UnkStruct_ov17_0224B09C *param2, int param3, int param4, int param5, UnkStruct_ov17_0224ABFC *param6, u32 param7)
{
    BOOL v0 = 0;

    switch (param0->unk_10) {
    case 0:
        param0->unk_00 = param2->unk_04 * 0x100;
        param0->unk_04 = param2->unk_08 * 0x100;
        param0->unk_08 = param0->unk_00;
        param0->unk_0C = param0->unk_04;

        {
            int v1;

            v1 = 0x500 / (param7 / 2);

            if (param4 == 1) {
                param0->unk_14_val1.unk_00 = -0x500 * 200 / 100;
                param0->unk_14_val1.unk_02 = v1 * 200 / 100;
            } else {
                param0->unk_14_val1.unk_00 = -0x500;
                param0->unk_14_val1.unk_02 = v1;
            }
        }

        ov17_0224AC78(param6, 1, 0);
        param0->unk_10++;

    case 1:
        param0->unk_0C += param0->unk_14_val1.unk_00;
        param0->unk_14_val1.unk_00 += param0->unk_14_val1.unk_02;

        if (param0->unk_0C >= param0->unk_04) {
            param0->unk_0C = param0->unk_04;
            ov17_0224AC78(param6, 1, 1);
            v0 = 1;
            param0->unk_10++;
        }
        break;
    default:
        return 1;
    }

    inline_ov17_0224B7BC(param0, param1, param2, param3, param5, param4);
    return v0;
}

BOOL ov17_0224B8D0(UnkStruct_ov17_0224B7BC *param0, PokemonSprite *param1, UnkStruct_ov17_0224B09C *param2, int param3, int param4, int param5, int param6, u32 param7)
{
    BOOL v0 = 0;
    s32 v1;

    switch (param0->unk_10) {
    case 0:
        param0->unk_00 = param2->unk_04 * 0x100;
        param0->unk_04 = param2->unk_08 * 0x100;
        param0->unk_08 = param0->unk_00;
        param0->unk_0C = param0->unk_04;

        {
            int v2, v3;

            v2 = param7 * 30 / 100;
            v3 = param7 - v2;

            param0->unk_14_val2.unk_00 = 16 * 0x100 / v2;
            param0->unk_14_val2.unk_04 = 16 * 0x100 / v3;

            if (param6 == 0) {
                param0->unk_14_val2.unk_00 *= -1;
                param0->unk_14_val2.unk_04 *= -1;
            }
        }

        param0->unk_10++;
    case 1:
        if (param4 == 1) {
            param0->unk_0C += param0->unk_14_val2.unk_00 * 200 / 100;
            v1 = 16 * 200 / 100;
        } else {
            param0->unk_0C += param0->unk_14_val2.unk_00;
            v1 = 16;
        }

        if (abs(param0->unk_0C - param0->unk_04) >= v1 * 0x100) {
            if (param6 == 1) {
                param0->unk_0C = param0->unk_04 + v1 * 0x100;
            } else {
                param0->unk_0C = param0->unk_04 - v1 * 0x100;
            }

            param0->unk_10++;
        }
        break;
    case 2:
        if (param4 == 1) {
            param0->unk_0C -= param0->unk_14_val2.unk_04 * 200 / 100;
        } else {
            param0->unk_0C -= param0->unk_14_val2.unk_04;
        }

        if (((param6 == 1) && (param0->unk_0C <= param0->unk_04)) || ((param6 == 0) && (param0->unk_0C >= param0->unk_04))) {
            param0->unk_0C = param0->unk_04;
            param0->unk_10++;
            v0 = 1;
        }
        break;
    default:
        return 1;
    }

    inline_ov17_0224B7BC(param0, param1, param2, param3, param5, param4);
    return v0;
}

BOOL ov17_0224BA50(UnkStruct_ov17_0224B7BC *param0, PokemonSprite *param1, UnkStruct_ov17_0224B09C *param2, int param3, int param4, int param5, int param6, u32 param7)
{
    BOOL v0 = 0;
    s32 v1;

    switch (param0->unk_10) {
    case 0:
        param0->unk_00 = param2->unk_04 * 0x100;
        param0->unk_04 = param2->unk_08 * 0x100;
        param0->unk_08 = param0->unk_00;
        param0->unk_0C = param0->unk_04;

        {
            int v2, v3;

            v2 = param7 * 30 / 100;
            v3 = param7 - v2;

            param0->unk_14_val3.unk_04 = (65536 / 360 * 5 * 0x100) / v2;
            param0->unk_14_val3.unk_08 = -(65536 / 360 * 5 * 0x100) / v3;
            param0->unk_14_val3.unk_0C = 16 * 0x100 / v2;
            param0->unk_14_val3.unk_10 = -(16 * 0x100 / v3);

            if (param6 == 1) {
                param0->unk_14_val3.unk_04 *= -1;
                param0->unk_14_val3.unk_08 *= -1;
                param0->unk_14_val3.unk_0C *= -1;
                param0->unk_14_val3.unk_10 *= -1;
            }
        }

        param0->unk_10++;
    case 1:
        if (param4 == 1) {
            param0->unk_08 += param0->unk_14_val3.unk_0C * 200 / 100;
            v1 = 16 * 200 / 100;
            param0->unk_14_val3.unk_00 += param0->unk_14_val3.unk_04 * 200 / 100;
        } else {
            param0->unk_08 += param0->unk_14_val3.unk_0C;
            v1 = 16;
            param0->unk_14_val3.unk_00 += param0->unk_14_val3.unk_04;
        }

        if (abs(param0->unk_08 - param0->unk_00) >= v1 * 0x100) {
            if (param6 == 1) {
                param0->unk_08 = param0->unk_00 - v1 * 0x100;
            } else {
                param0->unk_08 = param0->unk_00 + v1 * 0x100;
            }

            param0->unk_0C = param0->unk_04;
            param0->unk_10++;
        }
        break;
    case 2:
        if (param4 == 1) {
            param0->unk_08 += param0->unk_14_val3.unk_10 * 200 / 100;
            param0->unk_14_val3.unk_00 += param0->unk_14_val3.unk_08 * 200 / 100;
        } else {
            param0->unk_08 += param0->unk_14_val3.unk_10;
            param0->unk_14_val3.unk_00 += param0->unk_14_val3.unk_08;
        }

        if (((param6 == 1) && (param0->unk_08 >= param0->unk_00)) || ((param6 == 0) && (param0->unk_08 <= param0->unk_00))) {
            param0->unk_08 = param0->unk_00;
            param0->unk_14_val3.unk_00 = 0;
            param0->unk_10++;
            v0 = 1;
        }
        break;
    default:
        return 1;
    }

    ov22_0225B0E4(param2->unk_00, param0->unk_14_val3.unk_00 / 0x100);
    inline_ov17_0224B7BC(param0, param1, param2, param3, param5, param4);
    return v0;
}

void ov17_0224BC4C(UnkStruct_ov17_0224DF54 *param0);

void ov17_0224BC68(UnkStruct_ov17_0224DF54 *param0, int param1, int param2);

void ov17_0224BD00(UnkStruct_ov17_0224DF54 *param0);

void ov17_0224BD28(UnkStruct_ov17_0224DF54 *param0, int param1, int param2);

int ov17_0224BDF0(UnkStruct_ov17_0224DF54 *param0, int param1);

int ov17_0224BE24(UnkStruct_ov17_0224DF54 *param0, int param1);

void ov17_0224BE50(SysTask *param0, void *param1);

void ov17_0224BE64(UnkStruct_ov17_0224BE50 *param0);

void ov17_0224BF58(UnkStruct_ov17_0224BE50 *param0);

void ov17_0224C0C0(UnkStruct_ov17_0224DF54 *param0, int param1, const UnkStruct_ov17_0224C0C0 *param2);

void ov17_0224C244(UnkStruct_ov17_0224DF54 *param0, MessageLoader *messageLoader, u32 messageID, int param3, const UnkStruct_ov17_0224C0C0 *param4);

void ov17_0224C2CC(UnkStruct_ov17_0224DF54 *param0, u32 param1, const UnkStruct_ov17_0224C0C0 *param2);

int ov17_0224C300(UnkStruct_ov17_0224DF54 *param0);

void ov17_0224C310(SpriteSystem *param0, SpriteManager *param1, NARC *param2);

void ov17_0224C360(SpriteManager *param0);

void ov17_0224C384(UnkStruct_ov17_0224DF54 *param0, SpriteSystem *param1, SpriteManager *param2);

void ov17_0224C3E4(UnkStruct_ov17_0224DF54 *param0);

void ov17_0224C414(SysTask *param0, void *param1);

void ov17_0224C434(UnkStruct_ov17_0224B058 *param0, u32 param1, u32 param2, int param3);

void ov17_0224C47C(UnkStruct_ov17_0224B058 *param0, int param1);

void ov17_0224C49C(UnkStruct_ov17_0224C384 *param0, u32 param1, u32 param2, int param3);

void ov17_0224C540(UnkStruct_ov17_0224C384 *param0);

void ov17_0224C54C(UnkStruct_ov17_0224C384 *param0, int param1);

int ov17_0224C57C(enum PokemonContestRank contestRank);

void ov17_0224C5A0(UnkStruct_ov17_0224DF54 *param0, u32 param1, const UnkStruct_ov17_0224C0C0 *param2);

void ov17_0224C640(UnkStruct_ov17_0224DF54 *param0);

s64 ov17_0224C660(UnkStruct_ov17_0224DF54 *param0, const UnkStruct_ov17_02253084 *param1, int param2);

s64 ov17_0224C6A8(UnkStruct_ov17_0224DF54 *param0, const UnkStruct_ov17_02253084 *param1, int param2);

void ov17_0224C6B0(UnkStruct_ov17_0224DF54 *param0, int param1, u8 *param2);

void ov17_0224C718(SysTask *param0, void *param1);

void ov17_0224C7B8(SysTask *param0, void *param1);

void ov17_0224C848(UnkStruct_ov17_0224DF54 *param0);

void ov17_0224C84C(void);

void ov17_0224C864(UnkStruct_ov17_0224DF54 *param0, int param1);

void ov17_0224C89C(UnkStruct_ov17_0224DF54 *param0, const UnkStruct_ov17_0224EDE0 *param1);

void ov17_0224C8E8(UnkStruct_ov17_0224DF54 *param0, u32 param1);

void ov17_0224C9A4(UnkStruct_ov17_0224DF54 *param0);

void ov17_0224C9D4(UnkStruct_ov17_0224DF54 *param0);

void ov17_0224C9F0(UnkStruct_ov17_0224DF54 *param0, int param1);

void ov17_0224CA28(SysTask *param0, void *param1);

void ov17_0224CA90(UnkStruct_ov17_0224DF54 *param0, u32 param1, s32 param2, s32 param3, s32 param4, fx32 param5);

void ov17_0224CAC0(SPLEmitter *param0);

void ov17_0224CB00(UnkStruct_ov17_0224DF54 *param0, int param1, int param2);

void ov17_0224CB80(UnkStruct_ov17_0224DF54 *param0, int param1);

void ov17_0224CD60(SysTask *param0, void *param1);

void ov17_0224CD84(UnkStruct_ov17_0224DF54 *param0, u32 param1, u32 param2, int param3, int param4, u16 param5);

void ov17_0224CDB4(UnkStruct_ov17_0224DF54 *param0, int param1);

void ov17_0224CDC0(UnkStruct_ov17_0224DF54 *param0, int param1, int param2);

void ov17_0224CE08(UnkStruct_ov17_0224DF54 *param0);

void ov17_0224CE28(UnkStruct_ov17_0224DF54 *param0);

void ov17_0224CEE4(UnkStruct_ov17_0224DF54 *param0, int param1, GXRgb param2, GXRgb param3, int param4, int param5, u8 *param6);

void ov17_0224CF4C(SysTask *param0, void *param1);

BOOL ov17_0224CFA8(u32 param0);
