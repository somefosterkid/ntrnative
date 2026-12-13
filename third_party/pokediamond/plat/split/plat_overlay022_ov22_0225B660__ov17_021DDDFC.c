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
void ov22_0225BA00(UnkStruct_ov22_0225B85C *param0);
void ov22_0225BA40(UnkStruct_ov22_0225B85C *param0);
void ov22_0225BAA8(UnkStruct_ov22_0225B85C *param0);
void ov22_0225BAD0(UnkStruct_ov22_0225B85C *param0);
void ov22_0225BB00(UnkStruct_ov22_0225B85C *param0);
void ov22_0225BC18(UnkStruct_ov22_0225B85C *param0);

int ov22_0225B660(ApplicationManager *appMan, int *param1);

int ov22_0225B738(ApplicationManager *appMan, int *param1);

int ov22_0225B7FC(ApplicationManager *appMan, int *param1);

void ov22_0225B848(void *param0);

void ov22_0225B85C(UnkStruct_ov22_0225B85C *param0);

void ov22_0225B910(UnkStruct_ov22_0225B85C *param0)
{
    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__POKETCH, 12, 4, 0, 32, HEAP_ID_14);
    Graphics_LoadTilemapToBgLayer(NARC_INDEX_GRAPHIC__POKETCH, 11, param0->unk_14.unk_40, 4, 0, 0, 1, HEAP_ID_14);
    PokedexGraphics_LoadGraphicNarcCharacterData(NARC_INDEX_GRAPHIC__POKETCH, 10, param0->unk_14.unk_40, 4, 0, 0, 1, HEAP_ID_14);
}

void ov22_0225B964(UnkStruct_ov22_0225B85C *param0);

void ov22_0225BA00(UnkStruct_ov22_0225B85C *param0);

void ov22_0225BA40(UnkStruct_ov22_0225B85C *param0);

void ov22_0225BAA8(UnkStruct_ov22_0225B85C *param0);

void ov22_0225BAD0(UnkStruct_ov22_0225B85C *param0);

void ov22_0225BB00(UnkStruct_ov22_0225B85C *param0);

void ov22_0225BC18(UnkStruct_ov22_0225B85C *param0);
