#include "pch/global_pch.h"
#define ov10_0221F800 ov07_02211E60
#define ov10_0221F870 ov07_02211E94
#define ov10_0221FB28 ov07_02211F34
#define ov10_0221FBFC ov07_02212000
#define ov10_0221FC78 ov07_0221207C
#define ov10_0221FD00 ov07_022120FC
#define ov10_0221FE10 ov07_02212174
#define ov10_0221FE48 ov07_022121AC
#define ov10_02220014 ov07_02212378
#define ov10_02220228 ov07_0221258C
#define ov10_02220350 ov07_022126B4
#define ov10_02220360 ov07_022126C4
#define ov10_022203A0 ov07_02212704
#define ov10_022203BC ov07_02212720
#define ov10_022204C0 ov07_02212824
#define ov10_022205F4 ov07_02212958
#define ov10_02220604 ov07_02212968
#define ov10_02220698 ov07_022129FC
#define ov10_022206D8 ov07_02212A3C
#define ov10_022209E0 ov07_02212AF4
#define ov10_02220A34 ov07_02212B48
#define ov10_02220A50 ov07_02212B64
#define ov10_02220AD0 ov07_02212BD4
#define ov10_02220B00 ov07_02212C04
#define ov10_02220BA0 ov07_02212CA4
#define ov10_02220BE8 ov07_02212CEC
#define ov10_02220C2C ov07_02212D30
#define ov10_02220C64 ov07_02212D68
#define ov10_02220E30 ov07_02212E64
#define ov10_0222101C ov07_02212F44
#define ov10_022210F4 ov07_0221301C
#define ov10_02221188 ov07_0221309C
#define ov10_022211F0 ov07_02213104
#define ov10_022212AC ov07_022131C0
#define ov10_0222130C ov07_02213220
#define ov10_022213B8 ov07_022132CC
#define ov10_02221440 ov07_02213354
#define ov10_0222146C ov07_02213380
#define ov10_022214A0 ov07_022133B4
#define ov10_02221588 ov07_02213484
#define ov10_0222166C ov07_02213568
#define ov10_022216E0 ov07_022135C8
#define ov10_022217CC ov07_022136B4
#define ov10_022218BC ov07_022137A4
#define ov10_022218F4 ov07_022137DC
#define ov10_02221928 ov07_02213810
#define ov10_0222194C ov07_02213834
#define ov10_02221970 ov07_02213858
#define ov10_02221A10 ov07_022138F8
#define ov10_02221A3C ov07_02213924
#define ov10_02221AE4 ov07_022139BC
#define ov10_02221BC8 ov07_02213AA0
#define ov10_02221C14 ov07_02213AEC
#define ov10_02221C48 ov07_02213B20
#define ov10_02221D14 ov07_02213BEC
#define ov10_02221E58 ov07_02213D30
#define ov10_02221E84 ov07_02213D5C
#define ov10_02221EEC ov07_02213DC4
#define ov10_02222050 ov07_02213F28
#define ov10_022220B4 ov07_02213F8C
#define ov10_0222216C ov07_02214034
#define ov10_02222208 ov07_022140BC
#define ov10_022222A4 ov07_02214144
#define ov10_02222340 ov07_022141CC
#define ov10_022223C0 ov07_0221424C
#define ov10_022223E8 ov07_02214274
#define ov10_02222400 ov07_0221428C
#define ov10_022224F0 ov07_0221437C
#define ov10_02222528 ov07_022143FC
#define ov10_02222594 ov07_02214510
#define ov10_02222684 ov07_02214600
#define ov10_02222720 ov07_0221469C
#define ov10_022227A4 ov07_02214720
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

void ov07_02211E94(SysTask *param0, void *param1);
void ov10_0221F900(void);
u8 ov07_02211F34(UnkStruct_ov10_0221FB28 *param0);
u8 ov07_02212174(UnkStruct_ov10_0221FB28 *param0);
u8 ov07_022121AC(UnkStruct_ov10_0221FB28 *param0);
u8 ov07_02212378(UnkStruct_ov10_0221FB28 *param0);
u8 ov07_0221258C(UnkStruct_ov10_0221FB28 *param0);
u8 ov07_022126B4(UnkStruct_ov10_0221FB28 *param0);
u8 ov07_022126C4(UnkStruct_ov10_0221FB28 *param0);
u8 ov07_02212704(UnkStruct_ov10_0221FB28 *param0);
u8 ov07_02212720(UnkStruct_ov10_0221FB28 *param0);
u8 ov07_02212824(UnkStruct_ov10_0221FB28 *param0);
u8 ov07_02212B48(UnkStruct_ov10_0221FB28 *param0);
u8 ov07_02212B64(SysTask *param0, UnkStruct_ov10_0221FB28 *param1);
u8 ov07_02212958(UnkStruct_ov10_0221FB28 *param0);
u8 ov07_02212968(UnkStruct_ov10_0221FB28 *param0);
u8 ov07_022129FC(UnkStruct_ov10_0221FB28 *param0);
u8 ov07_02212A3C(UnkStruct_ov10_0221FB28 *param0);
u8 ov10_0222094C(UnkStruct_ov10_0221FB28 *param0);
u8 ov07_0221207C(UnkStruct_ov10_0221FB28 *param0);
u8 ov07_022120FC(UnkStruct_ov10_0221FB28 *param0);
u8 ov07_02212000(UnkStruct_ov10_0221FB28 *param0);
u8 ov07_02212AF4(UnkStruct_ov10_0221FB28 *param0);
BOOL ov07_02212BD4(void);
void ov07_02212C04(UnkStruct_ov10_0221FB28 *param0, SpriteResourceCapacities *param1, int param2);
ManagedSprite *ov07_02212CA4(UnkStruct_ov10_0221FB28 *param0, const u32 *param1);
void ov07_02212CEC(UnkStruct_ov10_0221FB28 *param0);
void ov07_02212D30(UnkStruct_ov10_0221FB28 *param0);
void ov07_02212D68(void *param0);
void ov10_02220C94(UnkStruct_ov10_0221FB28 *param0, GXBG0As param1, int param2);
void ov07_02212E64(UnkStruct_ov10_0221FB28 *param0);
void ov10_02220E70(UnkStruct_ov10_0221FB28 *param0);
void ov10_02221004(void);
void ov07_02212F44(UnkStruct_ov10_0221FB28 *param0);
void ov07_022133B4(UnkStruct_ov10_0221FB28 *param0, int param1, int param2);
void ov07_0221301C(UnkStruct_ov10_0221FB28 *param0);
void ov07_0221309C(UnkStruct_ov10_0221FB28 *param0, u8 param1, s16 param2, s16 param3);
void ov07_022131C0(UnkStruct_ov10_0221FB28 *param0);
void ov07_022132CC(UnkStruct_ov10_0221FB28 *param0);
void ov07_02213354(UnkStruct_ov10_0221FB28 *param0, u32 param1, s16 param2, s16 param3);
void ov07_02213380(UnkStruct_ov10_0221FB28 *param0);
void ov07_022136B4(UnkStruct_ov10_0221FB28 *param0);
int ov07_022137A4(UnkStruct_ov10_0221FB28 *param0);
void ov07_022137DC(UnkStruct_ov10_0221FB28 *param0);
void ov07_02213484(UnkStruct_ov10_0221FB28 *param0);
void ov07_02213568(UnkStruct_ov10_0221FB28 *param0);
void ov07_022135C8(UnkStruct_ov10_0221FB28 *param0);
void ov07_02213858(UnkStruct_ov10_0221FB28 *param0);
void ov07_022138F8(UnkStruct_ov10_0221FB28 *param0);
void ov07_02213924(UnkStruct_ov10_0221FB28 *param0);
void ov07_02213F28(UnkStruct_ov10_0221FB28 *param0);
void ov07_02213D30(UnkStruct_ov10_0221FB28 *param0);
void ov07_022139BC(UnkStruct_ov10_0221FB28 *param0);
void ov07_02213AEC(UnkStruct_ov10_0221FB28 *param0);
void ov07_02213B20(UnkStruct_ov10_0221FB28 *param0, u8 param1);
void ov07_0221424C(UnkStruct_ov10_0221FB28 *param0);
void ov07_02214274(UnkStruct_ov10_0221FB28 *param0);
void ov07_0221469C(UnkStruct_ov10_0221FB28 *param0);
void ov07_02213F8C(UnkStruct_ov10_0221FB28 *param0);
void ov07_02214034(UnkStruct_ov10_0221FB28 *param0);
void ov07_022140BC(UnkStruct_ov10_0221FB28 *param0);
void ov07_02214144(UnkStruct_ov10_0221FB28 *param0);
void ov07_022141CC(UnkStruct_ov10_0221FB28 *param0, s16 param1);
u32 ov07_02213810(u32 param0, BOOL param1);
u32 ov07_02213834(u32 param0, BOOL param1);
void ov07_02214720(TrainerIntroData *trainerIntroData);
u8 ov10_02220700(UnkStruct_ov10_0221FB28 *param0);
u8 ov10_022208B0(UnkStruct_ov10_0221FB28 *param0);
void ov10_02220F1C(UnkStruct_ov10_0221FB28 *param0);
void ov10_02220DCC(UnkStruct_ov10_0221FB28 *param0);
void ov10_02220DFC(UnkStruct_ov10_0221FB28 *param0);
void ov10_022229D4(UnkStruct_ov10_0221FB28 *param0);
void ov10_0221F930(UnkStruct_ov10_0221FB28 *param0);
BOOL ov10_02222A08(UnkStruct_ov10_0221FB28 *param0);
void ov10_02222A28(UnkStruct_ov10_0221FB28 *param0);
void ov10_02222A48(UnkStruct_ov10_0221FB28 *param0);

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

void ov07_02211E60(TrainerIntroData *trainerIntroData);

void ov07_02211E94(SysTask *param0, void *param1);

void ov10_0221F900(void);

void ov10_0221F930(UnkStruct_ov10_0221FB28 *param0);

u8 ov07_02211F34(UnkStruct_ov10_0221FB28 *param0);

u8 ov07_02212000(UnkStruct_ov10_0221FB28 *param0);

u8 ov07_0221207C(UnkStruct_ov10_0221FB28 *param0);

u8 ov07_022120FC(UnkStruct_ov10_0221FB28 *param0);

u8 ov07_02212174(UnkStruct_ov10_0221FB28 *param0);

u8 ov07_022121AC(UnkStruct_ov10_0221FB28 *param0);

u8 ov07_02212378(UnkStruct_ov10_0221FB28 *param0);

u8 ov07_0221258C(UnkStruct_ov10_0221FB28 *param0);

u8 ov07_022126B4(UnkStruct_ov10_0221FB28 *param0);

u8 ov07_022126C4(UnkStruct_ov10_0221FB28 *param0);

u8 ov07_02212704(UnkStruct_ov10_0221FB28 *param0);

u8 ov07_02212720(UnkStruct_ov10_0221FB28 *param0);

u8 ov07_02212824(UnkStruct_ov10_0221FB28 *param0);

u8 ov07_02212958(UnkStruct_ov10_0221FB28 *param0);

u8 ov07_02212968(UnkStruct_ov10_0221FB28 *param0);

u8 ov07_022129FC(UnkStruct_ov10_0221FB28 *param0);

u8 ov07_02212A3C(UnkStruct_ov10_0221FB28 *param0);

u8 ov10_02220700(UnkStruct_ov10_0221FB28 *param0);

u8 ov10_022208B0(UnkStruct_ov10_0221FB28 *param0);

u8 ov10_0222094C(UnkStruct_ov10_0221FB28 *param0);

u8 ov07_02212AF4(UnkStruct_ov10_0221FB28 *param0);

u8 ov07_02212B48(UnkStruct_ov10_0221FB28 *param0);

u8 ov07_02212B64(SysTask *param0, UnkStruct_ov10_0221FB28 *param1);

BOOL ov07_02212BD4(void);

void ov07_02212C04(UnkStruct_ov10_0221FB28 *param0, SpriteResourceCapacities *param1, int param2);

ManagedSprite *ov07_02212CA4(UnkStruct_ov10_0221FB28 *param0, const u32 *param1);

void ov07_02212CEC(UnkStruct_ov10_0221FB28 *param0);

void ov07_02212D30(UnkStruct_ov10_0221FB28 *param0);

void ov07_02212D68(void *param0);

void ov10_02220C94(UnkStruct_ov10_0221FB28 *param0, GXBG0As param1, int param2);

void ov10_02220DCC(UnkStruct_ov10_0221FB28 *param0);

void ov10_02220DFC(UnkStruct_ov10_0221FB28 *param0);

void ov07_02212E64(UnkStruct_ov10_0221FB28 *param0);

void ov10_02220E70(UnkStruct_ov10_0221FB28 *param0);

void ov10_02220F1C(UnkStruct_ov10_0221FB28 *param0);

void ov10_02221004(void);

void ov07_02212F44(UnkStruct_ov10_0221FB28 *param0);

void ov07_0221301C(UnkStruct_ov10_0221FB28 *param0);

void ov07_0221309C(UnkStruct_ov10_0221FB28 *param0, u8 param1, s16 param2, s16 param3);

void ov07_02213104(UnkStruct_ov10_0221FB28 *param0, Party *param1, u16 param2, u16 param3);

void ov07_022131C0(UnkStruct_ov10_0221FB28 *param0);

void ov07_02213220(UnkStruct_ov10_0221FB28 *param0, u32 param1, String *param2);

void ov07_022132CC(UnkStruct_ov10_0221FB28 *param0);

void ov07_02213354(UnkStruct_ov10_0221FB28 *param0, u32 param1, s16 param2, s16 param3);

void ov07_02213380(UnkStruct_ov10_0221FB28 *param0);

void ov07_022133B4(UnkStruct_ov10_0221FB28 *param0, int param1, int param2);

void ov07_02213484(UnkStruct_ov10_0221FB28 *param0);

void ov07_02213568(UnkStruct_ov10_0221FB28 *param0);

void ov07_022135C8(UnkStruct_ov10_0221FB28 *param0)
{
    ManagedSprite_SetDrawFlag(param0->unk_198[12], 0);
    ManagedSprite_SetDrawFlag(param0->unk_198[13], 0);

    if (param0->trainerIntroData->battleResult == 3) {
        ManagedSprite_SetPositionXY(param0->unk_198[12], 128, 96);
        ManagedSprite_SetAnim(param0->unk_198[12], 3 - 1);
        return;
    }

    if (ov07_02212BD4() == 1) {
        if (param0->trainerIntroData->battleResult == 1) {
            ManagedSprite_SetPositionXY(param0->unk_198[12], 48, 96);
            ManagedSprite_SetPositionXY(param0->unk_198[13], 208, 96);
        } else {
            ManagedSprite_SetPositionXY(param0->unk_198[12], 208, 96);
            ManagedSprite_SetPositionXY(param0->unk_198[13], 48, 96);
        }
    } else {
        if (param0->trainerIntroData->battleResult == 1) {
            ManagedSprite_SetPositionXY(param0->unk_198[12], 208, 96);
            ManagedSprite_SetPositionXY(param0->unk_198[13], 48, 96);
        } else {
            ManagedSprite_SetPositionXY(param0->unk_198[12], 48, 96);
            ManagedSprite_SetPositionXY(param0->unk_198[13], 208, 96);
        }
    }

    ManagedSprite_SetAnim(param0->unk_198[12], 1 - 1);
    ManagedSprite_SetAnim(param0->unk_198[13], 2 - 1);
}

void ov07_022136B4(UnkStruct_ov10_0221FB28 *param0);

int ov07_022137A4(UnkStruct_ov10_0221FB28 *param0);

void ov07_022137DC(UnkStruct_ov10_0221FB28 *param0);

u32 ov07_02213810(u32 param0, BOOL param1);

u32 ov07_02213834(u32 param0, BOOL param1);

void ov07_02213858(UnkStruct_ov10_0221FB28 *param0);

void ov07_022138F8(UnkStruct_ov10_0221FB28 *param0);

void ov07_02213924(UnkStruct_ov10_0221FB28 *param0);

void ov07_022139BC(UnkStruct_ov10_0221FB28 *param0);

void ov07_02213AA0(UnkStruct_ov10_0221FB28 *param0, u16 *param1, u8 param2);

void ov07_02213AEC(UnkStruct_ov10_0221FB28 *param0);

void ov07_02213B20(UnkStruct_ov10_0221FB28 *param0, u8 param1);

void ov07_02213BEC(UnkStruct_ov10_0221FB28 *param0, Party *param1, u8 param2);

void ov07_02213D30(UnkStruct_ov10_0221FB28 *param0);

u8 ov07_02213D5C(UnkStruct_ov10_0221FB28 *param0, u32 param1);

void ov07_02213DC4(UnkStruct_ov10_0221FB28 *param0, u32 param1);

void ov07_02213F28(UnkStruct_ov10_0221FB28 *param0);

void ov07_02213F8C(UnkStruct_ov10_0221FB28 *param0);

void ov07_02214034(UnkStruct_ov10_0221FB28 *param0);

void ov07_022140BC(UnkStruct_ov10_0221FB28 *param0);

void ov07_02214144(UnkStruct_ov10_0221FB28 *param0);

void ov07_022141CC(UnkStruct_ov10_0221FB28 *param0, s16 param1);

void ov07_0221424C(UnkStruct_ov10_0221FB28 *param0);

void ov07_02214274(UnkStruct_ov10_0221FB28 *param0);

void ov07_0221428C(UnkStruct_ov10_0221FB28 *param0, MessageLoader *param1, FontSpecialCharsContext *param2, StringTemplate *param3, String *param4, u32 param5);

void ov07_0221437C(UnkStruct_ov10_0221FB28 *param0, MessageLoader *param1, FontSpecialCharsContext *param2, StringTemplate *param3, String *param4, u32 param5);

void ov07_022143FC(UnkStruct_ov10_0221FB28 *param0, MessageLoader *param1, FontSpecialCharsContext *param2, StringTemplate *param3, String *param4, u32 param5);

void ov07_02214510(UnkStruct_ov10_0221FB28 *param0, u32 param1);

void ov07_02214600(UnkStruct_ov10_0221FB28 *param0, MessageLoader *param1, FontSpecialCharsContext *param2, StringTemplate *param3, String *param4, u32 param5);

void ov07_0221469C(UnkStruct_ov10_0221FB28 *param0);

void ov07_02214720(TrainerIntroData *trainerIntroData);

void ov10_022229D4(UnkStruct_ov10_0221FB28 *param0);

BOOL ov10_02222A08(UnkStruct_ov10_0221FB28 *param0);

void ov10_02222A28(UnkStruct_ov10_0221FB28 *param0);

void ov10_02222A48(UnkStruct_ov10_0221FB28 *param0);
