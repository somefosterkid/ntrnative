#include "names/plat_overlay022_ov22_0225A428__ov17_021DCA80.h"
#include "overlay022/ov22_0225A428.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/struct_02095C60.h"

#include "overlay022/ov22_022597BC.h"
#include "overlay022/struct_ov22_02256BAC.h"
#include "overlay022/struct_ov22_022597BC.h"
#include "overlay022/struct_ov22_022599A0.h"
#include "overlay022/struct_ov22_0225A428.h"
#include "overlay022/struct_ov22_0225A914.h"
#include "overlay022/struct_ov22_0225AB54.h"
#include "overlay022/struct_ov22_0225AD68.h"
#include "overlay022/struct_ov22_0225AE9C.h"

#include "bg_window.h"
#include "font.h"
#include "game_options.h"
#include "message.h"
#include "narc.h"
#include "render_window.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "sys_task.h"
#include "text.h"
#include "unk_02095AF0.h"

void ov22_0225A6E0(UnkStruct_ov22_022597BC *param0, BgConfig *param1);
void ov22_0225A718(BgConfig *param0, const Options *options);
void ov22_0225A748(Window **param0, BgConfig *param1, int param2, int param3, int param4, int param5, int param6, BOOL param7);
void ov22_0225A7B8(UnkStruct_ov22_022597BC *param0);
void ov22_0225A7C0(Window *param0);
s32 ov22_0225A7CC(Window *param0, int param1, int param2, int param3, int param4, int param5, u32 param6);
s32 ov22_0225A814(Window *param0, int param1, int param2, int param3, int param4, int param5, u32 param6, String **param7);
s32 ov22_0225A860(Window *param0, enum NarcID narcID, int param2, int param3, int param4, int param5, TextColor param6, u32 param7);
s32 ov22_0225A8B4(Window *param0, enum NarcID narcID, int param2, int param3, int param4, int param5, u32 param6, u32 param7, String **param8);
void ov22_0225A914(UnkStruct_ov22_0225A914 *param0, SpriteList *param1, SpriteResourceCollection **param2, int param3);
void ov22_0225A9C8(UnkStruct_ov22_0225A914 *param0, int param1);
void ov22_0225AA10(UnkStruct_ov22_0225A914 *param0, SpriteResourceCollection **param1);
void ov22_0225AB54(UnkStruct_ov22_0225AB54 *param0, SpriteList *param1, SpriteResourceCollection **param2, int param3, BgConfig *param4, UnkStruct_02095C60 *param5);
void ov22_0225AC58(UnkStruct_ov22_0225AB54 *param0, SpriteResourceCollection **param1);
void ov22_0225AC8C(UnkStruct_ov22_0225AB54 *param0);
void ov22_0225AD5C(UnkStruct_ov22_0225AB54 *param0);
void ov22_0225ACBC(UnkStruct_ov22_0225AB54 *param0);
void ov22_0225ACE4(UnkStruct_ov22_0225AB54 *param0);
void ov22_0225ADC0(UnkStruct_ov22_0225AB54 *param0, UnkStruct_ov22_0225AE9C *param1);
void ov22_0225AE9C(UnkStruct_ov22_0225AE9C *param0);
BOOL ov22_0225AF34(const UnkStruct_ov22_0225AE9C *param0);
void ov22_0225AA34(SpriteResource **param0, SpriteResourceCollection **param1, int param2, enum NarcID narcID, int param4, int param5, int param6, int param7, int param8, int param9);
void ov22_0225AAC0(SpriteResource **param0, SpriteResourceCollection **param1);
void ov22_0225AAF4(SpriteResource **param0, SpriteResourceCollection **param1, SpriteResourcesHeader *param2, int param3);
void ov22_0225AD68(UnkStruct_ov22_0225AD68 *param0, fx32 param1, fx32 param2, int param3);
BOOL ov22_0225AD78(UnkStruct_ov22_0225AD68 *param0);

void ov22_0225A428(UnkStruct_ov22_0225A428 *param0, UnkStruct_ov22_02256BAC *param1, int param2);

void ov22_0225A560(UnkStruct_ov22_0225A428 *param0);

void ov22_0225A610(UnkStruct_ov22_0225A428 *param0);

void ov22_0225A628(UnkStruct_ov22_0225A428 *param0, int param1, int param2, int param3);

s32 ov22_0225A660(UnkStruct_ov22_0225A428 *param0, int param1, int param2, int param3);

void ov22_0225A6A0(UnkStruct_ov22_0225A428 *param0);

void ov22_0225A6B8(UnkStruct_ov22_0225A428 *param0, int param1);

int ov22_0225A6C4(const UnkStruct_ov22_0225A428 *param0);

void ov22_0225A6CC(UnkStruct_ov22_0225A428 *param0, int param1);

BOOL ov22_0225A6D4(const UnkStruct_ov22_0225A428 *param0);

void ov22_0225A6E0(UnkStruct_ov22_022597BC *param0, BgConfig *param1);

void ov22_0225A718(BgConfig *param0, const Options *options);

void ov22_0225A748(Window **param0, BgConfig *param1, int param2, int param3, int param4, int param5, int param6, BOOL param7);

void ov22_0225A7B8(UnkStruct_ov22_022597BC *param0);

void ov22_0225A7C0(Window *param0);

s32 ov22_0225A7CC(Window *param0, int param1, int param2, int param3, int param4, int param5, u32 param6);

s32 ov22_0225A814(Window *param0, int param1, int param2, int param3, int param4, int param5, u32 param6, String **param7);

s32 ov22_0225A860(Window *window, enum NarcID narcID, int bankID, int param3, int param4, int param5, TextColor param6, u32 param7);

s32 ov22_0225A8B4(Window *param0, enum NarcID narcID, int bankID, int param3, int param4, int param5, u32 param6, u32 param7, String **param8);

void ov22_0225A914(UnkStruct_ov22_0225A914 *param0, SpriteList *param1, SpriteResourceCollection **param2, int param3);

void ov22_0225A9C8(UnkStruct_ov22_0225A914 *param0, int param1);

void ov22_0225AA10(UnkStruct_ov22_0225A914 *param0, SpriteResourceCollection **param1);

void ov22_0225AA34(SpriteResource **param0, SpriteResourceCollection **param1, int param2, enum NarcID narcID, int param4, int param5, int param6, int param7, int param8, int param9);

void ov22_0225AAC0(SpriteResource **param0, SpriteResourceCollection **param1);

void ov22_0225AAF4(SpriteResource **param0, SpriteResourceCollection **param1, SpriteResourcesHeader *param2, int param3);

void ov22_0225AB54(UnkStruct_ov22_0225AB54 *param0, SpriteList *param1, SpriteResourceCollection **param2, int param3, BgConfig *param4, UnkStruct_02095C60 *param5);

void ov22_0225AC58(UnkStruct_ov22_0225AB54 *param0, SpriteResourceCollection **param1);

void ov22_0225AC8C(UnkStruct_ov22_0225AB54 *param0);

void ov22_0225ACBC(UnkStruct_ov22_0225AB54 *param0);

void ov22_0225ACE4(UnkStruct_ov22_0225AB54 *param0);

void ov22_0225AD5C(UnkStruct_ov22_0225AB54 *param0);

void ov22_0225AD68(UnkStruct_ov22_0225AD68 *param0, fx32 param1, fx32 param2, int param3);

BOOL ov22_0225AD78(UnkStruct_ov22_0225AD68 *param0);

void ov22_0225ADC0(UnkStruct_ov22_0225AB54 *param0, UnkStruct_ov22_0225AE9C *param1);

void ov22_0225AE9C(UnkStruct_ov22_0225AE9C *param0);

BOOL ov22_0225AF34(const UnkStruct_ov22_0225AE9C *param0);

/* D/P ov17_021DD074 = Platinum ov22_0225AB54 (ov22_0225A428.c): D/P passes the NARC index (no opened NARC param), message bank 337 */
void ov17_021DD074(UnkStruct_ov22_0225AB54 *param0, SpriteList *param1, SpriteResourceCollection **param2, int param3, BgConfig *param4, UnkStruct_02095C60 *param5)
{
    SpriteResourcesHeader v0;
    SpriteListTemplate v1;
    int v2;

    ov22_0225AA34(param0->unk_00, param2, 14, NARC_INDEX_GRAPHIC__IMAGECLIP, 229, 230, 228, 227, 2, 3000);
    ov22_0225AAF4(param0->unk_00, param2, &v0, 0);

    v1.list = param1;
    v1.resourceData = &v0;
    v1.vramType = NNS_G2D_VRAM_TYPE_2DSUB;
    v1.priority = 0;
    v1.heapID = HEAP_ID_14;
    v1.position.y = 58 * FX32_ONE;
    v1.position.y += (512 * FX32_ONE);

    for (v2 = 0; v2 < 2; v2++) {
        v1.position.x = 103 + (v2 * 24);
        v1.position.x *= FX32_ONE;
        param0->unk_10[v2] = SpriteList_Add(&v1);
    }

    param0->unk_1C = param3;
    param0->unk_20 = param3 * 30;
    param0->unk_2C = param5;
    param0->unk_2C->unk_00.unk_00 = param3;
    param0->unk_2C->unk_08.unk_00 = param3;
    param0->unk_90 = 0;

    ov22_0225ACE4(param0);
    ov22_0225A748(&param0->unk_18, param4, 10, 8, 14, 4, (18 + 12) + ((1 + (27 * 4)) + (27 * 2)), 0);

    Window_FillTilemap(param0->unk_18, 0);

    ov22_0225A860(param0->unk_18, 26, 337, 4, 0, 4, TEXT_COLOR(1, 2, 0), TEXT_SPEED_NO_TRANSFER);
    ov22_0225A860(param0->unk_18, 26, 337, 5, 0 + 72, 4, TEXT_COLOR(1, 2, 0), TEXT_SPEED_NO_TRANSFER);

    Window_CopyToVRAM(param0->unk_18);
}
