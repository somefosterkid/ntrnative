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

void ov17_022476F8(UnkStruct_ov17_022476F8 *param0, int param1);

void ov17_02247734(UnkStruct_ov17_022476F8 *param0);

void ov17_0224774C(SpriteSystem *param0, SpriteManager *param1, NARC *param2);

void ov17_02247798(SpriteManager *param0)
{
    SpriteManager_UnloadCharObjById(param0, 33002);
    SpriteManager_UnloadCellObjById(param0, 33002);
    SpriteManager_UnloadAnimObjById(param0, 33002);
}

void ov17_022477B8(UnkStruct_ov17_02247A48 *param0, int param1, int param2, fx32 param3, int param4)
{
    UnkStruct_ov17_022477B8 *v0 = Heap_Alloc(HEAP_ID_22, sizeof(UnkStruct_ov17_022477B8));
    MI_CpuClear8(v0, sizeof(UnkStruct_ov17_022477B8));

    v0->unk_04 = SpriteSystem_NewSprite(param0->unk_0C.unk_1C, param0->unk_0C.unk_20, &Unk_ov17_022543F8);
    ManagedSprite_SetPositionXYWithSubscreenOffset(v0->unk_04, param1, param2, (256 * FX32_ONE));

    if (param4 == 1) {
        ManagedSprite_SetAnim(v0->unk_04, 1);
    }

    Sprite_TickFrame(v0->unk_04->sprite);

    v0->unk_08 = param1 << 8;
    v0->unk_0C = param2 << 8;
    v0->unk_00 = &param0->unk_4F7;
    param0->unk_4F7++;

    SysTask_Start(ov17_02247840, v0, 50000);
    Sound_PlayEffect(SEQ_SE_DP_CON_003_sseq);
}

void ov17_02247840(SysTask *param0, void *param1)
{
    UnkStruct_ov17_022477B8 *v0 = param1;
    s32 v1;

    switch (v0->unk_14) {
    case 0:
        v1 = CalcSineDegrees_FX32(v0->unk_10) * 8 / FX32_ONE;
        v0->unk_10 += (6 << FX32_SHIFT);
        v0->unk_0C -= 0x100;

        ManagedSprite_SetPositionXYWithSubscreenOffset(v0->unk_04, v0->unk_08 / 0x100 + v1, v0->unk_0C / 0x100, (256 * FX32_ONE));

        v0->unk_16++;

        if ((v0->unk_16 >= 60) || (v0->unk_0C <= (-32 * 0x100))) {
            v0->unk_14++;
        }
        break;
    default:
        Sprite_DeleteAndFreeResources(v0->unk_04);
        (*(v0->unk_00))--;
        Heap_Free(param1);
        SysTask_Done(param0);
        return;
    }
}

void ov17_022478D0(UnkStruct_ov17_02247A48 *param0, int param1)
{
    PokemonSpriteTemplate v0;

    GF_ASSERT(param0->unk_0C.unk_18 == NULL);

    SpriteSystem_SetTrainerFrontSpriteTemplate(&v0, param0->unk_00->unk_00.unk_10[param1].unk_0A);
    param0->unk_0C.unk_18 = PokemonSpriteManager_CreateSprite(param0->unk_0C.unk_04, &v0, 320, 32, (-0x200 - 0x40), 3, NULL, NULL);
}

void ov17_02247918(UnkStruct_ov17_02247A48 *param0)
{
    if (param0->unk_0C.unk_18 == NULL) {
        return;
    }

    PokemonSprite_Delete(param0->unk_0C.unk_18);
    param0->unk_0C.unk_18 = NULL;
}

void ov17_VisualContest_FormatString(UnkStruct_ov17_02247A48 *param0, enum VisualContestMessageFormatting stringTemplateFormatting, const UnkStruct_ov17_0224792C *param2)
{
    if (stringTemplateFormatting != 0) {
        GF_ASSERT(param2 != NULL);
    }

    switch (stringTemplateFormatting) {
    case VISUAL_CONTEST_MESSAGE_FORMAT_NONE:
        break;
    case VISUAL_CONTEST_MESSAGE_FORMAT_STRING_NICKNAME:
        StringTemplate_SetString(param0->unk_0C.unk_3C, 0, param0->unk_00->unk_00.trainerNames[param2->contestantID], param0->unk_00->unk_00.trainerGenders[param2->contestantID], 1, GAME_LANGUAGE);
        StringTemplate_SetNickname(param0->unk_0C.unk_3C, 1, Pokemon_GetBoxPokemon(param0->unk_0C.unk_00->contestMons[param2->contestantID]));
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }
}

void ov17_02247990(UnkStruct_ov17_02247A48 *param0, MessageLoader *param1, u32 messageID, enum VisualContestMessageFormatting stringTemplateFormatting, const UnkStruct_ov17_0224792C *param4)
{
    String *message;
    int textDelay;

    if (param0->unk_00->isLinkContest == FALSE) {
        textDelay = Options_TextFrameDelay(param0->unk_00->options);
    } else {
        textDelay = TEXT_SPEED_FAST;
    }

    message = MessageLoader_GetNewString(param1, messageID);
    ov17_VisualContest_FormatString(param0, stringTemplateFormatting, param4);

    StringTemplate_Format(param0->unk_0C.unk_3C, param0->unk_0C.unk_40, message);
    Window_FillTilemap(&param0->unk_0C.unk_28[0], 0xff);

    param0->unk_0C.unk_C4 = Text_AddPrinterWithParams(&param0->unk_0C.unk_28[0], FONT_MESSAGE, param0->unk_0C.unk_40, 0, 0, textDelay, NULL);
    String_Free(message);
}

void ov17_02247A08(UnkStruct_ov17_02247A48 *param0, u32 param1, const UnkStruct_ov17_0224792C *param2)
{
    GF_ASSERT(param1 < NELEMS(Unk_ov17_0225442C));

    u32 messageID = Unk_ov17_0225442C[param1].messageID;
    enum VisualContestMessageFormatting stringTemplateFormatting = Unk_ov17_0225442C[param1].stringTemplateFormatting;

    ov17_02247990(param0, param0->unk_0C.visualCompetitionMessages, messageID, stringTemplateFormatting, param2);
}

int ov17_02247A3C(UnkStruct_ov17_02247A48 *param0)
{
    return Text_IsPrinterActive(param0->unk_0C.unk_C4);
}

void include_ov17_022476F8(void);
