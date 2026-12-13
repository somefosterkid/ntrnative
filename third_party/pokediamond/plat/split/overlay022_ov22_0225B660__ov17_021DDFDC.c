#include "names/plat_overlay022_ov22_0225B660__ov17_021DDB58.h"
#include "overlay022/ov22_0225B660.h"

#include <nitro.h>
#include <string.h>

#include "constants/graphics.h"

#include "struct_defs/dress_up_photo.h"
#include "struct_defs/struct_02029C88.h"
#include "struct_defs/struct_02041DC8.h"

#include "overlay022/ov22_02255094.h"
#include "overlay022/ov22_0225AF8C.h"
#include "overlay022/struct_ov22_0225A0E4.h"
#include "overlay022/struct_ov22_0225AF8C.h"
#include "overlay022/struct_ov22_0225B1BC_decl.h"

#include "bg_window.h"
#include "font.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "overlay_manager.h"
#include "pokemon.h"
#include "screen_fade.h"
#include "sprite.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "text.h"
#include "unk_0202419C.h"
#include "unk_020298BC.h"
#include "unk_02094EDC.h"

typedef struct {
    const DressUpPhoto *photo;
    const UnkStruct_02029C88 *unk_04;
    u32 unk_08;
    u32 unk_0C;
    UnkStruct_ov22_0225B1BC *unk_10;
    UnkStruct_ov22_0225A0E4 unk_14;
    Sprite *unk_1FC;
    Window *unk_200;
} UnkStruct_ov22_0225B85C;

void ov22_0225B848(void *param0);
void ov22_0225B85C(UnkStruct_ov22_0225B85C *param0);
void ov22_0225B910(UnkStruct_ov22_0225B85C *param0);
void ov22_0225B964(UnkStruct_ov22_0225B85C *param0);
static void ov22_0225BA00(UnkStruct_ov22_0225B85C *param0);
void ov22_0225BA40(UnkStruct_ov22_0225B85C *param0);
static void ov22_0225BAA8(UnkStruct_ov22_0225B85C *param0);
void ov22_0225BAD0(UnkStruct_ov22_0225B85C *param0);
static void ov22_0225BB00(UnkStruct_ov22_0225B85C *param0);
static void ov22_0225BC18(UnkStruct_ov22_0225B85C *param0);

int ov22_0225B660(ApplicationManager *appMan, int *param1);

int ov22_0225B738(ApplicationManager *appMan, int *param1);

int ov22_0225B7FC(ApplicationManager *appMan, int *param1);

void ov22_0225B848(void *param0);

void ov22_0225B85C(UnkStruct_ov22_0225B85C *param0);

void ov22_0225B910(UnkStruct_ov22_0225B85C *param0);

void ov22_0225B964(UnkStruct_ov22_0225B85C *param0);

void ov22_0225BA00(UnkStruct_ov22_0225B85C *param0);

void ov22_0225BA40(UnkStruct_ov22_0225B85C *param0);

void ov22_0225BAA8(UnkStruct_ov22_0225B85C *param0);

void ov22_0225BAD0(UnkStruct_ov22_0225B85C *param0);

void ov22_0225BB00(UnkStruct_ov22_0225B85C *param0);

void ov22_0225BC18(UnkStruct_ov22_0225B85C *param0);

/* D/P ov17_021DDE50: Platinum twin; D/P passes the NARC index NARC_INDEX_GRAPHIC__IMAGECLIP (no opened NARC field) / message bank 337 */
void ov17_021DDE50(UnkStruct_ov22_0225B85C *param0);

/* D/P ov17_021DDFDC: Platinum twin; D/P passes the NARC index NARC_INDEX_GRAPHIC__IMAGECLIP (no opened NARC field) / message bank 337 */
void ov17_021DDFDC(UnkStruct_ov22_0225B85C *param0)
{
    VecFx32 v0;
    int v1, v2;
    int v3;
    u16 word;
    StringTemplate *v5;
    String *v6;
    String *v7;
    MessageLoader *v8 = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 337, HEAP_ID_13);
    GF_ASSERT(v8);
    v5 = StringTemplate_Default(HEAP_ID_13);

    Sprite_SetAnim(param0->unk_1FC, 5);
    v0.x = 48 << FX32_SHIFT;
    v0.y = 144 << FX32_SHIFT;
    v0.z = 0;
    Sprite_SetPosition(param0->unk_1FC, &v0);

    v7 = String_Init(12, HEAP_ID_13);
    DressUpPhoto_SetTrainerName(param0->photo, v7);

    v3 = Font_CalcStringWidth(FONT_SYSTEM, v7, 0);
    v1 = 128 - (v3 / 2);
    v2 = 7;

    Text_AddPrinterWithParamsAndColor(param0->unk_200, FONT_SYSTEM, v7, v1, v2, TEXT_SPEED_INSTANT, TEXT_COLOR(1, 2, 0), NULL);
    String_Free(v7);

    word = DressUpPhoto_GetTitleWord(param0->photo);
    StringTemplate_SetEasyChatWord(v5, 0, word);

    v7 = String_Init(200, HEAP_ID_13);
    v6 = MessageLoader_GetNewString(v8, 45);
    StringTemplate_Format(v5, v7, v6);

    v3 = Font_CalcStringWidth(FONT_SYSTEM, v7, 0);
    v1 = 128 - (v3 / 2);
    v2 = 27;

    Text_AddPrinterWithParamsAndColor(param0->unk_200, FONT_SYSTEM, v7, v1, v2, TEXT_SPEED_INSTANT, TEXT_COLOR(1, 2, 0), NULL);
    String_Free(v7);
    String_Free(v6);
    MessageLoader_Free(v8);
    StringTemplate_Free(v5);
}

/* D/P ov17_021DE0F4: Platinum twin; D/P passes the NARC index NARC_INDEX_GRAPHIC__IMAGECLIP (no opened NARC field) / message bank 337 */
void ov17_021DE0F4(UnkStruct_ov22_0225B85C *param0)
{
    int contestRank;
    StringTemplate *v1;
    String *v2;
    String *v3;
    int v4;
    Pokemon *v5;
    BoxPokemon *v6;
    MessageLoader *v7;
    int v8, v9;
    int v10;

    Sprite_SetAnim(param0->unk_1FC, param0->unk_08);

    contestRank = sub_0202A5D0(param0->unk_04);
    v1 = StringTemplate_Default(HEAP_ID_13);
    v2 = String_Init(200, HEAP_ID_13);

    StringTemplate_SetContestTypeName(v1, 0, Contest_GetContestTypeMessageID(param0->unk_08));
    StringTemplate_SetContestRankName(v1, 1, Contest_GetRankMessageID(contestRank));

    v4 = sub_0202A544(param0->unk_04);
    sub_0202A524(param0->unk_04, v2);
    StringTemplate_SetString(v1, 3, v2, v4, 1, GAME_LANGUAGE);

    v5 = Pokemon_New(HEAP_ID_13);
    sub_0202A560(param0->unk_04, v5);
    v6 = Pokemon_GetBoxPokemon(v5);
    StringTemplate_SetNickname(v1, 4, v6);
    Heap_Free(v5);

    v7 = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 337, HEAP_ID_13);
    GF_ASSERT(v7);

    v3 = MessageLoader_GetNewString(v7, 43);
    StringTemplate_Format(v1, v2, v3);
    String_Free(v3);
    v10 = Font_CalcStringWidth(FONT_SYSTEM, v2, 0);
    v8 = 128 - (v10 / 2);
    v9 = 7;
    Text_AddPrinterWithParamsAndColor(param0->unk_200, FONT_SYSTEM, v2, v8, v9, TEXT_SPEED_INSTANT, TEXT_COLOR(1, 2, 0), NULL);

    v3 = MessageLoader_GetNewString(v7, 44);
    StringTemplate_Format(v1, v2, v3);
    String_Free(v3);
    v10 = Font_CalcStringWidth(FONT_SYSTEM, v2, 0);
    v8 = 128 - (v10 / 2);
    v9 = 27;
    Text_AddPrinterWithParamsAndColor(param0->unk_200, FONT_SYSTEM, v2, v8, v9, TEXT_SPEED_INSTANT, TEXT_COLOR(1, 2, 0), NULL);

    String_Free(v2);
    MessageLoader_Free(v7);
    StringTemplate_Free(v1);
}
