#include "overlay017/ov17_02250744.h"

#include <nitro.h>
#include <string.h>

#include "constants/narc.h"

#include "overlay017/ov17_0223F118.h"
#include "overlay017/struct_ov17_0224FCA0.h"
#include "overlay017/struct_ov17_022507C4.h"
#include "overlay017/struct_ov17_022508E4.h"

#include "assert.h"
#include "bg_window.h"
#include "contest.h"
#include "game_options.h"
#include "graphics.h"
#include "heap.h"
#include "math_util.h"
#include "message.h"
#include "narc.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "pokemon_sprite.h"
#include "render_window.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "text.h"
#include "unk_02094EDC.h"

#include "res/text/bank/contest_results.h"

enum ContestAnnouncerMessageFormatting {
    CONTEST_ANNOUNCER_MESSAGE_FORMATTING_NONE,
    CONTEST_ANNOUNCER_MESSAGE_FORMATTING_UNUSED1,
    CONTEST_ANNOUNCER_MESSAGE_FORMATTING_UNUSED2,
    CONTEST_ANNOUNCER_MESSAGE_FORMATTING_WINNER_ANNOUNCEMENT
};

typedef struct {
    UnkStruct_ov17_0224FCA0 *unk_00;
    u8 *unk_04;
    s32 unk_08;
    s32 unk_0C;
    u8 unk_10;
} UnkStruct_ov17_02251598;

typedef struct {
    PokemonSprite *unk_00;
    u8 *unk_04;
    s32 unk_08;
    s32 unk_0C;
    u8 unk_10;
} UnkStruct_ov17_02251718;

typedef struct {
    UnkStruct_ov17_0224FCA0 *unk_00;
    s16 unk_04;
} UnkStruct_ov17_02250FE4;

typedef struct {
    UnkStruct_ov17_0224FCA0 *unk_00;
    ManagedSprite *unk_04;
    s32 unk_08;
    s32 unk_0C;
    s16 unk_10;
    s16 unk_12;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
} UnkStruct_ov17_02251070;

typedef struct ContestAnnouncerMessage {
    u16 contestResultMessageID;
    u8 messageFormatting;
} ContestAnnouncerMessage;

void FormatContestAnnouncerMessage(UnkStruct_ov17_0224FCA0 *param0, enum ContestAnnouncerMessageFormatting messageFormatting, const UnkStruct_ov17_022508E4 *param2);
void ov17_022508E4(UnkStruct_ov17_0224FCA0 *param0, MessageLoader *messageLoader, u32 messageID, enum ContestAnnouncerMessageFormatting messageFormatting, const UnkStruct_ov17_022508E4 *param4);
void ov17_02250744(UnkStruct_ov17_0224FCA0 *param0);
void ov17_022507C4(UnkStruct_ov17_022507C4 *param0);
int ov17_0225099C(UnkStruct_ov17_0224FCA0 *param0);
void ov17_02250DB0(UnkStruct_ov17_0224FCA0 *param0);
void ov17_02250EFC(UnkStruct_ov17_0224FCA0 *param0);
void ov17_02250F4C(SysTask *param0, void *param1);
void ov17_02250F68(UnkStruct_ov17_0224FCA0 *param0, NARC *param1);
void ov17_02250FBC(UnkStruct_ov17_0224FCA0 *param0);
void ov17_0225122C(UnkStruct_ov17_0224FCA0 *param0, NARC *param1);
void ov17_022512E0(UnkStruct_ov17_0224FCA0 *param0);
void ov17_022515F4(SysTask *param0, void *param1);
void ov17_02251688(SysTask *param0, void *param1);
void ov17_02251784(SysTask *param0, void *param1);
void ov17_022517F0(SysTask *param0, void *param1);
void ov17_0225102C(SysTask *param0, void *param1);
void ov17_02251070(UnkStruct_ov17_0224FCA0 *param0);
void ov17_02251140(SysTask *param0, void *param1);

extern __attribute__((aligned(4))) const s16 Unk_ov17_02254BF4[4][3];

static const struct {
    s16 unk_00;
    s16 unk_02;
} Unk_ov17_02254BD4[] = {
    { 0x1C, 0x14 },
    { 0x1C, 0x34 },
    { 0x1C, 0x54 },
    { 0x1C, 0x74 }
};

static const struct {
    s16 unk_00;
    s16 unk_02;
} Unk_ov17_02254BE4[] = {
    { 0xE8, 0xD },
    { 0xE8, 0x2D },
    { 0xE8, 0x4D },
    { 0xE8, 0x6D }
};

extern const ContestAnnouncerMessage sContestAnnouncerMessages[];

extern const SpriteTemplate Unk_ov17_02254C5C;

extern const SpriteTemplate Unk_ov17_02254C28;

extern const SpriteTemplate Unk_ov17_02254C90;

extern const SpriteTemplate Unk_ov17_02254CC4;

void ov17_02250744(UnkStruct_ov17_0224FCA0 *param0);

void ov17_022507C4(UnkStruct_ov17_022507C4 *param0);

void FormatContestAnnouncerMessage(UnkStruct_ov17_0224FCA0 *param0, enum ContestAnnouncerMessageFormatting messageFormatting, const UnkStruct_ov17_022508E4 *param2);

void ov17_022508E4(UnkStruct_ov17_0224FCA0 *param0, MessageLoader *messageLoader, u32 messageID, enum ContestAnnouncerMessageFormatting messageFormatting, const UnkStruct_ov17_022508E4 *param4);

void ov17_02250968(UnkStruct_ov17_0224FCA0 *param0, u32 announcerMessagesID, const UnkStruct_ov17_022508E4 *param2);

int ov17_0225099C(UnkStruct_ov17_0224FCA0 *param0);

void ov17_022509AC(UnkStruct_ov17_0224FCA0 *param0);

void ov17_02250A84(UnkStruct_ov17_0224FCA0 *param0);

void ov17_02250A88(UnkStruct_ov17_0224FCA0 *param0);

void ov17_02250AD8(UnkStruct_ov17_0224FCA0 *param0);

void ov17_02250B00(UnkStruct_ov17_0224FCA0 *param0);

void ov17_02250CEC(UnkStruct_ov17_0224FCA0 *param0);

void ov17_02250D24(UnkStruct_ov17_0224FCA0 *param0);

void ov17_02250D28(UnkStruct_ov17_0224FCA0 *param0);

void ov17_02250D8C(UnkStruct_ov17_0224FCA0 *param0);

void ov17_02250DB0(UnkStruct_ov17_0224FCA0 *param0);

void ov17_02250EFC(UnkStruct_ov17_0224FCA0 *param0);

void ov17_02250F4C(SysTask *param0, void *param1);

void ov17_02250F68(UnkStruct_ov17_0224FCA0 *param0, NARC *param1);

void ov17_02250FBC(UnkStruct_ov17_0224FCA0 *param0);

void ov17_02250FE4(UnkStruct_ov17_0224FCA0 *param0);

void ov17_02251020(UnkStruct_ov17_0224FCA0 *param0);

void ov17_0225102C(SysTask *param0, void *param1);

void ov17_02251070(UnkStruct_ov17_0224FCA0 *param0);

void ov17_02251140(SysTask *param0, void *param1);

void ov17_0225122C(UnkStruct_ov17_0224FCA0 *param0, NARC *param1);

void ov17_022512E0(UnkStruct_ov17_0224FCA0 *param0);

void ov17_0225131C(UnkStruct_ov17_0224FCA0 *param0, int param1, int param2);

void ov17_02251344(UnkStruct_ov17_0224FCA0 *param0, NARC *param1);

void ov17_022513C0(UnkStruct_ov17_0224FCA0 *param0)
{
    SpriteManager_UnloadPlttObjById(param0->unk_10.unk_1C, 33004);
    SpriteManager_UnloadCharObjById(param0->unk_10.unk_1C, 33008);
    SpriteManager_UnloadCellObjById(param0->unk_10.unk_1C, 33005);
    SpriteManager_UnloadAnimObjById(param0->unk_10.unk_1C, 33005);
}

void ov17_022513F4(UnkStruct_ov17_0224FCA0 *param0, int param1, int param2, int param3, int param4)
{
    int v0;
    ManagedSprite **v1;
    int v2;
    int v3, v4, v5, v6, v7, v8;

    switch (param2) {
    case 0:
        v0 = 0;
        v2 = 1;
        v1 = param0->unk_10.unk_148[param1];
        break;
    case 1:
        v0 = param0->unk_39A.unk_82[param1];
        v2 = 17;
        v1 = param0->unk_10.unk_208[param1];
        break;
    case 2:
        v0 = param0->unk_39A.unk_82[param1] + param0->unk_39A.unk_8A[param1];
        v2 = 33;
        v1 = param0->unk_10.unk_2C8[param1];
        break;
    default:
        GF_ASSERT(FALSE);
        return;
    }

    v3 = 48 + v0;
    v4 = 32 + 32 * param4;
    v5 = param3 / 16;

    if (param3 % 16 != 0) {
        v5++;
    }

    GF_ASSERT(v5 <= ((24 * 8) / 16));

    for (v6 = 0; v6 < v5; v6++) {
        if (v1[v6] == NULL) {
            v1[v6] = SpriteSystem_NewSprite(param0->unk_10.unk_18, param0->unk_10.unk_1C, &Unk_ov17_02254CC4);
        }
    }

    v7 = 0;

    for (v8 = param3; v8 >= 16; v8 -= 16) {
        ManagedSprite_SetAnim(v1[v7], v2 + 16 - 1);
        v7++;
    }

    if ((v8 > 0) && (v7 < v5)) {
        ManagedSprite_SetAnim(v1[v7], v2 + v8 - 1);
    }

    for (v6 = 0; v6 < v5; v6++) {
        ManagedSprite_SetPositionXY(v1[v6], v3 + v6 * 16, v4);
        ManagedSprite_TickFrame(v1[v6]);
    }
}

void ov17_02251544(UnkStruct_ov17_0224FCA0 *param0)
{
    int v0, v1;

    for (v1 = 0; v1 < 4; v1++) {
        for (v0 = 0; v0 < ((24 * 8) / 16); v0++) {
            if (param0->unk_10.unk_148[v1][v0] != NULL) {
                Sprite_DeleteAndFreeResources(param0->unk_10.unk_148[v1][v0]);
            }

            if (param0->unk_10.unk_208[v1][v0] != NULL) {
                Sprite_DeleteAndFreeResources(param0->unk_10.unk_208[v1][v0]);
            }

            if (param0->unk_10.unk_2C8[v1][v0] != NULL) {
                Sprite_DeleteAndFreeResources(param0->unk_10.unk_2C8[v1][v0]);
            }
        }
    }
}

void ov17_02251598(UnkStruct_ov17_0224FCA0 *param0, int param1, u8 *param2)
{
    UnkStruct_ov17_02251598 *v0;

    *param2 = 0;
    v0 = Heap_Alloc(HEAP_ID_24, sizeof(UnkStruct_ov17_02251598));

    MI_CpuClear8(v0, sizeof(UnkStruct_ov17_02251598));

    v0->unk_00 = param0;
    v0->unk_04 = param2;

    if (param1 == 0) {
        v0->unk_08 = (192 / 2) << 8;
        v0->unk_0C = (192 / 2) << 8;
        SysTask_Start(ov17_022515F4, v0, ((30000 + 10000) + 1000));
    } else {
        v0->unk_08 = ((192 / 2) - (12 * 8) / 2) << 8;
        v0->unk_0C = ((192 / 2) + (12 * 8) / 2) << 8;
        SysTask_Start(ov17_02251688, v0, ((30000 + 10000) + 1000));
    }
}

void ov17_022515F4(SysTask *param0, void *param1)
{
    UnkStruct_ov17_02251598 *v0 = param1;

    switch (v0->unk_10) {
    case 0:
        v0->unk_08 -= 0x400;
        v0->unk_0C += 0x400;

        if (v0->unk_08 <= ((192 / 2) << 8) - (((12 * 8) / 2) << 8)) {
            v0->unk_08 = (192 / 2 - (12 * 8) / 2) << 8;
            v0->unk_0C = (192 / 2 + (12 * 8) / 2) << 8;
            v0->unk_10++;
        }

        v0->unk_00->unk_851 = 0;
        v0->unk_00->unk_852 = v0->unk_08 >> 8;
        v0->unk_00->unk_853 = 255;
        v0->unk_00->unk_854 = v0->unk_0C >> 8;
        v0->unk_00->unk_855 = 1;
        v0->unk_00->unk_856 = v0->unk_08 >> 8;
        v0->unk_00->unk_857 = 0;
        v0->unk_00->unk_858 = v0->unk_0C >> 8;
        break;
    default:
        *(v0->unk_04) = 1;
        Heap_Free(param1);
        SysTask_Done(param0);
        return;
    }
}

void ov17_02251688(SysTask *param0, void *param1)
{
    UnkStruct_ov17_02251598 *v0 = param1;

    switch (v0->unk_10) {
    case 0:
        v0->unk_08 += 0x400;
        v0->unk_0C -= 0x400;

        if (v0->unk_08 >= ((192 / 2) << 8)) {
            v0->unk_08 = (192 / 2) << 8;
            v0->unk_0C = (192 / 2) << 8;
            v0->unk_10++;
        }

        v0->unk_00->unk_851 = 0;
        v0->unk_00->unk_852 = v0->unk_08 >> 8;
        v0->unk_00->unk_853 = 255;
        v0->unk_00->unk_854 = v0->unk_0C >> 8;
        v0->unk_00->unk_855 = 1;
        v0->unk_00->unk_856 = v0->unk_08 >> 8;
        v0->unk_00->unk_857 = 0;
        v0->unk_00->unk_858 = v0->unk_0C >> 8;
        break;
    default:
        *(v0->unk_04) = 1;
        Heap_Free(param1);
        SysTask_Done(param0);
        return;
    }
}

void ov17_02251718(UnkStruct_ov17_0224FCA0 *param0, int contestantID, int param2, u8 *param3)
{
    UnkStruct_ov17_02251718 *v0;

    *param3 = 0;
    v0 = Heap_Alloc(HEAP_ID_24, sizeof(UnkStruct_ov17_02251718));

    MI_CpuClear8(v0, sizeof(UnkStruct_ov17_02251718));

    v0->unk_00 = param0->unk_10.unk_08[contestantID];
    v0->unk_04 = param3;

    if (param2 == 0) {
        v0->unk_08 = (256 + 80 / 2) << 8;
        v0->unk_0C = (192 / 2) << 8;
        SysTask_Start(ov17_02251784, v0, 50000);
    } else {
        v0->unk_08 = (256 / 2) << 8;
        v0->unk_0C = (192 / 2) << 8;
        SysTask_Start(ov17_022517F0, v0, 50000);
    }
}

void ov17_02251784(SysTask *param0, void *param1)
{
    UnkStruct_ov17_02251718 *v0 = param1;

    switch (v0->unk_10) {
    case 0:
        PokemonSprite_SetAttribute(v0->unk_00, MON_SPRITE_HIDE, 0);
        v0->unk_10++;
    case 1:
        v0->unk_08 -= 0x800;

        if (v0->unk_08 <= (256 / 2) << 8) {
            v0->unk_08 = (256 / 2) << 8;
            v0->unk_10++;
        }

        PokemonSprite_SetAttribute(v0->unk_00, MON_SPRITE_X_CENTER, v0->unk_08 >> 8);
        PokemonSprite_SetAttribute(v0->unk_00, MON_SPRITE_Y_CENTER, v0->unk_0C >> 8);
        break;
    default:
        *(v0->unk_04) = 1;
        Heap_Free(param1);
        SysTask_Done(param0);
        return;
    }
}

void ov17_022517F0(SysTask *param0, void *param1)
{
    UnkStruct_ov17_02251718 *v0 = param1;

    switch (v0->unk_10) {
    case 0:
        v0->unk_10++;
    case 1:
        v0->unk_08 -= 0x800;

        if (v0->unk_08 <= -(80 / 2) * 0x100) {
            v0->unk_10++;
        }

        PokemonSprite_SetAttribute(v0->unk_00, MON_SPRITE_X_CENTER, v0->unk_08 / 0x100);
        PokemonSprite_SetAttribute(v0->unk_00, MON_SPRITE_Y_CENTER, v0->unk_0C >> 8);
        break;
    default:
        PokemonSprite_SetAttribute(v0->unk_00, MON_SPRITE_HIDE, 1);
        *(v0->unk_04) = 1;
        Heap_Free(param1);
        SysTask_Done(param0);
        return;
    }
}

int ov17_02251860(Contest *contest, int param1)
{
    switch (contest->unk_00.competitionType) {
    case CONTEST_COMPETITION_UNK0:
        switch (param1) {
        case 0:
            return 60 * 100;
        case 2:
            return 40 * 100;
        default:
            return 0;
        }
        break;
    case CONTEST_COMPETITION_UNK1:
        switch (param1) {
        case 0:
            return 70 * 100;
        case 1:
            return 30 * 100;
        default:
            return 0;
        }
        break;
    case CONTEST_COMPETITION_LINK_OR_OFFICIAL:
        switch (param1) {
        case 0:
            return 3333;
        case 1:
            return 3333;
        case 2:
            return 3333;
        default:
            return 0;
        }
        break;
    case CONTEST_COMPETITION_PRACTICE_VISUAL:
    case CONTEST_COMPETITION_VISUAL:
        if (param1 == 0) {
            return 10000;
        }
        return 0;
    case CONTEST_COMPETITION_PRACTICE_DANCE:
    case CONTEST_COMPETITION_DANCE:
        if (param1 == 1) {
            return 10000;
        }

        return 0;
    case CONTEST_COMPETITION_PRACTICE_ACTING:
    case CONTEST_COMPETITION_ACTING:
        if (param1 == 2) {
            return 10000;
        }
        return 0;
    default:
        return 0;
    }
}

int ov17_02251914(Contest *param0, int param1)
{
    int v0 = ov17_02251860(param0, param1);
    int v1 = (24 * 8) * v0;
    v1 = (v1 + 5000) / 10000;

    return v1;
}

void ov17_02251930(Contest *param0, int param1, s16 param2[])
{
    int v0[4];
    int v1[4];
    int v2, v3, v4, v5;

    for (v4 = 0; v4 < 4; v4++) {
        switch (param1) {
        case 0:
            v0[v4] = sub_02095928(param0, v4) + sub_0209598C(param0, v4);
            break;
        case 1:
            v0[v4] = param0->unk_00.unk_118[v4].unk_04;
            break;
        case 2:
            v0[v4] = param0->unk_00.unk_118[v4].unk_06;
            break;
        default:
            GF_ASSERT(FALSE);
            return;
        }
    }

    v5 = 0;

    for (v4 = 1; v4 < 4; v4++) {
        if (v0[v5] < v0[v4]) {
            v5 = v4;
        }
    }

    v2 = ov17_02251860(param0, param1);
    v3 = v2 / v0[v5];

    for (v4 = 0; v4 < 4; v4++) {
        v1[v4] = v0[v4] * v3;
        v1[v4] = (v1[v4] + 50) / 100;
    }

    for (v4 = 0; v4 < 4; v4++) {
        switch (param1) {
        case 0:
            param2[v4] = v1[v4];
            break;
        case 1:
            param2[v4] = v1[v4];
            break;
        case 2:
            param2[v4] = v1[v4];
            break;
        }
    }
}

void ov17_02251A1C(UnkStruct_ov17_0224FCA0 *param0)
{
    int v0;

    switch (param0->unk_00->unk_00.competitionType) {
    case CONTEST_COMPETITION_UNK0:
        ov17_02251930(param0->unk_00, 0, param0->unk_39A.unk_3A);
        ov17_02251930(param0->unk_00, 2, param0->unk_39A.unk_4A);
        break;
    case CONTEST_COMPETITION_UNK1:
        ov17_02251930(param0->unk_00, 0, param0->unk_39A.unk_3A);
        ov17_02251930(param0->unk_00, 1, param0->unk_39A.unk_42);
        break;
    case CONTEST_COMPETITION_LINK_OR_OFFICIAL:
        ov17_02251930(param0->unk_00, 0, param0->unk_39A.unk_3A);
        ov17_02251930(param0->unk_00, 1, param0->unk_39A.unk_42);
        ov17_02251930(param0->unk_00, 2, param0->unk_39A.unk_4A);
        break;
    case CONTEST_COMPETITION_PRACTICE_VISUAL:
    case CONTEST_COMPETITION_VISUAL:
        ov17_02251930(param0->unk_00, 0, param0->unk_39A.unk_3A);
        break;
    case CONTEST_COMPETITION_PRACTICE_DANCE:
    case CONTEST_COMPETITION_DANCE:
        ov17_02251930(param0->unk_00, 1, param0->unk_39A.unk_42);
        break;
    case CONTEST_COMPETITION_PRACTICE_ACTING:
    case CONTEST_COMPETITION_ACTING:
        ov17_02251930(param0->unk_00, 2, param0->unk_39A.unk_4A);
        break;
    }

    for (v0 = 0; v0 < 4; v0++) {
        param0->unk_39A.unk_52[v0] = param0->unk_39A.unk_3A[v0] + param0->unk_39A.unk_42[v0] + param0->unk_39A.unk_4A[v0];
    }

    {
        s32 v1, v2;

        v2 = 0;

        for (v0 = 1; v0 < 4; v0++) {
            if (param0->unk_39A.unk_3A[v2] < param0->unk_39A.unk_3A[v0]) {
                v2 = v0;
            }
        }

        v1 = param0->unk_39A.unk_3A[v2];

        for (v0 = 0; v0 < 4; v0++) {
            param0->unk_39A.unk_5A[v0] = 100 * param0->unk_39A.unk_3A[v0] / v1;
        }

        v2 = 0;

        for (v0 = 1; v0 < 4; v0++) {
            if (param0->unk_39A.unk_42[v2] < param0->unk_39A.unk_42[v0]) {
                v2 = v0;
            }
        }

        v1 = param0->unk_39A.unk_42[v2];

        for (v0 = 0; v0 < 4; v0++) {
            param0->unk_39A.unk_62[v0] = 100 * param0->unk_39A.unk_42[v0] / v1;
        }

        v2 = 0;

        for (v0 = 1; v0 < 4; v0++) {
            if (param0->unk_39A.unk_4A[v2] < param0->unk_39A.unk_4A[v0]) {
                v2 = v0;
            }
        }

        v1 = param0->unk_39A.unk_4A[v2];

        for (v0 = 0; v0 < 4; v0++) {
            param0->unk_39A.unk_6A[v0] = 100 * param0->unk_39A.unk_4A[v0] / v1;
        }
    }

    {
        int v3;

        v3 = ov17_02251914(param0->unk_00, 0);

        for (v0 = 0; v0 < 4; v0++) {
            param0->unk_39A.unk_82[v0] = v3 * param0->unk_39A.unk_5A[v0] / 100;
        }

        v3 = ov17_02251914(param0->unk_00, 1);

        for (v0 = 0; v0 < 4; v0++) {
            param0->unk_39A.unk_8A[v0] = v3 * param0->unk_39A.unk_62[v0] / 100;
        }

        v3 = ov17_02251914(param0->unk_00, 2);

        for (v0 = 0; v0 < 4; v0++) {
            param0->unk_39A.unk_92[v0] = v3 * param0->unk_39A.unk_6A[v0] / 100;
        }

        for (v0 = 0; v0 < 4; v0++) {
            param0->unk_39A.unk_7A[v0] = param0->unk_39A.unk_82[v0] + param0->unk_39A.unk_8A[v0] + param0->unk_39A.unk_92[v0];
        }
    }

    {
        s32 v4[4];
        s32 v5[4];
        s32 v6[4];
        int v7, v8, v9;

        for (v7 = 0; v7 < 4; v7++) {
            v5[v7] = v7;
            v6[v7] = param0->unk_39A.unk_7A[v7];
            v4[v7] = Contest_GetRNGNext(param0->unk_00);
        }

        for (v7 = 0; v7 < 4 - 1; v7++) {
            for (v8 = 4 - 1; v8 > v7; v8--) {
                if ((v6[v8 - 1] < v6[v8]) || ((v6[v8 - 1] == v6[v8]) && (v4[v8 - 1] < v4[v8]))) {
                    v9 = v6[v8];
                    v6[v8] = v6[v8 - 1];
                    v6[v8 - 1] = v9;

                    v9 = v5[v8];
                    v5[v8] = v5[v8 - 1];
                    v5[v8 - 1] = v9;

                    v9 = v4[v8];
                    v4[v8] = v4[v8 - 1];
                    v4[v8 - 1] = v9;
                }
            }
        }

        for (v7 = 0; v7 < CONTEST_NUM_PARTICIPANTS; v7++) {
            param0->unk_39A.unk_35[v7] = v5[v7];
            param0->unk_00->unk_00.unk_118[v5[v7]].contestPlacement = v7;
        }
    }
}
