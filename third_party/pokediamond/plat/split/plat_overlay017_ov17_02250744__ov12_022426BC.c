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
#include "dpcall/GfGfxLoader_LoadScrnData.h"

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

static void FormatContestAnnouncerMessage(UnkStruct_ov17_0224FCA0 *param0, enum ContestAnnouncerMessageFormatting messageFormatting, const UnkStruct_ov17_022508E4 *param2);
static void ov17_022508E4(UnkStruct_ov17_0224FCA0 *param0, MessageLoader *messageLoader, u32 messageID, enum ContestAnnouncerMessageFormatting messageFormatting, const UnkStruct_ov17_022508E4 *param4);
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

void ov17_02250744(UnkStruct_ov17_0224FCA0 *param0);

void ov17_022507C4(UnkStruct_ov17_022507C4 *param0);

void FormatContestAnnouncerMessage(UnkStruct_ov17_0224FCA0 *param0, enum ContestAnnouncerMessageFormatting messageFormatting, const UnkStruct_ov17_022508E4 *param2);

void ov17_022508E4(UnkStruct_ov17_0224FCA0 *param0, MessageLoader *messageLoader, u32 messageID, enum ContestAnnouncerMessageFormatting messageFormatting, const UnkStruct_ov17_022508E4 *param4);

void ov17_02250968(UnkStruct_ov17_0224FCA0 *param0, u32 announcerMessagesID, const UnkStruct_ov17_022508E4 *param2);

int ov17_0225099C(UnkStruct_ov17_0224FCA0 *param0);

void ov17_022509AC(UnkStruct_ov17_0224FCA0 *param0)
{
    int v0;

    Graphics_LoadTilesToBgLayer(NARC_INDEX_CONTEST__GRAPHIC__CONTEST_BG, 22, param0->unk_10.unk_20, 3, 0, 0, 1, HEAP_ID_24);
    GfGfxLoader_LoadScrnData(NARC_INDEX_CONTEST__GRAPHIC__CONTEST_BG, 21, param0->unk_10.unk_20, 3, 0, 0, 1, HEAP_ID_24);
    Bg_ClearTilemap(param0->unk_10.unk_20, 1);
    PaletteData_LoadBufferFromFileStart(param0->unk_10.unk_C0, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_BG, 34, HEAP_ID_24, 0, 0, 0);
    PaletteData_LoadBufferFromFileStart(param0->unk_10.unk_C0, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_BG, 35, HEAP_ID_24, 0, PALETTE_SIZE_BYTES, PLTT_DEST(13));

    v0 = Options_Frame(param0->unk_00->options);

    LoadMessageBoxGraphics(param0->unk_10.unk_20, 1, 1, 15, v0, HEAP_ID_24);
    PaletteData_LoadBufferFromFileStart(param0->unk_10.unk_C0, NARC_INDEX_GRAPHIC__PL_WINFRAME, GetMessageBoxPaletteNARCMember(v0), HEAP_ID_24, 0, PALETTE_SIZE_BYTES, PLTT_DEST(14));
    Bg_ClearTilemap(param0->unk_10.unk_20, 2);
}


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
