#include "applications/easy_chat/ov20_021D4728.h"

#include <nitro.h>
#include <string.h>

#include "constants/heap.h"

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
#include "sys_task.h"
#include "sys_task_manager.h"
#include "text.h"

typedef struct {
    void *unk_00;
    NNSG2dCellDataBank *unk_04;
    void *unk_08;
    NNSG2dAnimBankData *unk_0C;
} UnkStruct_ov20_021D4B2C;

typedef struct UnkStruct_ov20_021D4AD4_t {
    UnkStruct_ov20_021D2128 *unk_00;
    const EasyChatApp *unk_04;
    const EasyChatWordList *unk_08;
    BgConfig *unk_0C;
    SpriteList *unk_10;
    Sprite *unk_14;
    Sprite *unk_18;
    UnkStruct_ov20_021D4B2C unk_1C;
    u16 unk_2C[8][77];
    SysTask *unk_4FC;
} UnkStruct_ov20_021D4AD4;

typedef struct {
    UnkStruct_ov20_021D4AD4 *unk_00;
    int unk_04;
    u16 unk_08;
    u16 unk_0A;
    u16 unk_0C;
    u16 unk_0E;
    u16 unk_10;
    u16 unk_12;
    u16 unk_14;
    u16 unk_16;
} UnkStruct_ov20_021D4BA4;

void ov20_021D4874(UnkStruct_ov20_021D4AD4 *param0, NARC *param1);
void ov20_021D48C4(UnkStruct_ov20_021D4AD4 *param0, NARC *param1);
void ov20_021D498C(Window *param0, BgConfig *param1, const String *param2, int param3);
void ov20_021D4A24(UnkStruct_ov20_021D4AD4 *param0, NARC *param1);
void ov20_021D4AD4(UnkStruct_ov20_021D4AD4 *param0);
void ov20_021D4AF8(UnkStruct_ov20_021D4B2C *param0, NARC *param1, u32 param2, u32 param3);
void ov20_021D4B2C(UnkStruct_ov20_021D4B2C *param0);
void ov20_021D4C40(SysTask *param0, void *param1);
Sprite *ov20_021D4B40(UnkStruct_ov20_021D4AD4 *param0, NNSG2dImageProxy *param1, NNSG2dImagePaletteProxy *param2, UnkStruct_ov20_021D4B2C *param3, int param4, int param5, int param6, int param7);

UnkStruct_ov20_021D4AD4 *ov20_021D4728(UnkStruct_ov20_021D2128 *param0, const EasyChatApp *param1, const EasyChatWordList *param2);

void ov20_021D4764(UnkStruct_ov20_021D4AD4 *param0);

void ov20_021D4774(UnkStruct_ov20_021D4AD4 *param0, NARC *param1);

void ov20_021D4874(UnkStruct_ov20_021D4AD4 *param0, NARC *param1);

void ov20_021D48C4(UnkStruct_ov20_021D4AD4 *param0, NARC *param1);

extern const s16 Unk_ov20_021D52EC[4];

void ov20_021D498C(Window *param0, BgConfig *param1, const String *param2, int param3);

void ov20_021D4A24(UnkStruct_ov20_021D4AD4 *param0, NARC *param1);

void ov20_021D4AD4(UnkStruct_ov20_021D4AD4 *param0)
{
    if (param0->unk_14) {
        Sprite_Delete(param0->unk_14);
    }

    if (param0->unk_18) {
        Sprite_Delete(param0->unk_18);
    }

    ov20_021D4B2C(&param0->unk_1C);
}

void ov20_021D4AF8(UnkStruct_ov20_021D4B2C *param0, NARC *param1, u32 param2, u32 param3)
{
    param0->unk_00 = Graphics_GetCellBankFromOpenNARC(param1, param2, 1, &(param0->unk_04), HEAP_ID_35);
    param0->unk_08 = Graphics_GetAnimBankFromOpenNARC(param1, param3, 1, &(param0->unk_0C), HEAP_ID_35);
}

void ov20_021D4B2C(UnkStruct_ov20_021D4B2C *param0)
{
    Heap_Free(param0->unk_00);
    Heap_Free(param0->unk_08);
}

Sprite *ov20_021D4B40(UnkStruct_ov20_021D4AD4 *param0, NNSG2dImageProxy *param1, NNSG2dImagePaletteProxy *param2, UnkStruct_ov20_021D4B2C *param3, int param4, int param5, int param6, int param7)
{
    SpriteResourcesHeader v0;
    SpriteListTemplate v1;
    Sprite *v2;

    v0.imageProxy = param1;
    v0.paletteProxy = param2;
    v0.cellBank = param3->unk_04;
    v0.cellAnimBank = param3->unk_0C;
    v0.priority = param6;
    v0.charData = NULL;
    v0.multiCellBank = NULL;
    v0.multiCellAnimBank = NULL;
    v0.isVRamTransfer = 0;

    v1.list = param0->unk_10;
    v1.resourceData = &v0;
    v1.position.x = param4 * FX32_ONE;
    v1.position.y = (param5 + 192) * FX32_ONE;
    v1.position.z = 0;
    v1.priority = param7;
    v1.vramType = NNS_G2D_VRAM_TYPE_2DSUB;
    v1.heapID = HEAP_ID_35;

    v2 = SpriteList_Add(&v1);

    if (v2) {
        Sprite_SetAnimateFlag(v2, 1);
        Sprite_SetAnimSpeed(v2, ((FX32_ONE * 2) / 2));
    }

    return v2;
}

void ov20_021D4BA4(UnkStruct_ov20_021D4AD4 *param0);

BOOL ov20_021D4C2C(UnkStruct_ov20_021D4AD4 *param0);

void ov20_021D4C40(SysTask *param0, void *param1);

void ov20_021D4DBC(UnkStruct_ov20_021D4AD4 *param0, BOOL param1);

void ov20_021D4DF4(UnkStruct_ov20_021D4AD4 *param0, int param1, int param2);
