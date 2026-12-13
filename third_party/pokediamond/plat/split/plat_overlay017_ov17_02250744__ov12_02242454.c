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
static void ov17_02250F4C(SysTask *param0, void *param1);
void ov17_02250F68(UnkStruct_ov17_0224FCA0 *param0, NARC *param1);
void ov17_02250FBC(UnkStruct_ov17_0224FCA0 *param0);
void ov17_0225122C(UnkStruct_ov17_0224FCA0 *param0, NARC *param1);
void ov17_022512E0(UnkStruct_ov17_0224FCA0 *param0);
static void ov17_022515F4(SysTask *param0, void *param1);
static void ov17_02251688(SysTask *param0, void *param1);
static void ov17_02251784(SysTask *param0, void *param1);
static void ov17_022517F0(SysTask *param0, void *param1);
static void ov17_0225102C(SysTask *param0, void *param1);
static void ov17_02251070(UnkStruct_ov17_0224FCA0 *param0);
static void ov17_02251140(SysTask *param0, void *param1);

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

void ov17_02250744(UnkStruct_ov17_0224FCA0 *param0)
{
    int v0, v1;

    for (v0 = 0; v0 < CONTEST_NUM_PARTICIPANTS; v0++) {
        v1 = param0->unk_39A.unk_30[v0];

        GF_ASSERT(param0->unk_10.pokemonSpriteDataArray[v1].tiles == NULL);

        param0->unk_10.pokemonSpriteDataArray[v1].tiles = Heap_Alloc(HEAP_ID_24, (32 * 10 * 10));
        param0->unk_10.unk_08[v1] = sub_02095484(param0->unk_10.unk_04, v0, param0->unk_10.unk_00->contestMons[v1], 2, &param0->unk_10.pokemonSpriteDataArray[v1], HEAP_ID_24, Unk_ov17_02254BF4[v0][0], Unk_ov17_02254BF4[v0][1], Unk_ov17_02254BF4[v0][2]);
    }
}

void ov17_022507C4(UnkStruct_ov17_022507C4 *param0)
{
    int v0;

    for (v0 = 0; v0 < 4; v0++) {
        PokemonSprite_Delete(param0->unk_08[v0]);
        Heap_Free(param0->pokemonSpriteDataArray[v0].tiles);
        param0->pokemonSpriteDataArray[v0].tiles = NULL;
    }
}

void FormatContestAnnouncerMessage(UnkStruct_ov17_0224FCA0 *param0, enum ContestAnnouncerMessageFormatting messageFormatting, const UnkStruct_ov17_022508E4 *param2)
{
    u32 messageID;

    if (messageFormatting != CONTEST_ANNOUNCER_MESSAGE_FORMATTING_NONE) {
        GF_ASSERT(param2 != NULL);
    }

    switch (messageFormatting) {
    case CONTEST_ANNOUNCER_MESSAGE_FORMATTING_NONE:
        break;
    case CONTEST_ANNOUNCER_MESSAGE_FORMATTING_UNUSED1:
        messageID = Contest_GetContestRankTitleMessageID(param0->unk_00->unk_00.contestRank, param0->unk_00->unk_00.competitionType, param0->unk_00->isLinkContest);
        StringTemplate_SetContestRankName(param0->unk_10.contestResultsTemplate, 0, messageID);
        break;
    case CONTEST_ANNOUNCER_MESSAGE_FORMATTING_UNUSED2:
        StringTemplate_SetString(param0->unk_10.contestResultsTemplate, 0, param0->unk_00->unk_00.trainerNames[param2->contestantID], param0->unk_00->unk_00.trainerGenders[param2->contestantID], 1, GAME_LANGUAGE);
        StringTemplate_SetNickname(param0->unk_10.contestResultsTemplate, 1, Pokemon_GetBoxPokemon(param0->unk_10.unk_00->contestMons[param2->contestantID]));
        break;
    case CONTEST_ANNOUNCER_MESSAGE_FORMATTING_WINNER_ANNOUNCEMENT:
        StringTemplate_SetNumber(param0->unk_10.contestResultsTemplate, 0, param2->contestantEntryNum, 1, 0, 1);
        StringTemplate_SetString(param0->unk_10.contestResultsTemplate, 1, param0->unk_00->unk_00.trainerNames[param2->contestantID], param0->unk_00->unk_00.trainerGenders[param2->contestantID], 1, GAME_LANGUAGE);
        StringTemplate_SetNickname(param0->unk_10.contestResultsTemplate, 2, Pokemon_GetBoxPokemon(param0->unk_10.unk_00->contestMons[param2->contestantID]));
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }
}

void ov17_022508E4(UnkStruct_ov17_0224FCA0 *param0, MessageLoader *messageLoader, u32 messageID, enum ContestAnnouncerMessageFormatting messageFormatting, const UnkStruct_ov17_022508E4 *param4)
{
    String *message;
    int textRenderDelay;

    if (param0->unk_00->isLinkContest == FALSE) {
        textRenderDelay = Options_TextFrameDelay(param0->unk_00->options);
    } else {
        textRenderDelay = TEXT_SPEED_FAST;
    }

    message = MessageLoader_GetNewString(messageLoader, messageID);
    FormatContestAnnouncerMessage(param0, messageFormatting, param4);

    StringTemplate_Format(param0->unk_10.contestResultsTemplate, param0->unk_10.unk_BC, message);
    Window_FillTilemap(&param0->unk_10.unk_24[0], 0xff);

    param0->unk_10.unk_388 = Text_AddPrinterWithParams(&param0->unk_10.unk_24[0], FONT_MESSAGE, param0->unk_10.unk_BC, 0, 0, textRenderDelay, NULL);

    String_Free(message);
}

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

void ov17_022513C0(UnkStruct_ov17_0224FCA0 *param0);

void ov17_022513F4(UnkStruct_ov17_0224FCA0 *param0, int param1, int param2, int param3, int param4);

void ov17_02251544(UnkStruct_ov17_0224FCA0 *param0);

void ov17_02251598(UnkStruct_ov17_0224FCA0 *param0, int param1, u8 *param2);

void ov17_022515F4(SysTask *param0, void *param1);

void ov17_02251688(SysTask *param0, void *param1);

void ov17_02251718(UnkStruct_ov17_0224FCA0 *param0, int contestantID, int param2, u8 *param3);

void ov17_02251784(SysTask *param0, void *param1);

void ov17_022517F0(SysTask *param0, void *param1);

int ov17_02251860(Contest *contest, int param1);

int ov17_02251914(Contest *param0, int param1);

void ov17_02251930(Contest *param0, int param1, s16 param2[]);

void ov17_02251A1C(UnkStruct_ov17_0224FCA0 *param0);
