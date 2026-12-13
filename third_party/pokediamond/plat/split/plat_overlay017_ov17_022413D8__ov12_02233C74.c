#include "overlay017/ov17_022413D8.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/struct_020954F0.h"

#include "battle_anim/is_form_symmetrical.h"
#include "overlay017/const_ov17_022536B4.h"
#include "overlay017/ov17_0223B140.h"
#include "overlay017/ov17_0223F118.h"
#include "overlay017/struct_ov17_0223F88C.h"
#include "overlay017/struct_ov17_0224145C.h"
#include "overlay017/struct_ov17_0224290C.h"
#include "overlay017/struct_ov17_0224365C.h"
#include "overlay017/struct_ov17_022439C8.h"
#include "overlay017/struct_ov17_022449B8.h"
#include "overlay017/struct_ov17_02246F24.h"
#include "overlay017/struct_ov17_022472F8.h"

#include "assert.h"
#include "bg_window.h"
#include "contest.h"
#include "game_options.h"
#include "graphics.h"
#include "heap.h"
#include "inlines.h"
#include "math_util.h"
#include "message.h"
#include "narc.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "text.h"
#include "unk_02012744.h"
#include "unk_0208C098.h"
#include "unk_02094EDC.h"

#include "res/text/bank/contest_text.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

typedef struct {
    UnkStruct_ov17_02246F24 *unk_00;
    u8 *unk_04;
    s16 unk_08;
    s16 unk_0A;
    u8 unk_0C;
    u8 unk_0D;
} UnkStruct_ov17_022426E8;

typedef struct {
    UnkStruct_ov17_02246F24 *unk_00;
    int unk_04;
    u8 unk_08;
    u8 unk_09;
    u8 unk_0A;
    u8 unk_0B;
    u8 unk_0C;
    u8 unk_0D;
    u8 unk_0E;
    s8 unk_0F;
    u8 *unk_10;
} UnkStruct_ov17_022431A0;

typedef struct {
    ManagedSprite *unk_00;
    f32 unk_04;
    f32 unk_08;
    u8 unk_0C;
    u8 unk_0D;
} UnkStruct_ov17_02242048;

typedef struct {
    UnkStruct_ov17_02246F24 *unk_00;
    UnkStruct_ov17_0224145C *unk_04;
    ManagedSprite *unk_08;
    u8 *unk_0C;
    u32 unk_10;
    u32 unk_14;
    s32 unk_18;
    u16 unk_1C;
    u16 unk_1E;
    u8 unk_20;
    u8 unk_21;
    u8 unk_22;
    u8 unk_23;
    u8 unk_24;
} UnkStruct_ov17_0224331C;

typedef struct {
    UnkStruct_ov17_02246F24 *unk_00;
    u8 *unk_04;
    u8 unk_08;
    s8 unk_09;
    u8 unk_0A;
    s16 unk_0C;
    s16 unk_0E;
    s32 unk_10;
    s32 unk_14;
    u8 unk_18;
    union {
        struct {
            u8 unk_00;
        } unk_1C_val1;
        struct {
            u8 unk_00;
        } unk_1C_val2;
        struct {
            s32 unk_00;
            s32 unk_04;
            s16 unk_08;
            s16 unk_0A;
        } unk_1C_val3;
    };
} UnkStruct_ov17_02241B3C;

typedef struct {
    UnkStruct_ov17_0223F88C *unk_00;
    ManagedSprite *unk_04;
    ManagedSprite *unk_08;
    fx32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;
    s16 unk_28;
    s16 unk_2A;
    u8 unk_2C;
    u8 unk_2D;
    u8 unk_2E;
    u8 unk_2F;
    u8 unk_30;
    u8 unk_31;
} UnkStruct_ov17_022422B8;

typedef struct {
    UnkStruct_ov17_02246F24 *unk_00;
    ManagedSprite *unk_04;
    u8 *unk_08;
    u16 unk_0C;
    u8 unk_0E;
    u8 unk_0F;
    u8 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    s16 unk_24;
} UnkStruct_ov17_022436D0;

void include_unk_ov17_02253784();
void ov17_02242EE4(UnkStruct_ov17_02246F24 *param0, int contestantID);
void ov17_02242FA4(UnkStruct_ov17_02246F24 *param0);
void ov17_02242FC0(UnkStruct_ov17_02246F24 *param0);
void ov17_02242FE8(UnkStruct_ov17_02246F24 *param0);
void ov17_022426E8(UnkStruct_ov17_02246F24 *param0, int param1, u8 *param2);
void ov17_02242720(SysTask *param0, void *param1);
void ov17_02242884(SysTask *param0, void *param1);
void ov17_022431E8(SysTask *param0, void *param1);
void ov17_02242048(ManagedSprite *param0);
void ov17_0224207C(SysTask *param0, void *param1);
void ov17_02241C2C(SysTask *param0, void *param1);
void ov17_02241CF0(SysTask *param0, void *param1);
void ov17_022434E0(SysTask *param0, void *param1);
void ov17_022436A4(SysTask *param0, void *param1);
void ov17_02243750(SysTask *param0, void *param1);
void ov17_022414C0(SysTask *param0, void *param1);

extern const SpriteTemplate Unk_ov17_022538BC;

extern const SpriteTemplate Unk_ov17_02253820;

extern const SpriteTemplate Unk_ov17_02253854;

extern const SpriteTemplate Unk_ov17_02253888;

extern const SpriteTemplate Unk_ov17_022537EC;

extern const SpriteTemplate Unk_ov17_0225371C;

extern const SpriteTemplate Unk_ov17_02253750;

extern const SpriteTemplate Unk_ov17_02253784;

extern const SpriteTemplate Unk_ov17_022537B8;

extern __attribute__((aligned(4))) const s16 Unk_ov17_0225370C[4][2];

extern __attribute__((aligned(4))) const s16 Unk_ov17_022536D8[(1 + 2)][2];

static const struct {
    s16 unk_00;
    s16 unk_02;
} Unk_ov17_022536E4[] = {
    { 0x60, 0x14 },
    { 0x80, 0x14 },
    { 0xA0, 0x14 }
};
typedef struct ActingCompetitionMessage {
    u16 messageID;
    u8 unk_02;
    u8 useInstantText;
} ActingCompetitionMessage;

extern const ActingCompetitionMessage sActingCompetitionMessages[ACTING_COMPETITION_MESSAGE_MAX];

extern __attribute__((aligned(4))) const int Unk_ov17_022536FC[4];

extern __attribute__((aligned(4))) const u8 Unk_ov17_022536B4[4];

void include_unk_ov17_02253784();

void ov17_022413D8(void);

void ov17_022413E4(UnkStruct_ov17_02246F24 *param0, int param1, int param2);

void ov17_02241428(UnkStruct_ov17_02246F24 *param0);

UnkStruct_ov17_0224145C *ov17_0224145C(UnkStruct_ov17_02246F24 *param0, int param1);

void ov17_02241494(UnkStruct_ov17_0224145C *param0);

void ov17_022414B0(UnkStruct_ov17_0224145C *param0);

BOOL ov17_022414BC(UnkStruct_ov17_0224145C *param0);

void ov17_022414C0(SysTask *param0, void *param1);

void ov17_02241524(UnkStruct_ov17_0223F88C *param0, int contestantID);

void ov17_022415E4(UnkStruct_ov17_0223F88C *param0);

void ov17_022416E4(UnkStruct_ov17_0223F88C *param0);

ManagedSprite *ov17_02241720(PaletteData *param0, SpriteSystem *param1, SpriteManager *param2, const UnkStruct_020954F0 *param3, int param4, NARC *param5);

void ov17_02241814(SpriteManager *param0, ManagedSprite *param1, int param2);

void ov17_02241854(PaletteData *param0, SpriteSystem *param1, SpriteManager *param2, NARC *param3);

ManagedSprite *ov17_022418A4(SpriteSystem *param0, SpriteManager *param1, int param2);

void ov17_02241900(ManagedSprite *param0);

void ov17_02241908(SpriteManager *param0);

void ov17_02241928(UnkStruct_ov17_0223F88C *param0, Contest *param1, NARC *param2);

void ov17_0224197C(UnkStruct_ov17_0223F88C *param0);

void ov17_022419AC(PaletteData *param0, SpriteSystem *param1, SpriteManager *param2, NARC *param3);

void ov17_02241A00(SpriteManager *param0);

void ov17_02241A24(UnkStruct_ov17_0223F88C *param0);

void ov17_02241A64(UnkStruct_ov17_0223F88C *param0);

void ov17_02241A8C(UnkStruct_ov17_0223F88C *param0, int param1, int param2);

void ov17_02241B1C(UnkStruct_ov17_0223F88C *param0)
{
    GF_ASSERT(param0->unk_17C != NULL);
    ManagedSprite_SetDrawFlag(param0->unk_17C, 0);
}

void ov17_02241B3C(UnkStruct_ov17_02246F24 *param0, int param1, int param2, u8 *param3)
{
    UnkStruct_ov17_02241B3C *v0 = Heap_Alloc(HEAP_ID_21, sizeof(UnkStruct_ov17_02241B3C));
    MI_CpuClear8(v0, sizeof(UnkStruct_ov17_02241B3C));

    *param3 = 0;

    v0->unk_04 = param3;
    v0->unk_00 = param0;
    v0->unk_08 = param1;

    ManagedSprite_GetPositionXY(param0->unk_0C.unk_A8[param1], &v0->unk_0C, &v0->unk_0E);

    switch (param2) {
    case 0:
    default:
        v0->unk_18 = 1;
        v0->unk_1C_val3.unk_08 = -0x200;
        v0->unk_1C_val3.unk_0A = -0x200;
        SysTask_Start(ov17_02241CF0, v0, 40000);
        break;
    case 1:
        SysTask_Start(ov17_02241C2C, v0, 40000);
        break;
    case 2:
        v0->unk_1C_val3.unk_08 = -0x300;
        SysTask_Start(ov17_02241CF0, v0, 40000);
        break;
    case 3:
        v0->unk_1C_val3.unk_08 = -0x400;
        SysTask_Start(ov17_02241CF0, v0, 40000);
        break;
    case 4:
        v0->unk_1C_val3.unk_08 = -0x480;
        SysTask_Start(ov17_02241CF0, v0, 40000);
        break;
    case 5:
        v0->unk_1C_val3.unk_08 = -0x280;
        SysTask_Start(ov17_02241CF0, v0, 40000);
        break;
    case 6:
        v0->unk_1C_val3.unk_08 = -0x100;
        SysTask_Start(ov17_02241CF0, v0, 40000);
        break;
    }
}

void ov17_02241C2C(SysTask *param0, void *param1)
{
    UnkStruct_ov17_02241B3C *v0 = param1;

    switch (v0->unk_0A) {
    case 0:
        v0->unk_10 = v0->unk_0C * 0x100;
        v0->unk_14 = v0->unk_0E * 0x100;
        v0->unk_0A++;
    case 1:
        if (v0->unk_18 & 1) {
            v0->unk_10 = v0->unk_0C * 0x100 + 0x200;
        } else {
            v0->unk_10 = v0->unk_0C * 0x100 - 0x200;
        }

        v0->unk_18++;

        if (v0->unk_18 > 4) {
            v0->unk_10 = v0->unk_0C * 0x100;
            v0->unk_18 = 0;
            v0->unk_0A++;
        }
        break;
    case 2:
        v0->unk_09++;

        if (v0->unk_09 > 15) {
            v0->unk_09 = 0;
            v0->unk_0A++;
        }
        break;
    default:
        *(v0->unk_04) = 1;
        Heap_Free(param1);
        SysTask_Done(param0);
        return;
    }

    ManagedSprite_SetPositionXY(v0->unk_00->unk_0C.unk_A8[v0->unk_08], v0->unk_10 / 0x100, v0->unk_14 / 0x100);
}

void ov17_02241CF0(SysTask *param0, void *param1)
{
    UnkStruct_ov17_02241B3C *v0 = param1;

    switch (v0->unk_0A) {
    case 0:
        v0->unk_10 = v0->unk_0C * 0x100;
        v0->unk_14 = v0->unk_0E * 0x100;
        v0->unk_0A++;
    case 1:
        v0->unk_14 += v0->unk_1C_val3.unk_08;
        v0->unk_1C_val3.unk_08 += (0x100 / 2);

        if (v0->unk_14 >= v0->unk_0E * 0x100) {
            v0->unk_14 = v0->unk_0E * 0x100;

            if (v0->unk_18 > 0) {
                v0->unk_1C_val3.unk_08 = v0->unk_1C_val3.unk_0A;
                v0->unk_18--;
                v0->unk_0A--;
            } else {
                v0->unk_0A++;
            }
        }

        ManagedSprite_SetPositionXY(v0->unk_00->unk_0C.unk_A8[v0->unk_08], v0->unk_10 / 0x100, v0->unk_14 / 0x100);
        break;
    default:
        *(v0->unk_04) = 1;
        Heap_Free(param1);
        SysTask_Done(param0);
        return;
    }
}

void ov17_02241D94(UnkStruct_ov17_0223F88C *param0, int param1, NARC *param2);

void ov17_02241E24(UnkStruct_ov17_0223F88C *param0);

void ov17_02241E58(SpriteSystem *param0, SpriteManager *param1, NARC *param2);

void ov17_02241EA4(SpriteManager *param0);

static inline void inline_ov17_02241EC4(UnkStruct_ov17_0223F88C *param0, int param1, int param2)
{
    if (param0->unk_C4[param1][param2] != NULL) {
        Sprite_DeleteAndFreeResources(param0->unk_C4[param1][param2]);
        param0->unk_C4[param1][param2] = NULL;
    }
}

void ov17_02241EC4(UnkStruct_ov17_0223F88C *param0, int param1);

void ov17_02241EF0(UnkStruct_ov17_0223F88C *param0);

ManagedSprite *ov17_02241F08(SpriteSystem *param0, SpriteManager *param1, int param2, int param3);

void ov17_02241F34(UnkStruct_ov17_0223F88C *param0, int param1, int param2, int param3);

void ov17_02242048(ManagedSprite *param0);

void ov17_0224207C(SysTask *param0, void *param1);

void ov17_02242154(SpriteSystem *param0, SpriteManager *param1, NARC *param2);

void ov17_022421E0(SpriteManager *param0);

static inline void inline_ov17_0224221C(UnkStruct_ov17_0223F88C *param0, int param1, int param2)
{
    Sprite_DeleteAndFreeResources(param0->unk_124[param1][param2]);
    param0->unk_124[param1][param2] = NULL;
}

void ov17_0224221C(UnkStruct_ov17_0223F88C *param0, int param1);

void ov17_02242248(UnkStruct_ov17_0223F88C *param0);

ManagedSprite *ov17_02242260(SpriteSystem *param0, SpriteManager *param1, int param2, int param3);

ManagedSprite *ov17_0224228C(SpriteSystem *param0, SpriteManager *param1, int param2, int param3);

void ov17_022422B8(SysTask *param0, void *param1);

BOOL ov17_022424A8(UnkStruct_ov17_0223F88C *param0, int param1);

void ov17_022424D4(UnkStruct_ov17_0223F88C *param0, int param1, int param2);

void ov17_0224262C(UnkStruct_ov17_02246F24 *param0, GXOamMode param1, int param2);

void ov17_022426E8(UnkStruct_ov17_02246F24 *param0, int param1, u8 *param2);

void ov17_02242720(SysTask *param0, void *param1);

void ov17_02242884(SysTask *param0, void *param1);

void ov17_0224290C(UnkStruct_ov17_02246F24 *param0, int param1, const UnkStruct_ov17_022449B8 *param2, const void *param3);

void ov17_02242DA8(UnkStruct_ov17_02246F24 *param0);

void ov17_02242DC0(UnkStruct_ov17_02246F24 *param0, MessageLoader *messageLoader, u32 messageID, int param3, const UnkStruct_ov17_022449B8 *param4, const void *param5, BOOL useInstantText);

void ov17_02242E5C(UnkStruct_ov17_02246F24 *param0, enum ActingCompetitionMessagesID actingMessagesID, const UnkStruct_ov17_022449B8 *param2, const void *param3);

void ov17_02242E9C(UnkStruct_ov17_02246F24 *param0, int contestMoveEffect, int param2, const UnkStruct_ov17_022449B8 *param3, const void *param4);

int ov17_02242ECC(UnkStruct_ov17_02246F24 *param0);

void ov17_02242EE4(UnkStruct_ov17_02246F24 *param0, int contestantID);

void ov17_02242FA4(UnkStruct_ov17_02246F24 *param0);

void ov17_02242FC0(UnkStruct_ov17_02246F24 *param0);

void ov17_02242FE8(UnkStruct_ov17_02246F24 *param0);

void ov17_02243040(SpriteSystem *param0, SpriteManager *param1, NARC *param2);

void ov17_0224308C(SpriteManager *param0);

void ov17_022430AC(UnkStruct_ov17_0223F88C *param0, int param1, int param2);

void ov17_022430F8(UnkStruct_ov17_0223F88C *param0);

void ov17_02243120(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_022449B8 *param1, int contestantID);

u32 ov17_0224314C(int param0, int param1, UnkStruct_ov17_022449B8 *param2);

int ov17_02243174(int param0);

void ov17_022431A0(UnkStruct_ov17_02246F24 *param0, int param1, u8 param2, int param3, int param4, u8 *param5);

void ov17_022431E8(SysTask *param0, void *param1);

void ov17_0224331C(UnkStruct_ov17_02246F24 *param0, int param1, int param2, u8 *param3, UnkStruct_ov17_0224145C *param4);

void ov17_022434E0(SysTask *param0, void *param1);

UnkStruct_ov17_0224365C *ov17_0224365C(UnkStruct_ov17_02246F24 *param0, int param1);

void ov17_02243690(UnkStruct_ov17_0224365C *param0);

void ov17_022436A4(SysTask *param0, void *param1);

void ov17_022436D0(UnkStruct_ov17_02246F24 *param0, int param1, int param2, int param3, u8 *param4);

void ov17_02243750(SysTask *param0, void *param1);

u32 Contest_GetActingCompetitionMessageIntroAnnouncement(enum PokemonContestType contestType);

u32 Contest_GetActingCompetitionMessageGoodMoveType(enum PokemonContestType contestType);

u32 Contest_GetActingCompetitionMessageBadMoveType(enum PokemonContestType contestType);

void ov17_022439C8(Contest *param0, int contestantID, enum Move moveID, UnkStruct_ov17_022439C8 *param3);

BOOL ov17_02243A98(UnkStruct_ov17_022472F8 *param0, int contestantID, int moveID);
