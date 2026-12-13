#include "pch/global_pch.h"
#define Graphics_GetAnimBank GfGfxLoader_GetAnimBank
#define Graphics_GetCellBank GfGfxLoader_GetCellBank
#define Graphics_LoadImageMapping GfGfxLoader_LoadImageMapping
#define Graphics_LoadPartialPalette GfGfxLoader_PartiallyLoadPalette
#include "applications/easy_chat/ov20_021D2098.h"

#include <nitro.h>
#include <string.h>

#include "applications/easy_chat/categories.h"
#include "applications/easy_chat/main.h"
#include "applications/easy_chat/ov20_021D2EA4.h"
#include "applications/easy_chat/ov20_021D3864.h"
#include "applications/easy_chat/ov20_021D40E8.h"
#include "applications/easy_chat/ov20_021D4728.h"
#include "applications/easy_chat/struct_ov20_021D30F8_decl.h"
#include "applications/easy_chat/struct_ov20_021D3980_decl.h"
#include "applications/easy_chat/struct_ov20_021D4210_decl.h"
#include "applications/easy_chat/struct_ov20_021D4AD4_decl.h"

#include "bg_window.h"
#include "easy_chat_word_list.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "narc.h"
#include "render_oam.h"
#include "screen_fade.h"
#include "sprite.h"
#include "sprite_util.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"

typedef struct UnkStruct_ov20_021D2128_t {
    SysTask *unk_00;
    SysTask *unk_04;
    SysTask *unk_08[4];
    const EasyChatApp *unk_18;
    const EasyChatWordList *unk_1C;
    BgConfig *unk_20;
    SpriteList *unk_24;
    G2dRenderer unk_28;
    NNSG2dImageProxy unk_1B4[2];
    NNSG2dImagePaletteProxy unk_1FC[2];
    NNSG2dCellDataBank *unk_224[2];
    NNSG2dCellAnimBankData *unk_22C[2];
    void *unk_234[2];
    void *unk_23C[2];
    UnkStruct_ov20_021D30F8 *unk_244;
    UnkStruct_ov20_021D3980 *unk_248;
    EasyChatCategoriesContext *unk_24C;
    UnkStruct_ov20_021D4210 *unk_250;
    UnkStruct_ov20_021D4AD4 *unk_254;
} UnkStruct_ov20_021D2128;

typedef struct {
    UnkStruct_ov20_021D2128 *unk_00;
    const EasyChatApp *unk_04;
    const EasyChatWordList *unk_08;
    u32 unk_0C;
    int unk_10;
    int unk_14;
} UnkStruct_ov20_021D2238;

void ov20_021D2178(SysTask *param0, void *param1);
void ov20_021D217C(SysTask *param0, void *param1);
void ov20_021D2238(UnkStruct_ov20_021D2238 *param0);
void ov20_021D2260(SysTask *param0, void *param1);
void ov15_021D8AB4(UnkStruct_ov20_021D2238 *param0);
void ov20_021D2414(SysTask *param0, void *param1);
void ov20_021D24EC(UnkStruct_ov20_021D2238 *param0);
void ov20_021D2570(SysTask *param0, void *param1);
void ov20_021D25C0(SysTask *param0, void *param1);
void ov20_021D25EC(SysTask *param0, void *param1);
void ov20_021D2630(SysTask *param0, void *param1);
void ov20_021D2660(SysTask *param0, void *param1);
void ov20_021D26D8(SysTask *param0, void *param1);
void ov20_021D2740(SysTask *param0, void *param1);
void ov20_021D27E4(SysTask *param0, void *param1);
void ov20_021D2848(SysTask *param0, void *param1);
void ov20_021D28E8(SysTask *param0, void *param1);
void ov20_021D29BC(SysTask *param0, void *param1);
void ov20_021D2A9C(SysTask *param0, void *param1);
void ov20_021D2B74(SysTask *param0, void *param1);
void ov20_021D2B94(SysTask *param0, void *param1);
void ov20_021D2BB4(SysTask *param0, void *param1);
void ov20_021D2BD4(SysTask *param0, void *param1);
void ov20_021D2BF4(SysTask *param0, void *param1);
void ov20_021D2C44(SysTask *param0, void *param1);
void ov20_021D2C60(SysTask *param0, void *param1);
void ov20_021D2CB0(SysTask *param0, void *param1);
void ov20_021D2D00(SysTask *param0, void *param1);
void ov20_021D2D1C(SysTask *param0, void *param1);
void ov20_021D2D3C(SysTask *param0, void *param1);
void ov20_021D2D84(SysTask *param0, void *param1);
void ov20_021D2DA0(SysTask *param0, void *param1);
void ov20_021D2DBC(SysTask *param0, void *param1);
void ov20_021D2DD8(SysTask *param0, void *param1);

UnkStruct_ov20_021D2128 *ov20_021D2098(const EasyChatApp *param0, const EasyChatWordList *param1);

void ov20_021D2128(UnkStruct_ov20_021D2128 *param0);

SysTask *ov20_021D2170(SysTaskFunc param0, void *param1, int param2);

void ov20_021D2178(SysTask *param0, void *param1);

void ov20_021D217C(SysTask *param0, void *param1);

void ov20_021D21A0(UnkStruct_ov20_021D2128 *param0, int param1);

BOOL ov20_021D21F8(UnkStruct_ov20_021D2128 *param0);

BOOL ov20_021D2210(UnkStruct_ov20_021D2128 *param0, int param1);

void ov20_021D2238(UnkStruct_ov20_021D2238 *param0);

void ov20_021D2260(SysTask *param0, void *param1);

void ov15_021D8AB4(UnkStruct_ov20_021D2238 *param0)
{
    UnkStruct_ov20_021D2128 *v0 = param0->unk_00;

    NNS_G2dInitImagePaletteProxy(&(v0->unk_1FC[0]));
    NNS_G2dInitImagePaletteProxy(&(v0->unk_1FC[1]));

    NNS_G2dInitImageProxy(&(v0->unk_1B4[0]));
    NNS_G2dInitImageProxy(&(v0->unk_1B4[1]));

    // D/P loads straight from NARC 76 (graphic/pmsi) instead of an open NARC handle
    Graphics_LoadImageMapping(76, 9, TRUE, 0, 0, NNS_G2D_VRAM_TYPE_2DMAIN, 0, HEAP_ID_35, &(v0->unk_1B4[0]));
    Graphics_LoadPartialPalette(76, 10, NNS_G2D_VRAM_TYPE_2DMAIN, 0, HEAP_ID_35, &(v0->unk_1FC[0]));

    v0->unk_234[0] = Graphics_GetCellBank(76, 7, TRUE, &(v0->unk_224[0]), HEAP_ID_35);
    v0->unk_23C[0] = Graphics_GetAnimBank(76, 8, TRUE, &(v0->unk_22C[0]), HEAP_ID_35);
    v0->unk_234[1] = NULL;
    v0->unk_23C[1] = NULL;
}

void ov20_021D2414(SysTask *param0, void *param1);

void ov20_021D24EC(UnkStruct_ov20_021D2238 *param0);

void ov20_021D2570(SysTask *param0, void *param1);

void ov20_021D25C0(SysTask *param0, void *param1);

void ov20_021D25EC(SysTask *param0, void *param1);

void ov20_021D2630(SysTask *param0, void *param1);

void ov20_021D2660(SysTask *param0, void *param1);

void ov20_021D26D8(SysTask *param0, void *param1);

void ov20_021D2740(SysTask *param0, void *param1);

void ov20_021D27E4(SysTask *param0, void *param1);

void ov20_021D2848(SysTask *param0, void *param1);

void ov20_021D28E8(SysTask *param0, void *param1);

void ov20_021D29BC(SysTask *param0, void *param1);

void ov20_021D2A9C(SysTask *param0, void *param1);

void ov20_021D2B74(SysTask *param0, void *param1);

void ov20_021D2B94(SysTask *param0, void *param1);

void ov20_021D2BB4(SysTask *param0, void *param1);

void ov20_021D2BD4(SysTask *param0, void *param1);

void ov20_021D2BF4(SysTask *param0, void *param1);

void ov20_021D2C44(SysTask *param0, void *param1);

void ov20_021D2C60(SysTask *param0, void *param1);

void ov20_021D2CB0(SysTask *param0, void *param1);

void ov20_021D2D00(SysTask *param0, void *param1);

void ov20_021D2D1C(SysTask *param0, void *param1);

void ov20_021D2D3C(SysTask *param0, void *param1);

void ov20_021D2D84(SysTask *param0, void *param1);

void ov20_021D2DA0(SysTask *param0, void *param1);

void ov20_021D2DBC(SysTask *param0, void *param1);

void ov20_021D2DD8(SysTask *param0, void *param1);

u32 ov20_021D2DF4(UnkStruct_ov20_021D2128 *param0);

BgConfig *ov20_021D2E04(UnkStruct_ov20_021D2128 *param0);

SpriteList *ov20_021D2E08(UnkStruct_ov20_021D2128 *param0);

void ov20_021D2E0C(UnkStruct_ov20_021D2128 *param0, SpriteResourcesHeader *param1, u32 param2, u32 param3);

Sprite *ov20_021D2E50(UnkStruct_ov20_021D2128 *param0, SpriteResourcesHeader *param1, u32 param2, u32 param3, u32 param4, int param5);
