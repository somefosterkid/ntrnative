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
#include "dpcall/GfGfxLoader_LoadScrnData.h"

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

void ov20_021D30A4(UnkStruct_ov20_021D30F8 *param0, NARC *param1);
void ov15_021D97E4(UnkStruct_ov20_021D30F8 *param0);
void ov20_021D30F8(UnkStruct_ov20_021D30F8 *param0);
void ov20_021D312C(UnkStruct_ov20_021D30F8 *param0);
void ov20_021D3184(UnkStruct_ov20_021D30F8 *param0);
u32 ov20_021D32D0(UnkStruct_ov20_021D30F8 *param0);
void ov20_021D33C8(UnkStruct_ov20_021D33C8 *param0, UnkStruct_ov20_021D30F8 *param1);
void ov20_021D33F4(UnkStruct_ov20_021D33C8 *param0);
int ov20_021D3400(UnkStruct_ov20_021D33C8 *param0, String *param1);
void ov20_021D34CC(const UnkStruct_ov20_021D34CC *param0, UnkStruct_ov20_021D34CC *param1);
void ov20_021D34E0(const UnkStruct_ov20_021D34CC *param0, UnkStruct_ov20_021D34CC *param1);
void ov20_021D34F4(Window *param0, const UnkStruct_ov20_021D34CC *param1);
void ov20_021D351C(UnkStruct_ov20_021D30F8 *param0, Window *param1, const UnkStruct_ov20_021D34CC *param2, u16 param3);
void ov20_021D375C(UnkStruct_ov20_021D30F8 *param0, BOOL param1);

UnkStruct_ov20_021D30F8 *ov20_021D2EA4(UnkStruct_ov20_021D2128 *param0, const EasyChatApp *param1, const EasyChatWordList *param2);

void ov20_021D2EF0(UnkStruct_ov20_021D30F8 *param0);

void ov15_021D9694(UnkStruct_ov20_021D30F8 *param0)
{
    BgConfig *v0;
    u32 v1;

    v0 = ov20_021D2E04(param0->unk_00);

    ov15_021D97E4(param0);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__PMSI, 0, v0, 0, 0, 0, 1, HEAP_ID_35);

    v1 = Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__PMSI, 1, v0, 0, 0, 0, 1, HEAP_ID_35);
    v1 /= 0x20;

    Window_Add(v0, &param0->unk_0C, 0, 3, 1, 27, 4, 0, v1);
    v1 += 108;

    Window_Add(v0, &param0->unk_1C, 0, 2, 21, 27, 2, 11, v1);
    v1 += 54;

    Window_Add(v0, &param0->unk_2C, 0, 23, 15, 8, 4, 11, v1);
    v1 += 32;

    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__PL_WINFRAME, 0, v0, 0, v1, 0, 0, HEAP_ID_35);
    param0->unk_60 = v1;
    v1 += 9;

    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__PL_WINFRAME, 24, 0, 14 * 0x20, 0x20, HEAP_ID_35);
    LoadMessageBoxGraphics(v0, BG_LAYER_MAIN_0, v1, 15, EasyChat_GetFrame(param0->unk_04), HEAP_ID_35);
    Window_DrawMessageBox(&param0->unk_1C, v1, 15);
    Window_PutToTilemap(&param0->unk_0C);
    Window_PutToTilemap(&param0->unk_1C);

    ov20_021D312C(param0);
    ov20_021D3228(param0);
    ov20_021D3578(param0, 0);
    ov20_021D3184(param0);

    Bg_CopyTilemapBufferToVRAM(v0, 0);
}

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
