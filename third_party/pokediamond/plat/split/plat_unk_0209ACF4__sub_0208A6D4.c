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

void sub_0209AD84(UnkStruct_0209AD84 *param0);
void sub_0209ADBC(UnkStruct_0209AD84 *param0);
BOOL sub_0209AE14(FieldTask *param0);
void sub_0209B084(UnkStruct_0209AD84 *param0, int param1, BOOL param2);
BOOL sub_0209B100(UnkStruct_0209AD84 *param0);
void sub_0209B110(UnkStruct_0209AD84 *param0);
void sub_0209B12C(UnkStruct_0209AD84 *param0);
void sub_0209B1CC(UnkStruct_0209AD84 *param0);
void sub_0209B1D8(UnkStruct_0209AD84 *param0);
void sub_0209B27C(UnkStruct_0209AD84 *param0);
int sub_0209B288(UnkStruct_0209AD84 *param0);

void sub_0209ACF4(FieldTask *param0);

void sub_0209AD84(UnkStruct_0209AD84 *param0);

void sub_0209ADBC(UnkStruct_0209AD84 *param0);

BOOL sub_0209AE14(FieldTask *param0);

void sub_0209B084(UnkStruct_0209AD84 *param0, int param1, BOOL param2)
{
    Window *v0 = &(param0->unk_18);

    if (param2) {
        MessageLoader_GetString(param0->unk_10, param1, param0->unk_04);
        StringTemplate_Format(param0->unk_0C, param0->unk_08, param0->unk_04);
    } else {
        MessageLoader_GetString(param0->unk_10, param1, param0->unk_08);
    }

    if (Window_IsInUse(v0) == 0) {
        FieldMessage_AddWindow(param0->fieldSystem->bgConfig, v0, 3);
        FieldMessage_DrawWindow(v0, SaveData_GetOptions(param0->fieldSystem->saveData));
    } else {
        FieldMessage_ClearWindow(v0);
        Window_DrawMessageBoxWithScrollCursor(v0, 0, 1024 - (18 + 12), 10);
    }

    param0->unk_58 = FieldMessage_Print(v0, param0->unk_08, SaveData_GetOptions(param0->fieldSystem->saveData), 1);
}

BOOL sub_0209B100(UnkStruct_0209AD84 *param0)
{
    return FieldMessage_FinishedPrinting(param0->unk_58);
}

void sub_0209B110(UnkStruct_0209AD84 *param0)
{
    Window *v0 = &(param0->unk_18);

    if (Window_IsInUse(v0)) {
        Window_EraseMessageBox(v0, 0);
    }
}

void sub_0209B12C(UnkStruct_0209AD84 *param0);

void sub_0209B1CC(UnkStruct_0209AD84 *param0);

void sub_0209B1D8(UnkStruct_0209AD84 *param0);

void sub_0209B27C(UnkStruct_0209AD84 *param0);

int sub_0209B288(UnkStruct_0209AD84 *param0);
