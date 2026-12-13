#include "overlay017/ov17_022476F8.h"

#include <nitro.h>
#include <string.h>

#include "overlay017/struct_ov17_022476F8.h"
#include "overlay017/struct_ov17_0224792C.h"
#include "overlay017/struct_ov17_02247A48.h"

#include "bg_window.h"
#include "game_options.h"
#include "heap.h"
#include "math_util.h"
#include "message.h"
#include "narc.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "sound_playback.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "text.h"

#include "res/text/bank/contest_visual_competition.h"

enum VisualContestMessageFormatting {
    VISUAL_CONTEST_MESSAGE_FORMAT_NONE,
    VISUAL_CONTEST_MESSAGE_FORMAT_STRING_NICKNAME
};

typedef struct VisualContestMessage {
    u16 messageID;
    u8 stringTemplateFormatting;
} VisualContestMessage;

typedef struct {
    u8 *unk_00;
    ManagedSprite *unk_04;
    s32 unk_08;
    s32 unk_0C;
    fx32 unk_10;
    u8 unk_14;
    u16 unk_16;
} UnkStruct_ov17_022477B8;

extern const SpriteTemplate Unk_ov17_022543F8;

extern const VisualContestMessage Unk_ov17_0225442C[15];

void include_ov17_022476F8(void);
void ov17_02247840(SysTask *param0, void *param1);

void ov17_022476F8(UnkStruct_ov17_022476F8 *param0, int param1)
{
    if (param0->unk_08[param1] == NULL) {
        GF_ASSERT(param0->pokemonSpriteDataArray[param1].tiles == NULL);
        return;
    }

    PokemonSprite_Delete(param0->unk_08[param1]);
    Heap_Free(param0->pokemonSpriteDataArray[param1].tiles);

    param0->unk_08[param1] = NULL;
    param0->pokemonSpriteDataArray[param1].tiles = NULL;
}

void ov17_02247734(UnkStruct_ov17_022476F8 *param0)
{
    int v0;

    for (v0 = 0; v0 < 4; v0++) {
        ov17_022476F8(param0, v0);
    }
}

void ov17_0224774C(SpriteSystem *param0, SpriteManager *param1, NARC *param2);

void ov17_02247798(SpriteManager *param0);

void ov17_022477B8(UnkStruct_ov17_02247A48 *param0, int param1, int param2, fx32 param3, int param4);

void ov17_02247840(SysTask *param0, void *param1);

void ov17_022478D0(UnkStruct_ov17_02247A48 *param0, int param1);

void ov17_02247918(UnkStruct_ov17_02247A48 *param0);

void ov17_VisualContest_FormatString(UnkStruct_ov17_02247A48 *param0, enum VisualContestMessageFormatting stringTemplateFormatting, const UnkStruct_ov17_0224792C *param2);

void ov17_02247990(UnkStruct_ov17_02247A48 *param0, MessageLoader *param1, u32 messageID, enum VisualContestMessageFormatting stringTemplateFormatting, const UnkStruct_ov17_0224792C *param4);

void ov17_02247A08(UnkStruct_ov17_02247A48 *param0, u32 param1, const UnkStruct_ov17_0224792C *param2);

int ov17_02247A3C(UnkStruct_ov17_02247A48 *param0);

void include_ov17_022476F8(void);
