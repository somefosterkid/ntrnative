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
#include "dpcall/GfGfxLoader_LoadScrnData.h"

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

void ov15_021DAFAC(UnkStruct_ov20_021D4AD4 *param0);
void ov15_021DAFF8(UnkStruct_ov20_021D4AD4 *param0);
void ov15_021DB100(Window *param0, BgConfig *param1, const String *param2, int param3);
void ov15_021DB154(UnkStruct_ov20_021D4AD4 *param0);
static void ov20_021D4AF8(UnkStruct_ov20_021D4B2C *param0, enum NarcID param1, u32 param2, u32 param3);
static Sprite *ov20_021D4B40(UnkStruct_ov20_021D4AD4 *param0, NNSG2dImageProxy *param1, NNSG2dImagePaletteProxy *param2, UnkStruct_ov20_021D4B2C *param3, int param4, int param5, int param6, int param7);

void ov15_021DAEB4(UnkStruct_ov20_021D4AD4 *param0)
{
    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__PMSI, 21, 4, 0, 0x40, HEAP_ID_35);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__PMSI, 11, param0->unk_0C, 4, 0, 0, 1, HEAP_ID_35);

    ov15_021DAFAC(param0);
    ov15_021DAFF8(param0);

    if (EasyChat_GetMode(param0->unk_04) == 0) {
        Bg_CopyToTilemapRect(param0->unk_0C, 4, 3, 3, 11, 7, param0->unk_2C[3], 0, 0, 11, 7);
        Bg_CopyToTilemapRect(param0->unk_0C, 4, 3, 14, 11, 7, param0->unk_2C[4], 0, 0, 11, 7);
    } else {
        Bg_CopyToTilemapRect(param0->unk_0C, 4, 3, 3, 11, 7, param0->unk_2C[0], 0, 0, 11, 7);
        Bg_CopyToTilemapRect(param0->unk_0C, 4, 3, 14, 11, 7, param0->unk_2C[7], 0, 0, 11, 7);
    }

    ov15_021DB154(param0);
    Bg_CopyTilemapBufferToVRAM(param0->unk_0C, 4);
}

extern const u16 Unk_ov20_021D4874_v0[8];

void ov15_021DAFAC(UnkStruct_ov20_021D4AD4 *param0)
{
    int v1;
    void *v2;
    NNSG2dScreenData *v3;

    for (v1 = 0; v1 < NELEMS(Unk_ov20_021D4874_v0); v1++) {
        v2 = Graphics_GetScrnData(NARC_INDEX_GRAPHIC__PMSI, Unk_ov20_021D4874_v0[v1], 1, &v3, HEAP_ID_35);

        if (v2) {
            MI_CpuCopy16(v3->rawData, param0->unk_2C[v1], 77 * 2);
            DC_FlushRange(param0->unk_2C[v1], 77 * 2);
            Heap_Free(v2);
        }
    }
}

void ov15_021DAFF8(UnkStruct_ov20_021D4AD4 *param0)
{
    String *v0, *v1, *v5, *v6;
    void *v2;
    NNSG2dCharacterData *v3;

    Font_InitManager(FONT_SUBSCREEN, HEAP_ID_SYSTEM);
    v0 = MessageBank_GetNewStringFromNARC(0x1A, 0x182, 0xB, 0x23);
    v1 = MessageBank_GetNewStringFromNARC(0x1A, 0x182, 0xC, 0x23);
    v5 = MessageBank_GetNewStringFromNARC(0x1A, 0x182, 0xD, 0x23);
    v6 = MessageBank_GetNewStringFromNARC(0x1A, 0x182, 0xE, 0x23);
    v2 = Graphics_GetCharData(NARC_INDEX_GRAPHIC__PMSI, 20, 1, &v3, 0x23);
    if (v2) {
        Window v4;

        Window_Init(&v4);
        v4.bgConfig = param0->unk_0C;
        v4.width = 11;
        v4.height = 57;
        v4.colorMode = 0;
        v4.pixels = v3->pRawData;
        ov15_021DB100(&v4, param0->unk_0C, v0, 0);
        ov15_021DB100(&v4, param0->unk_0C, v1, 16);
        v4.pixels = (u8 *)(v3->pRawData) + (11 * 7 * 4 * 0x20);
        ov15_021DB100(&v4, param0->unk_0C, v5, 0);
        ov15_021DB100(&v4, param0->unk_0C, v6, 16);
        DC_FlushRange(v3->pRawData, v3->szByte);
        Bg_LoadTiles(param0->unk_0C, 4, v3->pRawData, v3->szByte, 0);
        Heap_Free(v2);
    }

    String_Free(v5);
    String_Free(v6);
    String_Free(v0);
    String_Free(v1);
    Font_Free(FONT_SUBSCREEN);
}

extern const s16 Unk_ov20_021D52EC[4];

void ov15_021DB100(Window *param0, BgConfig *param1, const String *param2, int param3)
{
    int v0;
    u32 v2;

    v2 = (88 - Font_CalcMaxLineWidth(FONT_SUBSCREEN, param2, 0)) / 2;

    for (v0 = 0; v0 < NELEMS(Unk_ov20_021D52EC); v0++) {
        Text_AddPrinterWithParamsAndColor(param0, FONT_SUBSCREEN, param2, v2, Unk_ov20_021D52EC[v0] + param3, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 3), NULL);
    }
}

void ov15_021DB154(UnkStruct_ov20_021D4AD4 *param0)
{
    NNSG2dImagePaletteProxy v0;
    NNSG2dImageProxy v1;

    NNS_G2dInitImagePaletteProxy(&v0);
    NNS_G2dInitImageProxy(&v1);

    Graphics_LoadPartialPalette(NARC_INDEX_GRAPHIC__PMSI, 25, NNS_G2D_VRAM_TYPE_2DSUB, 0, 35, &v0);
    Graphics_LoadImageMapping(NARC_INDEX_GRAPHIC__PMSI, 24, 1, 0, 0, NNS_G2D_VRAM_TYPE_2DSUB, 0, 35, &v1);

    ov20_021D4AF8(&(param0->unk_1C), NARC_INDEX_GRAPHIC__PMSI, 22, 23);

    param0->unk_14 = ov20_021D4B40(param0, &v1, &v0, &param0->unk_1C, 192, 56, 0, 0);
    Sprite_SetAnim(param0->unk_14, 0);
    Sprite_SetDrawFlag(param0->unk_14, FALSE);

    param0->unk_18 = ov20_021D4B40(param0, &v1, &v0, &param0->unk_1C, 192, 136, 0, 0);
    Sprite_SetAnim(param0->unk_18, 2);
    Sprite_SetDrawFlag(param0->unk_18, FALSE);
}
