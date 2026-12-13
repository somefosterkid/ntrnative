#include "overlay010/ov10_0221F800.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/font_oam.h"
#include "struct_decls/struct_02012744_decl.h"
#include "struct_defs/struct_020127E8.h"

#include "applications/party_menu/main.h"
#include "applications/pokemon_summary_screen/main.h"
#include "battle/battle_main.h"

#include "bag.h"
#include "bg_window.h"
#include "camera.h"
#include "comm_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "font.h"
#include "font_special_chars.h"
#include "g3d_pipeline.h"
#include "game_options.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "item.h"
#include "journal.h"
#include "map_header.h"
#include "math_util.h"
#include "menu.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
#include "palette.h"
#include "particle_system.h"
#include "party.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task_extensions.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "trainer_data.h"
#include "trainer_info.h"
#include "unk_02012744.h"
#include "unk_0202419C.h"
#include "unk_0202F1D4.h"
#include "unk_020363E8.h"
#include "unk_0208C098.h"
#include "vram_transfer.h"

typedef struct UnkStruct_ov10_0221FB28_t UnkStruct_ov10_0221FB28;
typedef u8 (*UnkFuncPtr_ov10_02222AD0)(UnkStruct_ov10_0221FB28 *);

typedef struct {
    u32 unk_00;
    u16 unk_04;
    u16 unk_06;
    u16 unk_08;
    u16 unk_0A;
    u8 unk_0C;
    u8 unk_0D;
    u8 unk_0E;
    u8 unk_0F;
    u8 unk_10;
    u8 unk_11;
    u32 unk_14;
} UnkStruct_ov10_0221FB28_sub1;

typedef struct UnkStruct_ov10_0221FB28_t {
    TrainerIntroData *trainerIntroData;
    const UnkFuncPtr_ov10_02222AD0 *unk_04;
    PaletteData *unk_08;
    BgConfig *unk_0C;
    Window unk_10[24];
    SpriteSystem *unk_190;
    SpriteManager *unk_194;
    ManagedSprite *unk_198[30];
    u32 unk_210;
    UnkStruct_ov10_0221FB28_sub1 unk_214[6];
    u16 unk_298[96];
    u16 unk_358[96];
    u16 unk_418[96];
    u16 unk_4D8[48];
    u16 unk_538[2][384];
    UnkStruct_02012744 *unk_B38;
    FontOAM *unk_B3C[4];
    G3DPipelineBuffers *unk_B4C;
    ParticleSystem *unk_B50;
    void *unk_B54;
    u8 unk_B58[4];
    u8 unk_B5C[4];
    u8 unk_B60[4];
    u8 unk_B64[4];
    s32 unk_B68;
    s16 unk_B6C;
    s16 unk_B6E;
    s8 unk_B70;
    s8 unk_B71;
    u8 unk_B72;
    u8 unk_B73;
    u8 unk_B74;
    u8 unk_B75;
    u8 unk_B76;
    u16 unk_B78;
    u16 unk_B7A;
    Window unk_B7C;
    Window unk_B8C;
    GXBG0As unk_B9C;
    MessageLoader *unk_BA0;
    StringTemplate *unk_BA4;
    String *unk_BA8;
    int unk_BAC;
    int unk_BB0;
    Menu *unk_BB4;
    void *unk_BB8;
    int unk_BBC;
    int unk_BC0;
    BOOL unk_BC4;
};

void ov10_0221F870(SysTask *param0, void *param1);
static void ov10_0221F900(void);
u8 ov10_0221FB28(UnkStruct_ov10_0221FB28 *param0);
u8 ov10_0221FE10(UnkStruct_ov10_0221FB28 *param0);
u8 ov10_0221FE48(UnkStruct_ov10_0221FB28 *param0);
u8 ov10_02220014(UnkStruct_ov10_0221FB28 *param0);
u8 ov10_02220228(UnkStruct_ov10_0221FB28 *param0);
u8 ov10_02220350(UnkStruct_ov10_0221FB28 *param0);
u8 ov10_02220360(UnkStruct_ov10_0221FB28 *param0);
u8 ov10_022203A0(UnkStruct_ov10_0221FB28 *param0);
u8 ov10_022203BC(UnkStruct_ov10_0221FB28 *param0);
u8 ov10_022204C0(UnkStruct_ov10_0221FB28 *param0);
u8 ov10_02220A34(UnkStruct_ov10_0221FB28 *param0);
u8 ov10_02220A50(SysTask *param0, UnkStruct_ov10_0221FB28 *param1);
u8 ov10_022205F4(UnkStruct_ov10_0221FB28 *param0);
u8 ov10_02220604(UnkStruct_ov10_0221FB28 *param0);
u8 ov10_02220698(UnkStruct_ov10_0221FB28 *param0);
u8 ov10_022206D8(UnkStruct_ov10_0221FB28 *param0);
static u8 ov10_0222094C(UnkStruct_ov10_0221FB28 *param0);
u8 ov10_0221FC78(UnkStruct_ov10_0221FB28 *param0);
u8 ov10_0221FD00(UnkStruct_ov10_0221FB28 *param0);
u8 ov10_0221FBFC(UnkStruct_ov10_0221FB28 *param0);
u8 ov10_022209E0(UnkStruct_ov10_0221FB28 *param0);
BOOL ov10_02220AD0(void);
void ov10_02220B00(UnkStruct_ov10_0221FB28 *param0, SpriteResourceCapacities *param1, int param2);
ManagedSprite *ov10_02220BA0(UnkStruct_ov10_0221FB28 *param0, const u32 *param1);
void ov10_02220BE8(UnkStruct_ov10_0221FB28 *param0);
void ov10_02220C2C(UnkStruct_ov10_0221FB28 *param0);
void ov10_02220C64(void *param0);
static void ov10_02220C94(UnkStruct_ov10_0221FB28 *param0, GXBG0As param1, int param2);
static void ov10_02220E30(UnkStruct_ov10_0221FB28 *param0);
static void ov10_02220E70(UnkStruct_ov10_0221FB28 *param0);
static void ov10_02221004(void);
void ov10_0222101C(UnkStruct_ov10_0221FB28 *param0);
void ov10_022214A0(UnkStruct_ov10_0221FB28 *param0, int param1, int param2);
void ov10_022210F4(UnkStruct_ov10_0221FB28 *param0);
void ov10_02221188(UnkStruct_ov10_0221FB28 *param0, u8 param1, s16 param2, s16 param3);
void ov10_022212AC(UnkStruct_ov10_0221FB28 *param0);
void ov10_022213B8(UnkStruct_ov10_0221FB28 *param0);
void ov10_02221440(UnkStruct_ov10_0221FB28 *param0, u32 param1, s16 param2, s16 param3);
void ov10_0222146C(UnkStruct_ov10_0221FB28 *param0);
void ov10_022217CC(UnkStruct_ov10_0221FB28 *param0);
int ov10_022218BC(UnkStruct_ov10_0221FB28 *param0);
void ov10_022218F4(UnkStruct_ov10_0221FB28 *param0);
void ov10_02221588(UnkStruct_ov10_0221FB28 *param0);
void ov10_0222166C(UnkStruct_ov10_0221FB28 *param0);
void ov10_022216E0(UnkStruct_ov10_0221FB28 *param0);
void ov10_02221970(UnkStruct_ov10_0221FB28 *param0);
void ov10_02221A10(UnkStruct_ov10_0221FB28 *param0);
void ov10_02221A3C(UnkStruct_ov10_0221FB28 *param0);
void ov10_02222050(UnkStruct_ov10_0221FB28 *param0);
void ov10_02221E58(UnkStruct_ov10_0221FB28 *param0);
void ov10_02221AE4(UnkStruct_ov10_0221FB28 *param0);
void ov10_02221C14(UnkStruct_ov10_0221FB28 *param0);
void ov10_02221C48(UnkStruct_ov10_0221FB28 *param0, u8 param1);
void ov10_022223C0(UnkStruct_ov10_0221FB28 *param0);
void ov10_022223E8(UnkStruct_ov10_0221FB28 *param0);
void ov10_02222720(UnkStruct_ov10_0221FB28 *param0);
void ov10_022220B4(UnkStruct_ov10_0221FB28 *param0);
void ov10_0222216C(UnkStruct_ov10_0221FB28 *param0);
void ov10_02222208(UnkStruct_ov10_0221FB28 *param0);
void ov10_022222A4(UnkStruct_ov10_0221FB28 *param0);
void ov10_02222340(UnkStruct_ov10_0221FB28 *param0, s16 param1);
u32 ov10_02221928(u32 param0, BOOL param1);
u32 ov10_0222194C(u32 param0, BOOL param1);
void ov10_022227A4(TrainerIntroData *trainerIntroData);
static u8 ov10_02220700(UnkStruct_ov10_0221FB28 *param0);
static u8 ov10_022208B0(UnkStruct_ov10_0221FB28 *param0);
static void ov10_02220F1C(UnkStruct_ov10_0221FB28 *param0);
static void ov10_02220DCC(UnkStruct_ov10_0221FB28 *param0);
static void ov10_02220DFC(UnkStruct_ov10_0221FB28 *param0);
static void ov10_022229D4(UnkStruct_ov10_0221FB28 *param0);
static void ov10_0221F930(UnkStruct_ov10_0221FB28 *param0);
static BOOL ov10_02222A08(UnkStruct_ov10_0221FB28 *param0);
static void ov10_02222A28(UnkStruct_ov10_0221FB28 *param0);
static void ov10_02222A48(UnkStruct_ov10_0221FB28 *param0);

extern const u32 Unk_ov10_02222DB4[14][7];

extern const UnkFuncPtr_ov10_02222AD0 Unk_ov10_02222AD0[5];

extern const UnkFuncPtr_ov10_02222AD0 Unk_ov10_02222AA8[5];

extern const UnkFuncPtr_ov10_02222AD0 Unk_ov10_02222CA8[19];

extern const UnkFuncPtr_ov10_02222AD0 Unk_ov10_02222C38[13];

extern const u8 Unk_ov10_02222A7C[6][2];

extern const WindowTemplate Unk_ov10_02222CF4[24];

extern const u8 Unk_ov10_02222A70[6][2];

extern const u8 Unk_ov10_02222C6C[6][10];

extern const u32 Unk_ov10_02222F3C[30][7];

extern const WindowTemplate Unk_ov10_02222A68;

void ov10_0221F800(TrainerIntroData *trainerIntroData);

void ov10_0221F870(SysTask *param0, void *param1);

void ov10_0221F900(void);

void ov10_0221F930(UnkStruct_ov10_0221FB28 *param0);

u8 ov10_0221FB28(UnkStruct_ov10_0221FB28 *param0);

u8 ov10_0221FBFC(UnkStruct_ov10_0221FB28 *param0);

u8 ov10_0221FC78(UnkStruct_ov10_0221FB28 *param0);

u8 ov10_0221FD00(UnkStruct_ov10_0221FB28 *param0);

u8 ov10_0221FE10(UnkStruct_ov10_0221FB28 *param0)
{
    if (IsScreenFadeDone() == FALSE) {
        return 0;
    }

    if (param0->unk_B75 == param0->unk_B76) {
        param0->unk_B76 = 0;
        return 1;
    }

    param0->unk_B76++;
    return 0;
}

u8 ov10_0221FE48(UnkStruct_ov10_0221FB28 *param0)
{
    if (Bg_GetXOffset(param0->unk_0C, 3) <= 24) {
        param0->unk_B76 = 0;
        param0->unk_B6C = 0;
        param0->unk_B6E = 0;

        Bg_ScheduleScroll(param0->unk_0C, 3, 0, 24);
        Bg_ScheduleScroll(param0->unk_0C, 2, 0, -24);

        ov10_02221188(param0, 0, 0, 0);
        ov10_02221188(param0, 1, 0, 0);
        ov10_02221188(param0, 2, 0, 0);
        ov10_02221188(param0, 3, 0, 0);
        ov10_02221440(param0, 0, 0, 0);
        ov10_02221440(param0, 1, 0, 0);
        ov10_02221440(param0, 2, 0, 0);
        ov10_02221440(param0, 3, 0, 0);

        return 1;
    }

    Bg_ScheduleScroll(param0->unk_0C, 3, 2, param0->unk_B68);
    Bg_ScheduleScroll(param0->unk_0C, 2, 1, param0->unk_B68);

    param0->unk_B76++;

    ov10_02221188(param0, 0, param0->unk_B68 * param0->unk_B76 - 256, 0);
    ov10_02221188(param0, 1, param0->unk_B68 * param0->unk_B76 - 256, 0);
    ov10_02221188(param0, 2, 256 - param0->unk_B68 * param0->unk_B76, 0);
    ov10_02221188(param0, 3, 256 - param0->unk_B68 * param0->unk_B76, 0);
    ov10_02221440(param0, 0, param0->unk_B68 * param0->unk_B76 - 256, 0);
    ov10_02221440(param0, 1, param0->unk_B68 * param0->unk_B76 - 256, 0);
    ov10_02221440(param0, 2, 256 - param0->unk_B68 * param0->unk_B76, 0);
    ov10_02221440(param0, 3, 256 - param0->unk_B68 * param0->unk_B76, 0);

    return 0;
}

u8 ov10_02220014(UnkStruct_ov10_0221FB28 *param0)
{
    s16 v0, v1;

    if ((ov10_022218BC(param0) == 0) && (param0->unk_B76 > 24)) {
        param0->unk_B76 = 0;
        return 1;
    }

    if (param0->unk_B76 == 0) {
        if (param0->trainerIntroData->mode == 1) {
            Sound_PlayEffect(SEQ_SE_DP_VSDEMO01_sseq);
        } else {
            Sound_PlayEffect(SEQ_SE_DP_GASHIN_sseq);
        }
    }

    if (param0->unk_B76 == 24) {
        Bg_ScheduleScroll(param0->unk_0C, 3, 0, 24);
        Bg_ScheduleScroll(param0->unk_0C, 2, 0, -24);
        Bg_ScheduleScroll(param0->unk_0C, 3, 3, 0);
        Bg_ScheduleScroll(param0->unk_0C, 2, 3, 0);

        ov10_02221188(param0, 0, 0, 0);
        ov10_02221188(param0, 1, 0, 0);
        ov10_02221188(param0, 2, 0, 0);
        ov10_02221188(param0, 3, 0, 0);

        ov10_02221440(param0, 0, 0, 0);
        ov10_02221440(param0, 1, 0, 0);
        ov10_02221440(param0, 2, 0, 0);
        ov10_02221440(param0, 3, 0, 0);
    } else if (param0->unk_B76 < 24) {
        v0 = (LCRNG_Next() % param0->unk_B70) - (param0->unk_B70 / 2);
        v1 = (LCRNG_Next() % param0->unk_B71) - (param0->unk_B71 / 2);

        if (((v0 < 0) && (param0->unk_B6C < 0)) || ((v0 > 0) && (param0->unk_B6C > 0))) {
            v0 *= -1;
        }

        if (((v1 < 0) && (param0->unk_B6E < 0)) || ((v1 > 0) && (param0->unk_B6E > 0))) {
            v1 *= -1;
        }

        Bg_ScheduleScroll(param0->unk_0C, 3, 0, 24 + v0);
        Bg_ScheduleScroll(param0->unk_0C, 2, 0, -24 + v0);
        Bg_ScheduleScroll(param0->unk_0C, 3, 3, v1);
        Bg_ScheduleScroll(param0->unk_0C, 2, 3, v1);

        ov10_02221188(param0, 0, v0, v1);
        ov10_02221188(param0, 1, v0, v1);
        ov10_02221188(param0, 2, v0, v1);
        ov10_02221188(param0, 3, v0, v1);

        ov10_02221440(param0, 0, v0, v1);
        ov10_02221440(param0, 1, v0, v1);
        ov10_02221440(param0, 2, v0, v1);
        ov10_02221440(param0, 3, v0, v1);

        param0->unk_B6C = v0;
        param0->unk_B6E = v1;
    }

    param0->unk_B76++;

    return 0;
}

u8 ov10_02220228(UnkStruct_ov10_0221FB28 *param0)
{
    if (param0->unk_B76 == 8) {
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_WHITE, 6, 1, param0->trainerIntroData->heapID);
    }

    if ((param0->unk_B76 >= 8) && (IsScreenFadeDone() == TRUE)) {
        param0->unk_B73 = 2;
        return 1;
    }

    if (param0->unk_B76 == 0) {
        Sound_PlayEffect(SEQ_SE_DP_VSDEMO05_sseq);
    }

    Bg_ScheduleScroll(param0->unk_0C, 3, 1, 16);
    Bg_ScheduleScroll(param0->unk_0C, 2, 2, 16);

    param0->unk_B76++;

    ov10_02221188(param0, 0, -16 * param0->unk_B76, 0);
    ov10_02221188(param0, 1, -16 * param0->unk_B76, 0);
    ov10_02221188(param0, 2, 16 * param0->unk_B76, 0);
    ov10_02221188(param0, 3, 16 * param0->unk_B76, 0);

    ov10_02221440(param0, 0, -16 * param0->unk_B76, 0);
    ov10_02221440(param0, 1, -16 * param0->unk_B76, 0);
    ov10_02221440(param0, 2, 16 * param0->unk_B76, 0);
    ov10_02221440(param0, 3, 16 * param0->unk_B76, 0);

    return 0;
}

u8 ov10_02220350(UnkStruct_ov10_0221FB28 *param0)
{
    param0->unk_B75 = 16;
    return 2;
}

u8 ov10_02220360(UnkStruct_ov10_0221FB28 *param0)
{
    if (ov10_02220AD0() == 1) {
        if (param0->trainerIntroData->battleResult == 1) {
            param0->unk_B72 = 0;
        } else {
            param0->unk_B72 = 1;
        }
    } else {
        if (param0->trainerIntroData->battleResult == 1) {
            param0->unk_B72 = 1;
        } else {
            param0->unk_B72 = 0;
        }
    }

    return 2;
}

u8 ov10_022203A0(UnkStruct_ov10_0221FB28 *param0)
{
    if (param0->unk_B72 == 0) {
        return ov10_022203BC(param0);
    }

    return ov10_022204C0(param0);
}

u8 ov10_022203BC(UnkStruct_ov10_0221FB28 *param0)
{
    Bg_ScheduleScroll(param0->unk_0C, 2, 2, Unk_ov10_02222A7C[param0->unk_B76][0]);
    Bg_ScheduleScroll(param0->unk_0C, 3, 2, Unk_ov10_02222A7C[param0->unk_B76][0]);
    ov10_02221188(param0, 0, Unk_ov10_02222A7C[param0->unk_B76][1], 0);
    ov10_02221188(param0, 1, Unk_ov10_02222A7C[param0->unk_B76][1], 0);
    ov10_02221188(param0, 2, Unk_ov10_02222A7C[param0->unk_B76][1], 0);
    ov10_02221188(param0, 3, Unk_ov10_02222A7C[param0->unk_B76][1], 0);
    ov10_02221440(param0, 0, Unk_ov10_02222A7C[param0->unk_B76][1], 0);
    ov10_02221440(param0, 1, Unk_ov10_02222A7C[param0->unk_B76][1], 0);
    ov10_02221440(param0, 2, Unk_ov10_02222A7C[param0->unk_B76][1], 0);
    ov10_02221440(param0, 3, Unk_ov10_02222A7C[param0->unk_B76][1], 0);

    if (param0->unk_B76 == 0) {
        Sound_PlayEffect(SEQ_SE_DP_DODON_sseq);
    }

    if (param0->unk_B76 == 5) {
        param0->unk_B76 = 0;
        return 1;
    } else {
        param0->unk_B76++;
    }

    return 0;
}

u8 ov10_022204C0(UnkStruct_ov10_0221FB28 *param0)
{
    Bg_ScheduleScroll(param0->unk_0C, 2, 1, Unk_ov10_02222A7C[param0->unk_B76][0]);
    Bg_ScheduleScroll(param0->unk_0C, 3, 1, Unk_ov10_02222A7C[param0->unk_B76][0]);

    ov10_02221188(param0, 0, -Unk_ov10_02222A7C[param0->unk_B76][1], 0);
    ov10_02221188(param0, 1, -Unk_ov10_02222A7C[param0->unk_B76][1], 0);
    ov10_02221188(param0, 2, -Unk_ov10_02222A7C[param0->unk_B76][1], 0);
    ov10_02221188(param0, 3, -Unk_ov10_02222A7C[param0->unk_B76][1], 0);
    ov10_02221440(param0, 0, -Unk_ov10_02222A7C[param0->unk_B76][1], 0);
    ov10_02221440(param0, 1, -Unk_ov10_02222A7C[param0->unk_B76][1], 0);
    ov10_02221440(param0, 2, -Unk_ov10_02222A7C[param0->unk_B76][1], 0);
    ov10_02221440(param0, 3, -Unk_ov10_02222A7C[param0->unk_B76][1], 0);

    if (param0->unk_B76 == 0) {
        Sound_PlayEffect(SEQ_SE_DP_DODON_sseq);
    }

    if (param0->unk_B76 == 5) {
        param0->unk_B76 = 0;
        return 1;
    } else {
        param0->unk_B76++;
    }

    return 0;
}

u8 ov10_022205F4(UnkStruct_ov10_0221FB28 *param0)
{
    param0->unk_B75 = 16;
    return 2;
}

u8 ov10_02220604(UnkStruct_ov10_0221FB28 *param0);

u8 ov10_02220698(UnkStruct_ov10_0221FB28 *param0);

u8 ov10_022206D8(UnkStruct_ov10_0221FB28 *param0);

u8 ov10_02220700(UnkStruct_ov10_0221FB28 *param0);

u8 ov10_022208B0(UnkStruct_ov10_0221FB28 *param0);

u8 ov10_0222094C(UnkStruct_ov10_0221FB28 *param0);

u8 ov10_022209E0(UnkStruct_ov10_0221FB28 *param0);

u8 ov10_02220A34(UnkStruct_ov10_0221FB28 *param0);

u8 ov10_02220A50(SysTask *param0, UnkStruct_ov10_0221FB28 *param1);

BOOL ov10_02220AD0(void);

void ov10_02220B00(UnkStruct_ov10_0221FB28 *param0, SpriteResourceCapacities *param1, int param2);

ManagedSprite *ov10_02220BA0(UnkStruct_ov10_0221FB28 *param0, const u32 *param1);

void ov10_02220BE8(UnkStruct_ov10_0221FB28 *param0);

void ov10_02220C2C(UnkStruct_ov10_0221FB28 *param0);

void ov10_02220C64(void *param0);

void ov10_02220C94(UnkStruct_ov10_0221FB28 *param0, GXBG0As param1, int param2);

void ov10_02220DCC(UnkStruct_ov10_0221FB28 *param0);

void ov10_02220DFC(UnkStruct_ov10_0221FB28 *param0);

void ov10_02220E30(UnkStruct_ov10_0221FB28 *param0);

void ov10_02220E70(UnkStruct_ov10_0221FB28 *param0);

void ov10_02220F1C(UnkStruct_ov10_0221FB28 *param0);

void ov10_02221004(void);

void ov10_0222101C(UnkStruct_ov10_0221FB28 *param0);

void ov10_022210F4(UnkStruct_ov10_0221FB28 *param0);

void ov10_02221188(UnkStruct_ov10_0221FB28 *param0, u8 param1, s16 param2, s16 param3);

void ov10_022211F0(UnkStruct_ov10_0221FB28 *param0, Party *param1, u16 param2, u16 param3);

void ov10_022212AC(UnkStruct_ov10_0221FB28 *param0);

void ov10_0222130C(UnkStruct_ov10_0221FB28 *param0, u32 param1, String *param2);

void ov10_022213B8(UnkStruct_ov10_0221FB28 *param0);

void ov10_02221440(UnkStruct_ov10_0221FB28 *param0, u32 param1, s16 param2, s16 param3);

void ov10_0222146C(UnkStruct_ov10_0221FB28 *param0);

void ov10_022214A0(UnkStruct_ov10_0221FB28 *param0, int param1, int param2);

void ov10_02221588(UnkStruct_ov10_0221FB28 *param0);

void ov10_0222166C(UnkStruct_ov10_0221FB28 *param0);

void ov10_022216E0(UnkStruct_ov10_0221FB28 *param0);

void ov10_022217CC(UnkStruct_ov10_0221FB28 *param0);

int ov10_022218BC(UnkStruct_ov10_0221FB28 *param0);

void ov10_022218F4(UnkStruct_ov10_0221FB28 *param0);

u32 ov10_02221928(u32 param0, BOOL param1);

u32 ov10_0222194C(u32 param0, BOOL param1);

void ov10_02221970(UnkStruct_ov10_0221FB28 *param0);

void ov10_02221A10(UnkStruct_ov10_0221FB28 *param0);

void ov10_02221A3C(UnkStruct_ov10_0221FB28 *param0);

void ov10_02221AE4(UnkStruct_ov10_0221FB28 *param0);

void ov10_02221BC8(UnkStruct_ov10_0221FB28 *param0, u16 *param1, u8 param2);

void ov10_02221C14(UnkStruct_ov10_0221FB28 *param0);

void ov10_02221C48(UnkStruct_ov10_0221FB28 *param0, u8 param1);

void ov10_02221D14(UnkStruct_ov10_0221FB28 *param0, Party *param1, u8 param2);

void ov10_02221E58(UnkStruct_ov10_0221FB28 *param0);

u8 ov10_02221E84(UnkStruct_ov10_0221FB28 *param0, u32 param1);

void ov10_02221EEC(UnkStruct_ov10_0221FB28 *param0, u32 param1);

void ov10_02222050(UnkStruct_ov10_0221FB28 *param0);

void ov10_022220B4(UnkStruct_ov10_0221FB28 *param0);

void ov10_0222216C(UnkStruct_ov10_0221FB28 *param0);

void ov10_02222208(UnkStruct_ov10_0221FB28 *param0);

void ov10_022222A4(UnkStruct_ov10_0221FB28 *param0);

void ov10_02222340(UnkStruct_ov10_0221FB28 *param0, s16 param1);

void ov10_022223C0(UnkStruct_ov10_0221FB28 *param0);

void ov10_022223E8(UnkStruct_ov10_0221FB28 *param0);

void ov10_02222400(UnkStruct_ov10_0221FB28 *param0, MessageLoader *param1, FontSpecialCharsContext *param2, StringTemplate *param3, String *param4, u32 param5);

void ov10_022224F0(UnkStruct_ov10_0221FB28 *param0, MessageLoader *param1, FontSpecialCharsContext *param2, StringTemplate *param3, String *param4, u32 param5);

void ov10_02222528(UnkStruct_ov10_0221FB28 *param0, MessageLoader *param1, FontSpecialCharsContext *param2, StringTemplate *param3, String *param4, u32 param5);

void ov10_02222594(UnkStruct_ov10_0221FB28 *param0, u32 param1);

void ov10_02222684(UnkStruct_ov10_0221FB28 *param0, MessageLoader *param1, FontSpecialCharsContext *param2, StringTemplate *param3, String *param4, u32 param5);

void ov10_02222720(UnkStruct_ov10_0221FB28 *param0);

void ov10_022227A4(TrainerIntroData *trainerIntroData);

void ov10_022229D4(UnkStruct_ov10_0221FB28 *param0);

BOOL ov10_02222A08(UnkStruct_ov10_0221FB28 *param0);

void ov10_02222A28(UnkStruct_ov10_0221FB28 *param0);

void ov10_02222A48(UnkStruct_ov10_0221FB28 *param0);
