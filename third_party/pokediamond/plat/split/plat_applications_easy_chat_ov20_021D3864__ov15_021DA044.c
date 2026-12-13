#include "applications/easy_chat/ov20_021D3864.h"

#include <nitro.h>
#include <string.h>

#include "applications/easy_chat/main.h"
#include "applications/easy_chat/ov20_021D2098.h"
#include "applications/easy_chat/struct_ov20_021D2128_decl.h"

#include "bg_window.h"
#include "easy_chat_word_list.h"
#include "font.h"
#include "graphics.h"
#include "heap.h"
#include "message.h"
#include "narc.h"
#include "sprite.h"
#include "string_gf.h"
#include "text.h"

typedef struct UnkStruct_ov20_021D3980_t {
    UnkStruct_ov20_021D2128 *unk_00;
    const EasyChatApp *unk_04;
    const EasyChatWordList *unk_08;
    Sprite *unk_0C;
} UnkStruct_ov20_021D3980;

void ov20_021D390C(BgConfig *param0, const WindowTemplate *param1, u32 param2);
static void ov20_021D3980(UnkStruct_ov20_021D3980 *param0);

UnkStruct_ov20_021D3980 *ov20_021D3864(UnkStruct_ov20_021D2128 *param0, const EasyChatApp *param1, const EasyChatWordList *param2);

void ov20_021D3880(UnkStruct_ov20_021D3980 *param0);

void ov20_021D3898(UnkStruct_ov20_021D3980 *param0, NARC *param1);

void ov20_021D390C(BgConfig *param0, const WindowTemplate *param1, u32 param2)
{
    Window v0;
    String *v1;
    u32 v2;

    Window_AddFromTemplate(param0, &v0, param1);
    Window_ClearAndCopyToVRAM(&v0);
    Window_FillTilemap(&v0, 14);

    v1 = MessageBank_GetNewStringFromNARC(26, 387, param2, 35);
    v2 = ((param1->width * 8) - Font_CalcMaxLineWidth(FONT_SYSTEM, v1, 0)) / 2;

    Text_AddPrinterWithParamsAndColor(&v0, FONT_SYSTEM, v1, v2, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 14), NULL);
    Window_LoadTiles(&v0);
    String_Free(v1);
    Window_Remove(&v0);
}

void ov20_021D3980(UnkStruct_ov20_021D3980 *param0);

void ov20_021D39BC(UnkStruct_ov20_021D3980 *param0);

void ov20_021D39C8(UnkStruct_ov20_021D3980 *param0);

void ov20_021D39D4(UnkStruct_ov20_021D3980 *param0, BOOL param1);

BOOL ov20_021D39E0(UnkStruct_ov20_021D3980 *param0);

void ov20_021D39EC(UnkStruct_ov20_021D3980 *param0, int param1);

void ov20_021D3A2C(UnkStruct_ov20_021D3980 *param0);

void ov20_021D3A40(UnkStruct_ov20_021D3980 *param0);
