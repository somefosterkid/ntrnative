#include "overlay017/ov17_0223B140.h"

#include <nitro.h>
#include <string.h>

#include "battle_anim/battle_anim_system.h"
#include "overlay011/particle_helper.h"
#include "overlay017/const_ov17_022536B4.h"
#include "overlay017/ov17_0223F118.h"
#include "overlay017/ov17_0223F7E4.h"
#include "overlay017/ov17_02241270.h"
#include "overlay017/ov17_022413D8.h"
#include "overlay017/ov17_02243AC4.h"
#include "overlay017/ov17_02243C28.h"
#include "overlay017/ov17_02245F14.h"
#include "overlay017/ov17_02246ECC.h"
#include "overlay017/ov17_0224F080.h"
#include "overlay017/ov17_0224F18C.h"
#include "overlay017/struct_ov17_0223BCE8.h"
#include "overlay017/struct_ov17_0223BE58.h"
#include "overlay017/struct_ov17_02246F24.h"

#include "bg_window.h"
#include "comm_manager.h"
#include "contest.h"
#include "font.h"
#include "game_overlay.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "move_table.h"
#include "narc.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "palette.h"
#include "particle_system.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "screen_fade.h"
#include "sound.h"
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

static void ov17_0223B728(BgConfig *param0);
static void ov17_0223B858(UnkStruct_ov17_02246F24 *param0);
static void ov17_0223B884(void);
static void ov17_0223B6F0(SysTask *param0, void *param1);
static void ov17_0223B6BC(void *param0);
static void ov17_0223B8C4(UnkStruct_ov17_02246F24 *param0);
static int ov17_0223BCE8(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223BD58(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223BDCC(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223BE58(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223BF1C(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223BFB0(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223C004(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223C068(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223C100(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223C2DC(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223C330(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
int ov17_0223C350(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223BE54(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223C81C(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223C888(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223CA30(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static void ov17_0223B8F8(UnkStruct_ov17_02246F24 *param0, NARC *param1);
static void ov17_0223B9A4(UnkStruct_ov17_02246F24 *param0);
static void ov17_0223BA10(UnkStruct_ov17_02246F24 *param0, NARC *param1);
static void ov17_0223BAD0(UnkStruct_ov17_02246F24 *param0);
static void ov17_0223BBA8(UnkStruct_ov17_02246F24 *param0, NARC *param1);
static void ov17_0223BCDC(UnkStruct_ov17_02246F24 *param0);
static void ov17_0223BCE0(UnkStruct_ov17_02246F24 *param0, NARC *param1);
static void ov17_0223BCE4(UnkStruct_ov17_02246F24 *param0);
void ov17_0223BB14(UnkStruct_ov17_02246F24 *param0, int param1, int param2);

extern int (*const Unk_ov17_02252E10[16])(UnkStruct_ov17_02246F24 *, UnkStruct_ov17_0223BCE8 *);

extern const RenderOamTemplate Unk_ov17_02252DC8;

extern const CharTransferTemplateWithModes Unk_ov17_02252D9C;

extern const SpriteResourceCapacities Unk_ov17_02252DB0;

int ActingCompetition_Init(ApplicationManager *appMan, int *param1);

int ActingCompetition_Main(ApplicationManager *appMan, int *param1);

int ActingCompetition_Exit(ApplicationManager *appMan, int *param1);

void ov17_0223B6BC(void *param0);

void ov17_0223B6F0(SysTask *param0, void *param1);

void ov17_0223B728(BgConfig *param0);

void ov17_0223B858(UnkStruct_ov17_02246F24 *param0);

void ov17_0223B884(void);

void ov17_0223B8C4(UnkStruct_ov17_02246F24 *param0);

void ov17_0223B8F8(UnkStruct_ov17_02246F24 *param0, NARC *param1);

void ov17_0223B9A4(UnkStruct_ov17_02246F24 *param0);

void ov17_0223BA10(UnkStruct_ov17_02246F24 *param0, NARC *param1);

void ov17_0223BAD0(UnkStruct_ov17_02246F24 *param0);

void ov17_0223BB14(UnkStruct_ov17_02246F24 *param0, int param1, int param2);

void ov17_0223BBA8(UnkStruct_ov17_02246F24 *param0, NARC *param1);

void ov17_0223BCDC(UnkStruct_ov17_02246F24 *param0);

void ov17_0223BCE0(UnkStruct_ov17_02246F24 *param0, NARC *param1);

void ov17_0223BCE4(UnkStruct_ov17_02246F24 *param0);

int ov17_0223BCE8(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223BD58(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223BDCC(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223BE54(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223BE58(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223BF1C(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223BFB0(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223C004(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223C068(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223C100(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223C2DC(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223C330(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223C350(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1)
{
    BOOL v0;

    switch (param1->unk_00) {
    case 0:
        param1->unk_00++;
        break;
    case 1:
        param0->unk_304.contestantID = param0->unk_220.unk_01[param1->unk_04];
        param0->unk_304.unk_01 = param1->unk_04;
        param1->unk_00++;
    case 2:
        v0 = ov17_022462A4(param0, &param0->unk_304.unk_10, param0->unk_304.contestantID, param0->unk_304.unk_01);

        if (v0 == 1) {
            param1->unk_00++;
        } else {
            param1->unk_00 = 5;
        }
        break;
    case 3:
        if (ov17_0224F30C(&param0->unk_BF8, param0, 14, &param0->unk_304) == 1) {
            param1->unk_00++;
        }
        break;
    case 4:
        if (ov17_0224F4B8(&param0->unk_BF8, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            param1->unk_00++;
        }
        break;
    case 5:
        param1->unk_04++;

        if (param1->unk_04 >= 4) {
            param1->unk_04 = 0;
            param1->unk_00++;
        } else {
            param1->unk_00 = 1;
        }
        break;
    case 6: {
        int v1;

        for (v1 = 0; v1 < 4; v1++) {
            ov17_02246518(param0, &param0->unk_304.unk_10, v1, &param0->unk_304.unk_C6);
        }
    }
        param1->unk_00++;
        break;
    case 7: {
        int v2[(1 + 2)];
        int v3[(1 + 2)];
        int v4[(1 + 2)][4];
        int v5, v6, v7, v8;

        for (v5 = 0; v5 < (1 + 2); v5++) {
            v2[v5] = 0;
            v3[v5] = v5;

            for (v6 = 0; v6 < 4; v6++) {
                v4[v5][v6] = 4;
            }
        }

        for (v5 = 0; v5 < 4; v5++) {
            v8 = param0->unk_220.unk_01[v5];
            v2[param0->unk_220.unk_0E[v8]]++;

            for (v6 = 0; v6 < 4; v6++) {
                if (v4[param0->unk_220.unk_0E[v8]][v6] == 4) {
                    v4[param0->unk_220.unk_0E[v8]][v6] = v8;
                    break;
                }
            }
        }

        for (v5 = 0; v5 < (1 + 2) - 1; v5++) {
            for (v6 = (1 + 2) - 1; v6 > v5; v6--) {
                if (v2[v6 - 1] < v2[v6]) {
                    v7 = v2[v6];
                    v2[v6] = v2[v6 - 1];
                    v2[v6 - 1] = v7;

                    v7 = v3[v6];
                    v3[v6] = v3[v6 - 1];
                    v3[v6 - 1] = v7;
                }
            }
        }

        param0->unk_304.unk_D6_val1.unk_00 = v3[param1->unk_04];

        for (v5 = 0; v5 < 4; v5++) {
            param0->unk_304.unk_D6_val1.unk_01[v5] = v4[v3[param1->unk_04]][v5];
        }

        // how many mons selected each judge
        switch (v2[param1->unk_04]) {
        case 1:
            param0->unk_304.unk_C6.actingMessagesID = ACTING_COMPETITION_MESSAGE_JUDGE_VERY_IMPRESSED;
            break;
        case 2:
            param0->unk_304.unk_C6.actingMessagesID = ACTING_COMPETITION_MESSAGE_JUDGE_STRONGLY_IMPRESSED;
            break;
        case 3:
            param0->unk_304.unk_C6.actingMessagesID = ACTING_COMPETITION_MESSAGE_JUDGE_WAS_IMPRESSED;
            break;
        case 4:
            param0->unk_304.unk_C6.actingMessagesID = ACTING_COMPETITION_MESSAGE_EVERYONE_PERFORMED_FOR_SAME_JUDGE;
            break;
        default:
            param1->unk_00 = 12;
            return 0;
        }
    }

        param0->unk_304.unk_C6.actingMessagesID2 = ACTING_COMPETITION_MESSAGE_NONE;

        ov17_02243120(param0, &param0->unk_304.unk_C6.unk_00, param0->unk_304.contestantID);
        ov17_02243120(param0, &param0->unk_304.unk_C6.unk_06, param0->unk_304.contestantID);

        param1->unk_00++;
    case 8:
        param1->unk_00++;
        break;
    case 9:
        if (ov17_0224F30C(&param0->unk_BF8, param0, 16, &param0->unk_304) == 1) {
            param1->unk_00++;
        }
        break;
    case 10:
        if (ov17_0224F4B8(&param0->unk_BF8, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            param0->unk_304.unk_C6.actingMessagesID = ACTING_COMPETITION_MESSAGE_NONE;
            param0->unk_304.unk_C6.actingMessagesID2 = ACTING_COMPETITION_MESSAGE_NONE;
            param1->unk_00++;
        }
        break;
    case 11:
        param1->unk_04++;

        if (param1->unk_04 < (1 + 2)) {
            param1->unk_00 = 7;
        } else {
            param1->unk_00++;
        }
        break;
    case 12:
        param1->unk_04 = 0;
        param1->unk_00++;
        break;
    case 13:
        param0->unk_304.contestantID = param0->unk_220.unk_01[param1->unk_04];
        param0->unk_304.unk_01 = param1->unk_04;
        param1->unk_00++;
    case 14:
        v0 = ov17_02246304(param0, &param0->unk_304.unk_10, param0->unk_304.contestantID, param0->unk_304.unk_01);

        if (v0 == 0) {
            param1->unk_00 = 17;
        } else {
            param1->unk_00++;
        }
        break;
    case 15:
        if (ov17_0224F30C(&param0->unk_BF8, param0, 17, &param0->unk_304) == 1) {
            param1->unk_00++;
        }
        break;
    case 16:
        if (ov17_0224F4B8(&param0->unk_BF8, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            param0->unk_304.unk_C6.actingMessagesID = ACTING_COMPETITION_MESSAGE_NONE;
            param0->unk_304.unk_C6.actingMessagesID2 = ACTING_COMPETITION_MESSAGE_NONE;
            param1->unk_00++;
        }
        break;
    case 17:
        param1->unk_04++;

        if (param1->unk_04 < 4) {
            param1->unk_00 = 13;
        } else {
            param1->unk_00++;
        }
        break;
    case 18:
        param1->unk_04 = 0;
        param1->unk_00++;
        break;
    case 19:
        ov17_022460C8(&param0->unk_304.unk_10);
        param1->unk_00++;
    case 20:
        param0->unk_304.contestantID = param0->unk_220.unk_01[param1->unk_04];
        param0->unk_304.unk_01 = param1->unk_04;
        param1->unk_00++;
    case 21:
        v0 = ov17_02246364(param0, &param0->unk_304.unk_10, param0->unk_304.contestantID, param0->unk_304.unk_01);

        if (v0 == 1) {
            param1->unk_00++;
        } else {
            param1->unk_00 = 24;
        }
        break;
    case 22:
        if (ov17_0224F30C(&param0->unk_BF8, param0, 15, &param0->unk_304) == 1) {
            param1->unk_00++;
        }
        break;
    case 23:
        if (ov17_0224F4B8(&param0->unk_BF8, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            param1->unk_00++;
        }
        break;
    case 24:
        param1->unk_04++;

        if (param1->unk_04 >= 4) {
            param1->unk_04 = 0;
            param1->unk_00++;
        } else {
            param1->unk_00 = 20;
        }
        break;
    default:
        return 1;
    }

    return 0;
}

int ov17_0223C81C(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223C888(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223CA30(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
