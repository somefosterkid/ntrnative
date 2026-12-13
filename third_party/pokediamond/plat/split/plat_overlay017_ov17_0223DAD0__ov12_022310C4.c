#include "overlay017/ov17_0223DAD0.h"

#include <nitro.h>
#include <string.h>

#include "overlay011/particle_helper.h"
#include "overlay017/ov17_0223F118.h"
#include "overlay017/ov17_022492DC.h"
#include "overlay017/ov17_0224A0FC.h"
#include "overlay017/ov17_0224CFB8.h"
#include "overlay017/ov17_0224F18C.h"
#include "overlay017/ov17_02250744.h"
#include "overlay017/struct_ov17_0223E838.h"
#include "overlay017/struct_ov17_0223F03C.h"
#include "overlay017/struct_ov17_0224CD84.h"
#include "overlay017/struct_ov17_0224DF54.h"
#include "overlay017/struct_ov17_02252FC4.h"
#include "overlay017/struct_ov17_02253084.h"
#include "overlay022/ov22_0225AF8C.h"

#include "bg_window.h"
#include "camera.h"
#include "comm_manager.h"
#include "contest.h"
#include "font.h"
#include "game_options.h"
#include "game_overlay.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "palette.h"
#include "particle_system.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite_system.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "touch_pad.h"
#include "unk_02012744.h"
#include "unk_02094EDC.h"
#include "vram_transfer.h"

FS_EXTERN_OVERLAY(overlay11);
FS_EXTERN_OVERLAY(battle_anim);
FS_EXTERN_OVERLAY(overlay22);

static void ov17_0223E09C(void *param0);
static void ov17_0223E1FC(SysTask *param0, void *param1);
static void ov17_0223E250(BgConfig *param0);
static void ov17_0223E380(UnkStruct_ov17_0224DF54 *param0);
static void ov17_0223E458(UnkStruct_ov17_0224DF54 *param0);
static void ov17_0223E4B0(UnkStruct_ov17_0224DF54 *param0, NARC *param1);
static void ov17_0223E588(UnkStruct_ov17_0224DF54 *param0);
static void ov17_0223E60C(UnkStruct_ov17_0224DF54 *param0, NARC *param1);
static void ov17_0223E678(UnkStruct_ov17_0224DF54 *param0);
static void ov17_0223E67C(UnkStruct_ov17_0224DF54 *param0, NARC *param1);
static void ov17_0223E76C(UnkStruct_ov17_0224DF54 *param0);
static void ov17_0223E770(UnkStruct_ov17_0224DF54 *param0, NARC *param1);
static void ov17_0223E774(UnkStruct_ov17_0224DF54 *param0);
static void ov17_0223E778(UnkStruct_ov17_0224DF54 *param0);
static void ov17_0223E7E0(UnkStruct_ov17_0224DF54 *param0);
int ov17_0223E838(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);
int ov17_0223E8AC(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);
int ov17_0223E954(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);
int ov17_0223EE54(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);
int ov17_0223EEB8(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);
int ov17_0223F03C(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);
int ov17_0223E9A4(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);
int ov17_0223EBB0(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);
int ov17_0223EC20(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);
int ov17_0223EC74(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);
int ov17_0223ECC8(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);
int ov17_0223ED1C(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);
int ov17_0223ED9C(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);
static BOOL ov17_0223E3CC(UnkStruct_ov17_0224DF54 *param0, int *param1, int *param2);
static void ov17_0223E450(void);
static u32 ov17_0223E800(u32 param0, BOOL param1);
static u32 ov17_0223E81C(u32 param0, BOOL param1);

extern const UnkStruct_ov17_02253084 Unk_ov17_02253084[7];

static const struct {
    u32 unk_00;
    u32 unk_04;
} Unk_ov17_0225312C[CONTEST_MAX_RANKS][CONTEST_TYPE_MAX] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

extern const UnkStruct_ov17_02252FC4 Unk_ov17_02252FC4[2];

extern int (*const Unk_ov17_02253050[13])(UnkStruct_ov17_0224DF54 *, UnkStruct_ov17_0223E838 *);

extern const RenderOamTemplate Unk_ov17_02253008;

extern const CharTransferTemplateWithModes Unk_ov17_02252FDC;

extern const SpriteResourceCapacities Unk_ov17_02252FF0;

int DanceCompetition_Init(ApplicationManager *appMan, int *param1);

int DanceCompetition_Main(ApplicationManager *appMan, int *param1);

int DanceCompetition_Exit(ApplicationManager *appMan, int *param1);

void ov17_0223E09C(void *param0);

void ov17_0223E18C(UnkStruct_ov17_0224DF54 *param0);

void ov17_0223E1FC(SysTask *param0, void *param1);

void ov17_0223E250(BgConfig *param0);

void ov17_0223E380(UnkStruct_ov17_0224DF54 *param0);

BOOL ov17_0223E3CC(UnkStruct_ov17_0224DF54 *param0, int *param1, int *param2);

void ov17_0223E450(void);

void ov17_0223E458(UnkStruct_ov17_0224DF54 *param0);

void ov17_0223E4B0(UnkStruct_ov17_0224DF54 *param0, NARC *param1);

void ov17_0223E588(UnkStruct_ov17_0224DF54 *param0);

void ov17_0223E60C(UnkStruct_ov17_0224DF54 *param0, NARC *param1);

void ov17_0223E678(UnkStruct_ov17_0224DF54 *param0);

void ov17_0223E67C(UnkStruct_ov17_0224DF54 *param0, NARC *param1);

void ov17_0223E76C(UnkStruct_ov17_0224DF54 *param0);

void ov17_0223E770(UnkStruct_ov17_0224DF54 *param0, NARC *param1);

void ov17_0223E774(UnkStruct_ov17_0224DF54 *param0);

void ov17_0223E778(UnkStruct_ov17_0224DF54 *param0);

void ov17_0223E7E0(UnkStruct_ov17_0224DF54 *param0);

u32 ov17_0223E800(u32 param0, BOOL param1);

u32 ov17_0223E81C(u32 param0, BOOL param1);

int ov17_0223E838(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);

int ov17_0223E8AC(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);

int ov17_0223E954(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);

int ov17_0223E9A4(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);

int ov17_0223EBB0(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);

int ov17_0223EC20(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);

int ov17_0223EC74(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);

int ov17_0223ECC8(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);

int ov17_0223ED1C(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);

int ov17_0223ED9C(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);

int ov17_0223EE54(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);

int ov17_0223EEB8(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1)
{
    int v0, v1;

    switch (param1->unk_00) {
    case 0: {
        int v2, v3, v4;
        s16 v5[4], v6[4];
        s16 v7[4];
        u8 v8[4];

        for (v2 = 0; v2 < 4; v2++) {
            param0->unk_00->unk_00.unk_118[v2].unk_04 = param0->unk_A3C.unk_0A[v2];
        }

        ov12_022435E4(param0->unk_00, 0, v5);
        ov12_022435E4(param0->unk_00, 1, v6);

        for (v2 = 0; v2 < 4; v2++) {
            v7[v2] = v5[v2] + v6[v2];
            v8[v2] = v2;
        }

        for (v2 = 0; v2 < 4 - 1; v2++) {
            for (v3 = 4 - 1; v3 > v2; v3--) {
                if (v7[v3 - 1] < v7[v3]) {
                    v4 = v7[v3];
                    v7[v3] = v7[v3 - 1];
                    v7[v3 - 1] = v4;

                    v4 = v8[v3];
                    v8[v3] = v8[v3 - 1];
                    v8[v3 - 1] = v4;
                }
            }
        }

        for (v2 = 0; v2 < 4; v2++) {
            param0->unk_00->unk_156[v2] = v8[v2];
        }
    }

        param0->unk_A6C.unk_37 = 0;
        param0->unk_A6C.unk_38 = 0;
        v1 = param0->unk_00->unk_156[0];
        param0->unk_A6C.unk_30.contestantID = v1;

        switch (param0->unk_00->unk_00.competitionType) {
        case CONTEST_COMPETITION_UNK0:
        case CONTEST_COMPETITION_UNK1:
        case CONTEST_COMPETITION_LINK_OR_OFFICIAL:
            param0->unk_A6C.unk_36 = 6;
            break;
        default:
            param0->unk_A6C.unk_36 = 0;
            break;
        }

        param1->unk_00++;
    case 1:
        if (ov12_02241050(&param0->unk_109C, param0, 9, &param0->unk_A6C) == 1) {
            param1->unk_00++;
        }
        break;
    case 2:
        if (ov12_022411F4(&param0->unk_109C, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            param1->unk_00++;
        }
        break;
    default:
        return 1;
    }

    return 0;
}

int ov17_0223F03C(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);

int ov17_0223F0BC(int param0, int param1);
