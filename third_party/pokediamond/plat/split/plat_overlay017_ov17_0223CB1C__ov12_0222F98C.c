#include "overlay017/ov17_0223CB1C.h"

#include <nitro.h>
#include <string.h>

#include "overlay011/particle_helper.h"
#include "overlay017/ov17_0223F118.h"
#include "overlay017/ov17_022476F8.h"
#include "overlay017/ov17_02247A48.h"
#include "overlay017/ov17_0224F18C.h"
#include "overlay017/struct_ov17_0223D60C.h"
#include "overlay017/struct_ov17_02247A48.h"
#include "overlay022/ov22_0225AF8C.h"

#include "bg_window.h"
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
#include "unk_02094EDC.h"
#include "vram_transfer.h"

FS_EXTERN_OVERLAY(overlay11);
FS_EXTERN_OVERLAY(battle_anim);
FS_EXTERN_OVERLAY(overlay22);

void ov17_0223D0C8(void *param0);
void ov17_0223D164(SysTask *param0, void *param1);
void ov17_0223D1B8(BgConfig *param0);
void ov17_0223D324(UnkStruct_ov17_02247A48 *param0);
void ov17_0223D390(UnkStruct_ov17_02247A48 *param0);
void ov17_0223D3B8(UnkStruct_ov17_02247A48 *param0, NARC *param1);
void ov17_0223D434(UnkStruct_ov17_02247A48 *param0);
void ov17_0223D468(UnkStruct_ov17_02247A48 *param0, NARC *param1);
void ov17_0223D498(UnkStruct_ov17_02247A48 *param0);
void ov17_0223D4A8(UnkStruct_ov17_02247A48 *param0, NARC *param1);
void ov17_0223D5AC(UnkStruct_ov17_02247A48 *param0);
void ov17_0223D5B0(UnkStruct_ov17_02247A48 *param0, NARC *param1);
void ov17_0223D608(UnkStruct_ov17_02247A48 *param0);
int ov17_0223D60C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
int ov17_0223D640(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
int ov17_0223D99C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
int ov17_0223DA78(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
void ov17_0223D350(void);
int ov17_0223D6B8(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
int ov17_0223D7DC(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
int ov17_0223D82C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
int ov17_0223D8DC(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
int ov17_0223D96C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
int ov17_0223D71C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
int ov17_0223D78C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);

extern int (*const Unk_ov17_02252F44[11])(UnkStruct_ov17_02247A48 *, UnkStruct_ov17_0223D60C *);

extern const RenderOamTemplate Unk_ov17_02252EFC;

extern const CharTransferTemplateWithModes Unk_ov17_02252EB4;

extern const SpriteResourceCapacities Unk_ov17_02252EC8;

int VisualCompetitionScoring_Init(ApplicationManager *appMan, int *param1);

int VisualCompetitionScoring_Main(ApplicationManager *appMan, int *param1);

int VisualCompetitionScoring_Exit(ApplicationManager *appMan, int *param1);

void ov17_0223D0C8(void *param0);

void ov17_0223D164(SysTask *param0, void *param1);

void ov17_0223D1B8(BgConfig *param0);

void ov17_0223D324(UnkStruct_ov17_02247A48 *param0);

void ov17_0223D350(void);

void ov17_0223D390(UnkStruct_ov17_02247A48 *param0);

void ov17_0223D3B8(UnkStruct_ov17_02247A48 *param0, NARC *param1);

void ov17_0223D434(UnkStruct_ov17_02247A48 *param0);

void ov17_0223D468(UnkStruct_ov17_02247A48 *param0, NARC *param1);

void ov17_0223D498(UnkStruct_ov17_02247A48 *param0);

void ov17_0223D4A8(UnkStruct_ov17_02247A48 *param0, NARC *param1);

void ov17_0223D5AC(UnkStruct_ov17_02247A48 *param0);

void ov17_0223D5B0(UnkStruct_ov17_02247A48 *param0, NARC *param1);

void ov17_0223D608(UnkStruct_ov17_02247A48 *param0)
{
    return;
}

int ov17_0223D60C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1)
{
    switch (param1->unk_00) {
    case 0:
        if (PaletteData_GetSelectedBuffersMask(param0->unk_0C.unk_44) != 0) {
            break;
        }

        ov17_0223F334(param0->unk_00, 22);
        ov17_0223F374(param0->unk_00);
        param1->unk_00++;
        break;
    default:
        return 1;
        break;
    }

    return 0;
}

int ov17_0223D640(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1)
{
    switch (param1->unk_00) {
    case 0:
        if (Contest_IsPracticeCompetition(param0->unk_00) == TRUE) {
            param0->unk_E0.unk_07 = 2;
        } else {
            param0->unk_E0.unk_07 = 1;
        }

        param0->unk_E0.unk_08 = 0;
        param0->unk_E0.unk_09 = 0;

        if (ov17_0224F30C(&param0->unk_4F8, param0, 13, &param0->unk_E0) == 1) {
            param1->unk_00++;
        }
        break;
    default:
        if (ov17_0224F4B8(&param0->unk_4F8, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            return 1;
        }
        break;
    }

    return 0;
}

int ov17_0223D6B8(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1)
{
    switch (param1->unk_00) {
    case 0:
        param0->unk_E0.unk_00 = param0->unk_D2.unk_00[param0->unk_D2.unk_04];

        if (ov17_0224F30C(&param0->unk_4F8, param0, 0, &param0->unk_E0) == 1) {
            param1->unk_00++;
        }
        break;
    default:
        if (ov17_0224F4B8(&param0->unk_4F8, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            return 1;
        }
        break;
    }

    return 0;
}

int ov17_0223D71C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1)
{
    switch (param1->unk_00) {
    case 0:
        param0->unk_E0.unk_0A = 0;
        param0->unk_E0.unk_0B = -16;
        param0->unk_E0.unk_0C = 16;
        param0->unk_E0.unk_0E = 0x0;

        if (ov17_0224F30C(&param0->unk_4F8, param0, 14, &param0->unk_E0) == 1) {
            param1->unk_00++;
        }
        break;
    default:
        if (ov17_0224F4B8(&param0->unk_4F8, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            return 1;
        }
        break;
    }

    return 0;
}

int ov17_0223D78C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1)
{
    switch (param1->unk_00) {
    case 0:
        if (ov17_0224F30C(&param0->unk_4F8, param0, 15, NULL) == 1) {
            param1->unk_00++;
        }
        break;
    default:
        if (ov17_0224F4B8(&param0->unk_4F8, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            return 1;
        }
        break;
    }

    return 0;
}

int ov17_0223D7DC(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1)
{
    switch (param1->unk_00) {
    case 0:
        if (ov17_0224F30C(&param0->unk_4F8, param0, 2, &param0->unk_E0) == 1) {
            param1->unk_00++;
        }
        break;
    default:
        if (ov17_0224F4B8(&param0->unk_4F8, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            return 1;
        }
        break;
    }

    return 0;
}

int ov17_0223D82C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1)
{
    switch (param1->unk_00) {
    case 0:
        switch (param0->unk_D2.unk_04) {
        case 0:
            param0->unk_E0.unk_07 = 3;
            break;
        case 1:
            param0->unk_E0.unk_07 = 4;
            break;
        case 2:
            param0->unk_E0.unk_07 = 5;
            break;
        default:
            param0->unk_E0.unk_07 = 6;
            break;
        }

        param0->unk_E0.unk_08 = 0;
        param0->unk_E0.unk_09 = 0;
        param0->unk_E0.unk_03.contestantID = param0->unk_E0.unk_00;
        param1->unk_00++;
    case 1:
        if (ov17_0224F30C(&param0->unk_4F8, param0, 13, &param0->unk_E0) == 1) {
            param1->unk_00++;
        }
        break;
    default:
        if (ov17_0224F4B8(&param0->unk_4F8, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            return 1;
        }
        break;
    }

    return 0;
}

int ov17_0223D8DC(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1)
{
    switch (param1->unk_00) {
    case 0:
        param0->unk_E0.unk_01 = sub_02095928(param0->unk_00, param0->unk_E0.unk_00);
        param0->unk_E0.unk_02 = sub_0209598C(param0->unk_00, param0->unk_E0.unk_00);
        param1->unk_00++;
    case 1:
        if (ov17_0224F30C(&param0->unk_4F8, param0, 6, &param0->unk_E0) == 1) {
            param1->unk_00++;
        }
        break;
    case 2:
        if (ov17_0224F4B8(&param0->unk_4F8, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            param1->unk_00++;
        }
        break;
    default:
        return 1;
    }

    return 0;
}

int ov17_0223D96C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1)
{
    switch (param1->unk_00) {
    case 0:
        param0->unk_D2.unk_04++;
        param1->unk_00++;
        break;
    default:
        if (param0->unk_D2.unk_04 >= 4) {
            return 1;
        }

        param1->unk_02 = 2;
        return 2;
    }

    return 0;
}

int ov17_0223D99C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1)
{
    switch (param1->unk_00) {
    case 0:
        param0->unk_E0.unk_10 = 1765;

        if (ov17_0224F30C(&param0->unk_4F8, param0, 16, &param0->unk_E0) == 1) {
            param1->unk_00++;
        }
        break;
    case 1:
        if (ov17_0224F4B8(&param0->unk_4F8, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            param1->unk_00++;
        }
        break;
    case 2:
        switch (param0->unk_00->unk_00.competitionType) {
        case CONTEST_COMPETITION_LINK_OR_OFFICIAL:
            param0->unk_E0.unk_07 = 7;
            break;
        default:
            param0->unk_E0.unk_07 = 0;
            break;
        }

        param0->unk_E0.unk_08 = 0;
        param0->unk_E0.unk_09 = 0;
        param1->unk_00++;
    case 3:
        if (ov17_0224F30C(&param0->unk_4F8, param0, 13, &param0->unk_E0) == 1) {
            param1->unk_00++;
        }
        break;
    default:
        if (ov17_0224F4B8(&param0->unk_4F8, param0->unk_00->unk_00.connectionCount, param0->unk_00->unk_00.playerContestantID, param0->unk_00->unk_00.unk_10C) == 1) {
            return 1;
        }
        break;
    }

    return 0;
}

int ov17_0223DA78(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
