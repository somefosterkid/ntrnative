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

int ov22_0225B660(ApplicationManager *appMan, int *param1)
{
    UnkStruct_ov22_0225B85C *v0;
    UnkStruct_02041DC8 *v1;

    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_13, 0x20000);
    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_14, 0x40000);

    v0 = ApplicationManager_NewData(appMan, sizeof(UnkStruct_ov22_0225B85C), HEAP_ID_13);
    memset(v0, 0, sizeof(UnkStruct_ov22_0225B85C));

    SetVBlankCallback(ov22_0225B848, v0);
    DisableHBlank();

    v1 = ApplicationManager_Args(appMan);

    if (v1->unk_08 == 0) {
        v0->photo = ImageClips_GetDressUpPhoto(v1->imageClips, v1->unk_04);
    } else {
        v0->unk_04 = sub_02029CD0(v1->imageClips, v1->unk_04);
    }

    v0->unk_08 = v1->unk_04;
    v0->unk_0C = v1->unk_08;

    ov22_02255094();
    gSystem.whichScreenIs3D = DS_SCREEN_MAIN;
    GXLayers_SwapDisplay();
    ov22_022555D4(&v0->unk_14, 14);

    {
        UnkStruct_ov22_0225AF8C v2;

        v2.unk_00 = v0->unk_14.unk_40;
        v2.unk_04 = 72;
        v2.unk_08 = 16;
        v2.heapID = HEAP_ID_14;

        if (v0->unk_0C == 0) {
            v0->unk_10 = ov22_0225AF8C(&v2, v0->photo);
        } else {
            v0->unk_10 = ov22_0225AFB0(&v2, v0->unk_04);
        }
    }

    ov22_0225B85C(v0);
    ov22_0225B910(v0);
    ov22_0225B964(v0);
    ov22_0225BA40(v0);
    ov22_0225BAD0(v0);

    return 1;
}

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
