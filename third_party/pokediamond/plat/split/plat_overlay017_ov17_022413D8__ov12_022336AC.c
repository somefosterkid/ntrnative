#define ErrorHandling_AssertFail GF_AssertFail
#define PokemonSprite_Delete sub_02007534
#define Pokemon_GetValue GetMonData
#define sub_02095484 sub_02082E64
#include "pch/global_pch.h"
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
static void ov17_02242720(SysTask *param0, void *param1);
static void ov17_02242884(SysTask *param0, void *param1);
static void ov17_022431E8(SysTask *param0, void *param1);
static void ov17_02242048(ManagedSprite *param0);
static void ov17_0224207C(SysTask *param0, void *param1);
static void ov17_02241C2C(SysTask *param0, void *param1);
static void ov17_02241CF0(SysTask *param0, void *param1);
static void ov17_022434E0(SysTask *param0, void *param1);
static void ov17_022436A4(SysTask *param0, void *param1);
static void ov17_02243750(SysTask *param0, void *param1);
static void ov17_022414C0(SysTask *param0, void *param1);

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






















































































BOOL IsFormSymmetrical(u32 species);

void ov12_022336AC(UnkStruct_ov17_0223F88C *param0, int contestantID)
{
    PokemonSprite_Delete(param0->unk_08[contestantID]);

    GF_ASSERT(param0->pokemonSpriteDataArray[contestantID].tiles != NULL);
    MI_CpuClear8(param0->pokemonSpriteDataArray[contestantID].tiles, (32 * 10 * 10));

    param0->unk_08[contestantID] = sub_02095484(param0->unk_04, contestantID, param0->unk_00->contestMons[contestantID], 0, &param0->pokemonSpriteDataArray[contestantID], HEAP_ID_21, (256 - 40) - 32 * contestantID, (104 + 8) - 32 * contestantID, -0x200);

    PokemonSprite_SetAttribute(param0->unk_08[contestantID], MON_SPRITE_HIDE, 1);
    PokemonSprite_SetAttribute(param0->unk_08[contestantID], MON_SPRITE_HIDE_2, 1);

    u32 species = Pokemon_GetValue(param0->unk_00->contestMons[contestantID], MON_DATA_SPECIES, NULL);

    if (IsFormSymmetrical(species) == TRUE) {
        PokemonSprite_SetAttribute(param0->unk_08[contestantID], MON_SPRITE_FLIP_H, 1);
    }
}

