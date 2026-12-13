#include "applications/easy_chat/ov20_021D2EA4.h"

#include <nitro.h>
#include <string.h>

#include "applications/easy_chat/main.h"
#include "applications/easy_chat/ov20_021D2098.h"
#include "applications/easy_chat/struct_ov20_021D2128_decl.h"

#include "bg_window.h"
#include "charcode.h"
#include "colored_arrow.h"
#include "easy_chat_word_list.h"
#include "easy_chat_words.h"
#include "font.h"
#include "graphics.h"
#include "heap.h"
#include "message.h"
#include "narc.h"
#include "render_window.h"
#include "sprite.h"
#include "string_gf.h"
#include "string_template.h"
#include "text.h"

typedef struct {
    s16 unk_00;
    s16 unk_02;
} UnkStruct_ov20_021D34CC;

typedef struct {
    String *unk_00;
    const u16 *unk_04;
    int unk_08;
} UnkStruct_ov20_021D33C8;

typedef struct UnkStruct_ov20_021D30F8_t {
    UnkStruct_ov20_021D2128 *unk_00;
    const EasyChatApp *unk_04;
    const EasyChatWordList *unk_08;
    Window unk_0C;
    Window unk_1C;
    Window unk_2C;
    Sprite *unk_3C;
    Sprite *unk_40;
    Sprite *unk_44;
    MessageLoader *unk_48;
    String *unk_4C;
    ColoredArrow *unk_50;
    UnkStruct_ov20_021D34CC unk_54[2];
    u32 unk_5C;
    u32 unk_60;
    UnkStruct_ov20_021D33C8 unk_64;
    u16 unk_70[10][16];
} UnkStruct_ov20_021D30F8;

static void ov20_021D30A4(UnkStruct_ov20_021D30F8 *param0, NARC *param1);
static void ov20_021D30F8(UnkStruct_ov20_021D30F8 *param0);
static void ov20_021D312C(UnkStruct_ov20_021D30F8 *param0);
static void ov20_021D3184(UnkStruct_ov20_021D30F8 *param0);
static u32 ov20_021D32D0(UnkStruct_ov20_021D30F8 *param0);
static void ov20_021D33C8(UnkStruct_ov20_021D33C8 *param0, UnkStruct_ov20_021D30F8 *param1);
static void ov20_021D33F4(UnkStruct_ov20_021D33C8 *param0);
static int ov20_021D3400(UnkStruct_ov20_021D33C8 *param0, String *param1);
static void ov20_021D34CC(const UnkStruct_ov20_021D34CC *param0, UnkStruct_ov20_021D34CC *param1);
static void ov20_021D34E0(const UnkStruct_ov20_021D34CC *param0, UnkStruct_ov20_021D34CC *param1);
static void ov20_021D34F4(Window *param0, const UnkStruct_ov20_021D34CC *param1);
static void ov20_021D351C(UnkStruct_ov20_021D30F8 *param0, Window *param1, const UnkStruct_ov20_021D34CC *param2, u16 param3);
static void ov20_021D375C(UnkStruct_ov20_021D30F8 *param0, BOOL param1);

UnkStruct_ov20_021D30F8 *ov20_021D2EA4(UnkStruct_ov20_021D2128 *param0, const EasyChatApp *param1, const EasyChatWordList *param2)
{
    UnkStruct_ov20_021D30F8 *v0 = Heap_Alloc(HEAP_ID_35, sizeof(UnkStruct_ov20_021D30F8));

    v0->unk_00 = param0;
    v0->unk_04 = param1;
    v0->unk_08 = param2;
    v0->unk_3C = NULL;
    v0->unk_40 = NULL;
    v0->unk_44 = NULL;
    v0->unk_4C = String_Init(128, HEAP_ID_35);
    v0->unk_48 = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0x182, HEAP_ID_35);
    v0->unk_50 = ColoredArrow_New(HEAP_ID_35);

    return v0;
}

void ov20_021D2EF0(UnkStruct_ov20_021D30F8 *param0);

void ov20_021D2F50(UnkStruct_ov20_021D30F8 *param0, NARC *param1);

void ov20_021D30A4(UnkStruct_ov20_021D30F8 *param0, NARC *param1);

void ov20_021D30F8(UnkStruct_ov20_021D30F8 *param0);

void ov20_021D312C(UnkStruct_ov20_021D30F8 *param0);

void ov20_021D3184(UnkStruct_ov20_021D30F8 *param0);

void ov20_021D3228(UnkStruct_ov20_021D30F8 *param0);

u32 ov20_021D32D0(UnkStruct_ov20_021D30F8 *param0);

void ov20_021D33C8(UnkStruct_ov20_021D33C8 *param0, UnkStruct_ov20_021D30F8 *param1);

void ov20_021D33F4(UnkStruct_ov20_021D33C8 *param0);

int ov20_021D3400(UnkStruct_ov20_021D33C8 *param0, String *param1);

void ov20_021D34CC(const UnkStruct_ov20_021D34CC *param0, UnkStruct_ov20_021D34CC *param1);

void ov20_021D34E0(const UnkStruct_ov20_021D34CC *param0, UnkStruct_ov20_021D34CC *param1);

void ov20_021D34F4(Window *param0, const UnkStruct_ov20_021D34CC *param1);

void ov20_021D351C(UnkStruct_ov20_021D30F8 *param0, Window *param1, const UnkStruct_ov20_021D34CC *param2, u16 param3);

u32 ov20_021D3574(const UnkStruct_ov20_021D30F8 *param0);

void ov20_021D3578(UnkStruct_ov20_021D30F8 *param0, u32 param1);

void ov20_021D3684(UnkStruct_ov20_021D30F8 *param0);

void ov20_021D3690(UnkStruct_ov20_021D30F8 *param0);

void ov20_021D369C(UnkStruct_ov20_021D30F8 *param0, BOOL param1);

void ov20_021D36B0(UnkStruct_ov20_021D30F8 *param0);

void ov20_021D36D0(UnkStruct_ov20_021D30F8 *param0);

void ov20_021D3700(UnkStruct_ov20_021D30F8 *param0, int param1);

void ov20_021D375C(UnkStruct_ov20_021D30F8 *param0, BOOL param1);

void ov20_021D3790(UnkStruct_ov20_021D30F8 *param0, int param1);

void ov20_021D381C(UnkStruct_ov20_021D30F8 *param0, int param1);

void ov20_021D384C(UnkStruct_ov20_021D30F8 *param0);
