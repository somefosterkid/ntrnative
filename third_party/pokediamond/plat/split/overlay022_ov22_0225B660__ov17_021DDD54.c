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

/* D/P ov17_021DDD54 = Platinum ov22_0225B85C (ov22_0225B660.c), D/P differences: Graphics_LoadPaletteFromOpenNARC(param0->unk_14.unk_5C,=>Graphics_LoadPalette(NARC_INDEX_GRAPHIC__IMAGECLIP,; Graphics_LoadTilesToBgLayerFromOpenNARC(param0->unk_14.unk_5C,=>Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__IMAGECLIP,; Graphics_GetScrnDataFromOpenNARC(param0->unk_14.unk_5C,=>Graphics_GetScrnData(NARC_INDEX_GRAPHIC__IMAGECLIP, */
void ov17_021DDD54(UnkStruct_ov22_0225B85C *param0)
{
    void *v0;
    NNSG2dScreenData *v1;
    int v2;
    int v3;

    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__IMAGECLIP, 126, 0, 3 * 32, 64, HEAP_ID_14);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__IMAGECLIP, 125, param0->unk_14.unk_40, 1, 0, 0, 0, HEAP_ID_14);

    if (param0->unk_0C == 0) {
        v2 = 128;
        v3 = 3 + 1;
    } else {
        v2 = 127;
        v3 = 3;
    }

    v0 = Graphics_GetScrnData(NARC_INDEX_GRAPHIC__IMAGECLIP, v2, 0, &v1, HEAP_ID_14);

    Bg_LoadToTilemapRect(param0->unk_14.unk_40, 1, v1->rawData, 0, 0, v1->screenWidth / 8, v1->screenHeight / 8);
    Bg_ChangeTilemapRectPalette(param0->unk_14.unk_40, 1, 0, 0, v1->screenWidth / 8, v1->screenHeight / 8, v3);
    Heap_Free(v0);
    Bg_ScheduleTilemapTransfer(param0->unk_14.unk_40, 1);
}
