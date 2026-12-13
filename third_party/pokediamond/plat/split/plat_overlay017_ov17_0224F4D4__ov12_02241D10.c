#include "overlay017/ov17_0224F4D4.h"

#include <nitro.h>
#include <string.h>

#include "overlay011/particle_helper.h"
#include "overlay017/ov17_0223F118.h"
#include "overlay017/ov17_0224F18C.h"
#include "overlay017/ov17_02250744.h"
#include "overlay017/ov17_02251D6C.h"
#include "overlay017/struct_ov17_0224FCA0.h"
#include "overlay017/struct_ov17_0224FECC.h"

#include "bg_window.h"
#include "comm_manager.h"
#include "contest.h"
#include "font.h"
#include "game_overlay.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "palette.h"
#include "particle_system.h"
#include "pokemon_sprite.h"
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

void ov17_0224FA24(void *param0);
void ov17_0224FAAC(void *param0);
void ov17_0224FAFC(SysTask *param0, void *param1);
void ov17_0224FB34(BgConfig *param0);
void ov17_0224FCA0(UnkStruct_ov17_0224FCA0 *param0);
void ov17_0224FE1C(UnkStruct_ov17_0224FCA0 *param0);
void ov17_0224FE48(UnkStruct_ov17_0224FCA0 *param0);
void ov17_0224FE50(UnkStruct_ov17_0224FCA0 *param0);
void ov17_0224FE58(UnkStruct_ov17_0224FCA0 *param0);
void ov17_0224FE5C(UnkStruct_ov17_0224FCA0 *param0);
void ov17_0224FE60(UnkStruct_ov17_0224FCA0 *param0);
void ov17_0224FE68(UnkStruct_ov17_0224FCA0 *param0);
void ov17_0224FE70(UnkStruct_ov17_0224FCA0 *param0);
void ov17_0224FEC8(UnkStruct_ov17_0224FCA0 *param0);
int ov17_0224FECC(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
int ov17_02250000(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
int ov17_02250084(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
int ov17_022504E4(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
int ov17_02250548(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
int ov17_0225062C(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
int ov17_022506AC(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
void ov17_0224FDDC(void);
int ov17_022500E8(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
int ov17_02250178(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
int ov17_02250284(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
int ov17_022503B0(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
void ov17_0224FAE4(SysTask *param0, void *param1);

extern int (*const Unk_ov17_02254B54[11])(UnkStruct_ov17_0224FCA0 *, UnkStruct_ov17_0224FECC *);

extern const RenderOamTemplate Unk_ov17_02254B0C;

extern const CharTransferTemplateWithModes Unk_ov17_02254AC4;

extern const SpriteResourceCapacities Unk_ov17_02254AD8;

extern __attribute__((aligned(4))) const u16 Unk_ov17_02254AB4[8];

int ContestFinalScoring_Init(ApplicationManager *appMan, int *param1);

int ContestFinalScoring_Main(ApplicationManager *appMan, int *param1);

int ContestFinalScoring_Exit(ApplicationManager *appMan, int *param1);

void ov17_0224FA24(void *param0);

void ov17_0224FAAC(void *param0);

void ov17_0224FAE4(SysTask *param0, void *param1);

void ov17_0224FAFC(SysTask *param0, void *param1);

void ov17_0224FB34(BgConfig *param0);

void ov17_0224FCA0(UnkStruct_ov17_0224FCA0 *param0);

void ov17_0224FDDC(void);

void ov17_0224FE1C(UnkStruct_ov17_0224FCA0 *param0);

void ov17_0224FE48(UnkStruct_ov17_0224FCA0 *param0);

void ov17_0224FE50(UnkStruct_ov17_0224FCA0 *param0);

void ov17_0224FE58(UnkStruct_ov17_0224FCA0 *param0);

void ov17_0224FE5C(UnkStruct_ov17_0224FCA0 *param0);

void ov17_0224FE60(UnkStruct_ov17_0224FCA0 *param0);

void ov17_0224FE68(UnkStruct_ov17_0224FCA0 *param0);

void ov17_0224FE70(UnkStruct_ov17_0224FCA0 *param0);

void ov17_0224FEC8(UnkStruct_ov17_0224FCA0 *param0);

int ov17_0224FECC(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);

int ov17_02250000(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1)
{
    switch (param1->unk_00) {
    case 0:
        param0->unk_434.unk_0F = 0;
        param0->unk_434.unk_11 = 0;
        param0->unk_434.unk_10 = 0;
        param0->unk_434.unk_08.contestantID = param0->unk_39A.unk_30[0];
        param0->unk_434.announcerMessagesID = CONTEST_ANNOUNCER_MESSAGE_JUDGING_COMPLETED;

        if (ov17_0224F30C(&param0->unk_85C, param0, 5, &param0->unk_434) == 1) {
            param1->unk_00++;
        }
        break;
    case 1:
        if (ov17_0224F4B8(&param0->unk_85C, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            param1->unk_00++;
        }
        break;
    default:
        return 1;
    }

    return 0;
}

int ov17_02250084(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1)
{
    switch (param1->unk_00) {
    case 0:
        if (ov17_0224F30C(&param0->unk_85C, param0, 6, &param0->unk_39A) == 1) {
            param1->unk_00++;
        }
        break;
    case 1:
        if (ov17_0224F4B8(&param0->unk_85C, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            param1->unk_00++;
        }
        break;
    default:
        return 1;
    }

    return 0;
}

int ov17_022500E8(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1)
{
    switch (param1->unk_00) {
    case 0:
        param0->unk_434.unk_0F = 0;
        param0->unk_434.unk_11 = 1;
        param0->unk_434.unk_10 = 1;
        param0->unk_434.announcerMessagesID = CONTEST_ANNOUNCER_MESSAGE_INDIVIDUAL_CATEGORIES;

        if (ov17_0224F30C(&param0->unk_85C, param0, 5, &param0->unk_434) == 1) {
            param1->unk_00++;
        }
        break;
    case 1:
        if (ov17_0224F4B8(&param0->unk_85C, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            param1->unk_00++;
        }
        break;
    case 2:
        param1->unk_04++;

        if (param1->unk_04 > 60) {
            param1->unk_00++;
        }
        break;
    default:
        return 1;
    }

    return 0;
}

int ov17_02250178(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1)
{
    switch (param1->unk_00) {
    case 0:
        switch (param0->unk_00->unk_00.competitionType) {
        case CONTEST_COMPETITION_LINK_OR_OFFICIAL:
        case CONTEST_COMPETITION_UNK1:
        case CONTEST_COMPETITION_UNK0:
        case CONTEST_COMPETITION_PRACTICE_VISUAL:
        case CONTEST_COMPETITION_VISUAL:
            break;
        default:
            return 1;
        }

        param0->unk_434.unk_0F = 0;
        param0->unk_434.unk_11 = 1;
        param0->unk_434.unk_10 = 1;
        param0->unk_434.announcerMessagesID = CONTEST_ANNOUNCER_MESSAGE_VISUAL_COMPETITION_RESULTS;

        if (ov17_0224F30C(&param0->unk_85C, param0, 5, &param0->unk_434) == 1) {
            param1->unk_00++;
        }
        break;
    case 1:
        if (ov17_0224F4B8(&param0->unk_85C, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            param1->unk_00++;
        }
        break;
    case 2:
        param0->unk_434.unk_07 = 0;

        if (ov17_0224F30C(&param0->unk_85C, param0, 9, &param0->unk_434) == 1) {
            param1->unk_00++;
        }
        break;
    case 3:
        if (ov17_0224F4B8(&param0->unk_85C, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            param1->unk_00++;
        }
        break;
    case 4:
        param1->unk_04++;

        if (param1->unk_04 > 60) {
            param1->unk_00++;
        }
        break;
    default:
        return 1;
    }

    return 0;
}

int ov17_02250284(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1)
{
    switch (param1->unk_00) {
    case 0:
        switch (param0->unk_00->unk_00.competitionType) {
        case CONTEST_COMPETITION_LINK_OR_OFFICIAL:
        case CONTEST_COMPETITION_UNK1:
        case CONTEST_COMPETITION_PRACTICE_DANCE:
        case CONTEST_COMPETITION_DANCE:
            break;
        default:
            return 1;
        }

        param0->unk_434.unk_0F = 0;
        param0->unk_434.unk_11 = 1;
        param0->unk_434.unk_10 = 1;
        param0->unk_434.unk_08.contestantID = param0->unk_39A.unk_30[0];
        param0->unk_434.unk_08.contestantEntryNum = Contest_ContestantIDToContestantEntryNum(param0->unk_39A.unk_30[0]) + 1;
        param0->unk_434.announcerMessagesID = CONTEST_ANNOUNCER_MESSAGE_DANCE_COMPETITION_RESULTS;

        if (ov17_0224F30C(&param0->unk_85C, param0, 5, &param0->unk_434) == 1) {
            param1->unk_00++;
        }
        break;
    case 1:
        if (ov17_0224F4B8(&param0->unk_85C, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            param1->unk_00++;
        }
        break;
    case 2:
        param0->unk_434.unk_07 = 1;

        if (ov17_0224F30C(&param0->unk_85C, param0, 9, &param0->unk_434) == 1) {
            param1->unk_00++;
        }
        break;
    case 3:
        if (ov17_0224F4B8(&param0->unk_85C, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            param1->unk_00++;
        }
        break;
    case 4:
        param1->unk_04++;

        if (param1->unk_04 > 90) {
            param1->unk_00++;
        }
        break;
    default:
        return 1;
    }

    return 0;
}

int ov17_022503B0(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1)
{
    switch (param1->unk_00) {
    case 0:
        switch (param0->unk_00->unk_00.competitionType) {
        case CONTEST_COMPETITION_LINK_OR_OFFICIAL:
        case CONTEST_COMPETITION_UNK0:
        case CONTEST_COMPETITION_PRACTICE_ACTING:
        case CONTEST_COMPETITION_ACTING:
            break;
        default:
            return 1;
        }

        param0->unk_434.unk_0F = 0;
        param0->unk_434.unk_11 = 1;
        param0->unk_434.unk_10 = 1;
        param0->unk_434.unk_08.contestantID = param0->unk_39A.unk_30[0];
        param0->unk_434.unk_08.contestantEntryNum = Contest_ContestantIDToContestantEntryNum(param0->unk_39A.unk_30[0]) + 1;
        param0->unk_434.announcerMessagesID = CONTEST_ANNOUNCER_MESSAGE_ACTING_COMPETITION_RESULTS;

        if (ov17_0224F30C(&param0->unk_85C, param0, 5, &param0->unk_434) == 1) {
            param1->unk_00++;
        }
        break;
    case 1:
        if (ov17_0224F4B8(&param0->unk_85C, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            param1->unk_00++;
        }
        break;
    case 2:
        param0->unk_434.unk_07 = 2;

        if (ov17_0224F30C(&param0->unk_85C, param0, 9, &param0->unk_434) == 1) {
            param1->unk_00++;
        }
        break;
    case 3:
        if (ov17_0224F4B8(&param0->unk_85C, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            param1->unk_00++;
        }
        break;
    case 4:
        param1->unk_04++;

        if (param1->unk_04 > 15) {
            param1->unk_00++;
        }
        break;
    default:
        return 1;
    }

    return 0;
}

int ov17_022504E4(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1)
{
    switch (param1->unk_00) {
    case 0:
        if (ov17_0224F30C(&param0->unk_85C, param0, 7, &param0->unk_434) == 1) {
            param1->unk_00++;
        }
        break;
    case 1:
        if (ov17_0224F4B8(&param0->unk_85C, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            param1->unk_00++;
        }
        break;
    default:
        return 1;
    }

    return 0;
}

int ov17_02250548(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1)
{
    switch (param1->unk_00) {
    case 0:
        param0->unk_434.unk_0F = 0;
        param0->unk_434.unk_11 = 1;
        param0->unk_434.unk_10 = 1;
        param0->unk_434.unk_08.contestantID = param0->unk_434.winningContestantID;
        param0->unk_434.unk_08.contestantEntryNum = Contest_ContestantIDToContestantEntryNum(param0->unk_434.winningContestantID) + 1;
        param0->unk_434.announcerMessagesID = CONTEST_ANNOUNCER_MESSAGE_WINNER_IS;

        if (ov17_0224F30C(&param0->unk_85C, param0, 5, &param0->unk_434) == 1) {
            param1->unk_00++;
        }
        break;
    case 1:
        if (ov17_0224F4B8(&param0->unk_85C, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            param1->unk_00++;
        }
        break;
    case 2:
        if (ov17_0224F30C(&param0->unk_85C, param0, 8, &param0->unk_434) == 1) {
            param1->unk_00++;
        }
        break;
    case 3:
        if (ov17_0224F4B8(&param0->unk_85C, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            param1->unk_00++;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

int ov17_0225062C(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1)
{
    switch (param1->unk_00) {
    case 0:
        param0->unk_434.unk_0F = 0;
        param0->unk_434.unk_11 = 0;
        param0->unk_434.unk_10 = 0;
        param0->unk_434.unk_08.contestantID = param0->unk_39A.unk_30[0];
        param0->unk_434.announcerMessagesID = CONTEST_ANNOUNCER_MESSAGE_NONE;

        if (ov17_0224F30C(&param0->unk_85C, param0, 5, &param0->unk_434) == 1) {
            param1->unk_00++;
        }
        break;
    case 1:
        if (ov17_0224F4B8(&param0->unk_85C, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            param1->unk_00++;
        }
        break;
    default:
        return 1;
    }

    return 0;
}

int ov17_022506AC(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1)
{
    switch (param1->unk_00) {
    case 0:
        if (ov17_0224F30C(&param0->unk_85C, param0, 10, NULL) == 1) {
            param1->unk_00++;
        }
        break;
    case 1:
        if (ov17_0224F4B8(&param0->unk_85C, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            param1->unk_00++;
        }
        break;
    case 2:
        if (ov17_0224F30C(&param0->unk_85C, param0, 4, NULL) == 1) {
            param1->unk_00++;
        }
        break;
    default:
        if (ov17_0224F4B8(&param0->unk_85C, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            return 3;
        }

        break;
    }

    return 0;
}
