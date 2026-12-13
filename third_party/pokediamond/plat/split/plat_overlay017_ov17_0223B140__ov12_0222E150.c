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
int ov17_0223BD58(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
int ov17_0223BDCC(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
int ov17_0223BE58(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
int ov17_0223BF1C(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
int ov17_0223BFB0(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
int ov17_0223C004(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
int ov17_0223C068(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
int ov17_0223C100(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
int ov17_0223C2DC(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
int ov17_0223C330(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
int ov17_0223C350(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
int ov17_0223BE54(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
int ov17_0223C81C(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
int ov17_0223C888(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
int ov17_0223CA30(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static void ov17_0223B8F8(UnkStruct_ov17_02246F24 *param0, NARC *param1);
static void ov17_0223B9A4(UnkStruct_ov17_02246F24 *param0);
static void ov17_0223BA10(UnkStruct_ov17_02246F24 *param0, NARC *param1);
static void ov17_0223BAD0(UnkStruct_ov17_02246F24 *param0);
static void ov17_0223BBA8(UnkStruct_ov17_02246F24 *param0, NARC *param1);
void ov17_0223BCDC(UnkStruct_ov17_02246F24 *param0);
void ov17_0223BCE0(UnkStruct_ov17_02246F24 *param0, NARC *param1);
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

int ov17_0223BD58(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1)
{
    if (Contest_IsPracticeCompetition(param0->unk_00) == FALSE) {
        return 1;
    }

    switch (param1->unk_00) {
    case 0:
        param0->unk_304.unk_C6.actingMessagesID = ACTING_COMPETITION_MESSAGE_NONE;
        param0->unk_304.unk_C6.unk_0E = 0;
        param0->unk_304.unk_C6.unk_0F = 0;

        if (ov17_0224F30C(&param0->unk_BF8, param0, 20, &param0->unk_304) == 1) {
            param1->unk_00++;
        }
        break;
    default:
        if (ov17_0224F4B8(&param0->unk_BF8, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            return 1;
        }
        break;
    }

    return 0;
}

int ov17_0223BDCC(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1)
{
    switch (param1->unk_00) {
    case 0:

        if (Contest_IsPracticeCompetition(param0->unk_00) == TRUE) {
            param0->unk_304.unk_C6.actingMessagesID = ACTING_COMPETITION_MESSAGE_BEGIN_PRACTICE;
        } else {
            param0->unk_304.unk_C6.actingMessagesID = Contest_GetActingCompetitionMessageIntroAnnouncement(param0->unk_00->unk_00.contestType);
        }

        param0->unk_304.unk_C6.unk_0E = 0;
        param0->unk_304.unk_C6.unk_0F = 0;

        if (ov17_0224F30C(&param0->unk_BF8, param0, 20, &param0->unk_304) == 1) {
            param1->unk_00++;
        }
        break;
    default:
        if (ov17_0224F4B8(&param0->unk_BF8, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            return 1;
        }
        break;
    }

    return 0;
}

int ov17_0223BE54(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1)
{
    switch (param1->unk_00) {
    case 0:
    default:
        return 1;
    }

    return 0;
}

int ov17_0223BE58(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1)
{
    switch (param1->unk_00) {
    case 0:
        if (ov17_0224F30C(&param0->unk_BF8, param0, 8, NULL) == 1) {
            param1->unk_00++;
        }
        break;
    case 1:
        if (ov17_0224F4B8(&param0->unk_BF8, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            param1->unk_00++;
        }
        break;
    case 2: {
        UnkStruct_ov17_0223BE58 v0;

        ov17_02246ECC(param0, &v0);

        for (int contestantID = param0->unk_00->unk_00.connectionCount; contestantID < CONTEST_NUM_PARTICIPANTS; contestantID++) {
            param0->unk_220.moveIDs[contestantID] = v0.moveIDs[contestantID];
            param0->unk_220.unk_0E[contestantID] = v0.unk_08[contestantID];
        }
    }
        param1->unk_00++;
        break;
    default:
        ov17_02245F44(param0, &param0->unk_304.unk_10);
        return 1;
    }

    return 0;
}

int ov17_0223BF1C(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1)
{
    int v1, v2;

    int contestantID = param0->unk_220.unk_01[param0->unk_220.unk_05];

    param0->unk_304.contestantID = contestantID;
    param0->unk_304.unk_01 = param0->unk_220.unk_05;
    param0->unk_304.unk_02 = param0->unk_220.unk_0E[contestantID];
    param0->unk_304.unk_03 = 0;

    for (v1 = 0; v1 < param0->unk_220.unk_05; v1++) {
        v2 = param0->unk_220.unk_01[v1];

        if (param0->unk_220.unk_0E[v2] == param0->unk_220.unk_0E[contestantID]) {
            param0->unk_304.unk_03 = 1;
        }
    }

    ov17_02243120(param0, &param0->unk_304.unk_C6.unk_00, contestantID);
    ov17_02243120(param0, &param0->unk_304.unk_C6.unk_06, contestantID);

    return 1;
}

int ov17_0223BFB0(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1)
{
    switch (param1->unk_00) {
    case 0:
        if (ov17_0224F30C(&param0->unk_BF8, param0, 4, &param0->unk_304) == 1) {
            param1->unk_00++;
        }
        break;
    default:
        if (ov17_0224F4B8(&param0->unk_BF8, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            return 1;
        }
        break;
    }

    return 0;
}

int ov17_0223C004(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1)
{
    switch (param1->unk_00) {
    case 0:
        param0->unk_304.unk_C6.actingMessagesID = ACTING_COMPETITION_MESSAGE_NONE;

        if (ov17_0224F30C(&param0->unk_BF8, param0, 6, &param0->unk_304) == 1) {
            param1->unk_00++;
        }
        break;
    default:
        if (ov17_0224F4B8(&param0->unk_BF8, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            param0->unk_304.unk_C6.actingMessagesID = ACTING_COMPETITION_MESSAGE_NONE;
            return 1;
        }
        break;
    }

    return 0;
}

int ov17_0223C068(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1)
{
    switch (param1->unk_00) {
    case 0:
        param0->unk_304.unk_C6.actingMessagesID = ACTING_COMPETITION_MESSAGE_TO_JUDGE_MON_PERFORMED_MOVE;

        if (param0->unk_304.unk_03 == 1) {
            param0->unk_304.unk_C6.actingMessagesID2 = ACTING_COMPETITION_MESSAGE_SOMEONE_ALREADY_PERFORMED_FOR_JUDGE;
        } else {
            param0->unk_304.unk_C6.actingMessagesID2 = ACTING_COMPETITION_MESSAGE_NONE;
        }

        ov17_022460DC(param0, &param0->unk_304.unk_10, param0->unk_304.contestantID);
        param1->unk_00++;
    case 1:
        if (ov17_0224F30C(&param0->unk_BF8, param0, 7, &param0->unk_304) == 1) {
            param1->unk_00++;
        }
        break;
    default:
        if (ov17_0224F4B8(&param0->unk_BF8, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            param0->unk_304.unk_C6.actingMessagesID = ACTING_COMPETITION_MESSAGE_NONE;
            param0->unk_304.unk_C6.actingMessagesID2 = ACTING_COMPETITION_MESSAGE_NONE;
            return 1;
        }
        break;
    }

    return 0;
}

int ov17_0223C100(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1)
{
    switch (param1->unk_00) {
    case 0:
        ov17_02245FB4(param0, &param0->unk_304.unk_10, param0->unk_304.contestantID);
        param1->unk_00++;
        break;
    case 1:
        ov17_02246138(param0, &param0->unk_304.unk_10, param0->unk_304.contestantID);
        param1->unk_00++;
    case 2:
        if (ov17_0224F30C(&param0->unk_BF8, param0, 10, &param0->unk_304) == 1) {
            param1->unk_00++;
        }
        break;
    case 3:
        if (ov17_0224F4B8(&param0->unk_BF8, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            param1->unk_00++;
        }
        break;
    case 4:
        ov17_02246160(param0, &param0->unk_304.unk_10, param0->unk_304.contestantID, param0->unk_304.unk_01);
        param1->unk_00++;
    case 5:
        if (ov17_0224F30C(&param0->unk_BF8, param0, 11, &param0->unk_304) == 1) {
            param1->unk_00++;
        }
        break;
    case 6:
        if (ov17_0224F4B8(&param0->unk_BF8, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            param1->unk_00++;
        }
        break;
    case 7:
        ov17_02246228(param0, &param0->unk_304.unk_10, param0->unk_304.contestantID, param0->unk_304.unk_01);
        param1->unk_00++;
    case 8:
        if (ov17_0224F30C(&param0->unk_BF8, param0, 12, &param0->unk_304) == 1) {
            param1->unk_00++;
        }
        break;
    case 9:
        if (ov17_0224F4B8(&param0->unk_BF8, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            param1->unk_00++;
        }
        break;
    case 10:
        ov17_022463C4(param0, &param0->unk_304.unk_10, param0->unk_304.contestantID, &param0->unk_304.unk_C6);
        param1->unk_00++;
    case 11:
        if (ov17_0224F30C(&param0->unk_BF8, param0, 13, &param0->unk_304) == 1) {
            param1->unk_00++;
        }
        break;
    case 12:
        if (ov17_0224F4B8(&param0->unk_BF8, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            param1->unk_00++;
        }
        break;
    default:
        ov17_02246018(param0, &param0->unk_304.unk_10, param0->unk_304.contestantID);
        return 1;
    }

    return 0;
}

int ov17_0223C2DC(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1)
{
    int v0;

    switch (param1->unk_00) {
    case 0:
        if (ov17_0224F30C(&param0->unk_BF8, param0, 5, &param0->unk_304) == 1) {
            param1->unk_00++;
        }
        break;
    default:
        if (ov17_0224F4B8(&param0->unk_BF8, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            return 1;
        }
        break;
    }

    return 0;
}

int ov17_0223C330(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1)
{
    param0->unk_220.unk_05++;

    if (param0->unk_220.unk_05 >= 4) {
        return 1;
    } else {
        param1->unk_02 = 5;
        return 2;
    }
}

int ov17_0223C350(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223C81C(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223C888(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223CA30(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
