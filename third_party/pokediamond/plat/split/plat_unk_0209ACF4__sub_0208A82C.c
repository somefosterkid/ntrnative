#include "unk_0209ACF4.h"

#include <nitro.h>
#include <string.h>

#include "field/field_system.h"
#include "overlay005/fieldmap.h"

#include "battle_tower_save.h"
#include "bg_window.h"
#include "colored_arrow.h"
#include "easy_chat_args.h"
#include "easy_chat_sentence.h"
#include "field_message.h"
#include "field_task.h"
#include "heap.h"
#include "message.h"
#include "render_window.h"
#include "save_player.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "text.h"
#include "unk_0203D1B8.h"

#include "res/text/bank/easy_chat.h"

typedef struct {
    FieldSystem *fieldSystem;
    String *unk_04;
    String *unk_08;
    StringTemplate *unk_0C;
    MessageLoader *unk_10;
    ColoredArrow *unk_14;
    Window unk_18;
    Window unk_28;
    Window unk_38;
    EasyChatSentence unk_48;
    EasyChatArgs *unk_50;
    int unk_54;
    int unk_58;
    int unk_5C;
    int unk_60;
    int unk_64;
    Window *unk_68;
} UnkStruct_0209AD84;

static void sub_0209AD84(UnkStruct_0209AD84 *param0);
static void sub_0209ADBC(UnkStruct_0209AD84 *param0);
static BOOL sub_0209AE14(FieldTask *param0);
static void sub_0209B084(UnkStruct_0209AD84 *param0, int param1, BOOL param2);
static BOOL sub_0209B100(UnkStruct_0209AD84 *param0);
static void sub_0209B110(UnkStruct_0209AD84 *param0);
static void sub_0209B12C(UnkStruct_0209AD84 *param0);
static void sub_0209B1CC(UnkStruct_0209AD84 *param0);
void sub_0209B1D8(UnkStruct_0209AD84 *param0);
static void sub_0209B27C(UnkStruct_0209AD84 *param0);
static int sub_0209B288(UnkStruct_0209AD84 *param0);

void sub_0209ACF4(FieldTask *param0);

void sub_0209AD84(UnkStruct_0209AD84 *param0);

void sub_0209ADBC(UnkStruct_0209AD84 *param0);

BOOL sub_0209AE14(FieldTask *param0);

void sub_0209B084(UnkStruct_0209AD84 *param0, int param1, BOOL param2);

BOOL sub_0209B100(UnkStruct_0209AD84 *param0);

void sub_0209B110(UnkStruct_0209AD84 *param0);

void sub_0209B12C(UnkStruct_0209AD84 *param0);

void sub_0209B1CC(UnkStruct_0209AD84 *param0);

void sub_0209B1D8(UnkStruct_0209AD84 *param0)
{
    Window *v0 = &(param0->unk_38);

    if (Window_IsInUse(v0) == 0) {
        int v1;

        LoadStandardWindowGraphics(param0->fieldSystem->bgConfig, 3, 165, 11, 0, HEAP_ID_FIELD3);
        Window_Add(param0->fieldSystem->bgConfig, v0, 3, 25, 13, 6, 4, 13, 141);
        Window_FillTilemap(v0, 15);

        for (v1 = 0; v1 < 2; v1++) {
            MessageLoader_GetString(param0->unk_10, v1 + 14, param0->unk_08);
            Text_AddPrinterWithParams(v0, FONT_SYSTEM, param0->unk_08, 12, v1 * 16, TEXT_SPEED_NO_TRANSFER, NULL);
        }

        ColoredArrow_Print(param0->unk_14, v0, 0, 0);
    }

    param0->unk_68 = v0;
    param0->unk_5C = 0;
    param0->unk_60 = 2;

    Window_DrawStandardFrame(v0, 0, 165, 11);
}

void sub_0209B27C(UnkStruct_0209AD84 *param0);

int sub_0209B288(UnkStruct_0209AD84 *param0);
