#include "names/plat_overlay022_ov22_0225AF8C__ov17_021DD4AC.h"
#include "overlay022/ov22_0225AF8C.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/dress_up_photo.h"
#include "struct_defs/photo_accessory.h"
#include "struct_defs/photo_pokemon.h"
#include "struct_defs/struct_02029C88.h"

#include "overlay022/ov22_02254DE0.h"
#include "overlay022/ov22_02255094.h"
#include "overlay022/ov22_022578F4.h"
#include "overlay022/ov22_02259098.h"
#include "overlay022/ov22_02259484.h"
#include "overlay022/ov22_0225AF44.h"
#include "overlay022/struct_ov22_02254DE0.h"
#include "overlay022/struct_ov22_02255CB8.h"
#include "overlay022/struct_ov22_02257964.h"
#include "overlay022/struct_ov22_02259484.h"
#include "overlay022/struct_ov22_0225A0E4.h"
#include "overlay022/struct_ov22_0225AF68.h"
#include "overlay022/struct_ov22_0225AF8C.h"
#include "overlay022/struct_ov22_0225B388.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "narc.h"
#include "pokemon.h"
#include "resource_collection.h"
#include "software_sprite.h"
#include "unk_020298BC.h"

typedef struct UnkStruct_ov22_0225B1BC_t {
    UnkStruct_ov22_0225A0E4 unk_00;
    UnkStruct_ov22_02259484 unk_1E8;
    UnkStruct_ov22_02254DE0 *unk_1F0;
    UnkStruct_ov22_02257964 unk_1F4;
    UnkStruct_ov22_0225AF68 unk_27C;
    Pokemon *unk_298;
    int unk_29C;
    int unk_2A0;
    int unk_2A4;
    int unk_2A8;
    int unk_2AC;
    u16 unk_2B0;
    VecFx32 unk_2B4;
    GXRgb unk_2C0;
    BOOL unk_2C4;
    BOOL unk_2C8;
} UnkStruct_ov22_0225B1BC;

typedef struct {
    const PhotoPokemon *photoMon;
    const PhotoAccessory *unk_04[20];
    int unk_54;
    BgConfig *unk_58;
    int unk_5C;
    int unk_60;
    int unk_64;
    enum HeapID heapID;
} UnkStruct_ov22_0225B4E4;

UnkStruct_ov22_0225B1BC *ov22_0225B1BC(const UnkStruct_ov22_0225B4E4 *param0);
UnkStruct_ov22_0225B1BC *ov22_0225B258(const UnkStruct_ov22_0225B4E4 *param0);
void ov22_0225B2D4(UnkStruct_ov22_0225B1BC *param0, const UnkStruct_ov22_0225B4E4 *param1);
void ov22_0225B328(UnkStruct_ov22_0225B1BC *param0);
void ov22_0225B35C(UnkStruct_ov22_0225B1BC *param0);
void ov22_0225B388(UnkStruct_ov22_0225B1BC *param0, const UnkStruct_ov22_0225B4E4 *param1);
void ov22_0225B450(UnkStruct_ov22_0225B1BC *param0, const UnkStruct_ov22_0225B4E4 *param1);
void ov22_0225B464(UnkStruct_ov22_0225B1BC *param0);
void ov22_0225B480(UnkStruct_ov22_0225B1BC *param0);
void ov22_0225B490(UnkStruct_ov22_0225B1BC *param0, const UnkStruct_ov22_0225B4E4 *param1);
void ov22_0225B4E4(UnkStruct_ov22_0225B4E4 *param0, const UnkStruct_ov22_0225AF8C *param1);
void ov22_0225B4F8(UnkStruct_ov22_0225B4E4 *param0, const DressUpPhoto *photo);
void ov22_0225B540(UnkStruct_ov22_0225B4E4 *param0, const UnkStruct_02029C88 *param1);
void ov22_0225B588(UnkStruct_ov22_0225A0E4 *param0, UnkStruct_ov22_02255CB8 *param1, const UnkStruct_ov22_0225B4E4 *param2, enum HeapID heapID);
void ov22_0225B5A8(UnkStruct_ov22_0225A0E4 *param0, UnkStruct_ov22_02255CB8 *param1, const UnkStruct_ov22_0225B4E4 *param2, enum HeapID heapID);

UnkStruct_ov22_0225B1BC *ov22_0225AF8C(const UnkStruct_ov22_0225AF8C *param0, const DressUpPhoto *photo);

UnkStruct_ov22_0225B1BC *ov22_0225AFB0(const UnkStruct_ov22_0225AF8C *param0, const UnkStruct_02029C88 *param1);

UnkStruct_ov22_0225B1BC *ov22_0225AFD4(const UnkStruct_ov22_0225AF8C *param0, const UnkStruct_02029C88 *param1);

void ov22_0225AFF8(UnkStruct_ov22_0225B1BC *param0);

void ov22_0225B020(UnkStruct_ov22_0225B1BC *param0);

void ov22_0225B06C(UnkStruct_ov22_0225B1BC *param0);

void ov22_0225B074(UnkStruct_ov22_0225B1BC *param0, BOOL param1);

void ov22_0225B07C(UnkStruct_ov22_0225B1BC *param0, BOOL param1);

void ov22_0225B080(UnkStruct_ov22_0225B1BC *param0, int param1, int param2);

void ov22_0225B0D8(UnkStruct_ov22_0225B1BC *param0, int param1, int param2);

void ov22_0225B0E4(UnkStruct_ov22_0225B1BC *param0, u16 param1);

void ov22_0225B0EC(UnkStruct_ov22_0225B1BC *param0, fx32 param1, fx32 param2, fx32 param3);

void ov22_0225B100(UnkStruct_ov22_0225B1BC *param0, int param1, int param2);

void ov22_0225B158(UnkStruct_ov22_0225B1BC *param0, int param1, int param2, int param3);

void ov22_0225B198(UnkStruct_ov22_0225B1BC *param0, GXRgb param1);

void ov22_0225B1AC(UnkStruct_ov22_0225B1BC *param0, int param1);

UnkStruct_ov22_0225B1BC *ov22_0225B1BC(const UnkStruct_ov22_0225B4E4 *param0);

UnkStruct_ov22_0225B1BC *ov22_0225B258(const UnkStruct_ov22_0225B4E4 *param0);

void ov22_0225B2D4(UnkStruct_ov22_0225B1BC *param0, const UnkStruct_ov22_0225B4E4 *param1);

void ov22_0225B328(UnkStruct_ov22_0225B1BC *param0);

void ov22_0225B35C(UnkStruct_ov22_0225B1BC *param0);

void ov22_0225B388(UnkStruct_ov22_0225B1BC *param0, const UnkStruct_ov22_0225B4E4 *param1);

void ov22_0225B450(UnkStruct_ov22_0225B1BC *param0, const UnkStruct_ov22_0225B4E4 *param1);

void ov22_0225B464(UnkStruct_ov22_0225B1BC *param0);

void ov22_0225B480(UnkStruct_ov22_0225B1BC *param0);

void ov22_0225B490(UnkStruct_ov22_0225B1BC *param0, const UnkStruct_ov22_0225B4E4 *param1);

void ov22_0225B4E4(UnkStruct_ov22_0225B4E4 *param0, const UnkStruct_ov22_0225AF8C *param1);

void ov22_0225B4F8(UnkStruct_ov22_0225B4E4 *param0, const DressUpPhoto *photo);

void ov22_0225B540(UnkStruct_ov22_0225B4E4 *param0, const UnkStruct_02029C88 *param1);

void ov22_0225B588(UnkStruct_ov22_0225A0E4 *param0, UnkStruct_ov22_02255CB8 *param1, const UnkStruct_ov22_0225B4E4 *param2, enum HeapID heapID);

void ov22_0225B5A8(UnkStruct_ov22_0225A0E4 *param0, UnkStruct_ov22_02255CB8 *param1, const UnkStruct_ov22_0225B4E4 *param2, enum HeapID heapID);

void ov17_021DD518(UnkStruct_ov22_0225B1BC *param0);

void ov17_021DD620(UnkStruct_ov22_0225B1BC *param0, int param1, int param2);

void ov17_021DD6CC(UnkStruct_ov22_0225B1BC *param0, int param1)
{
    ov22_02257B74(&param0->unk_1F4, param1);
}

UnkStruct_ov22_0225B1BC *ov17_021DD6DC(const UnkStruct_ov22_0225B4E4 *param0)
{
    UnkStruct_ov22_0225B1BC *v0;
    BOOL v1;

    v0 = Heap_Alloc(param0->heapID, sizeof(UnkStruct_ov22_0225B1BC));
    memset(v0, 0, sizeof(UnkStruct_ov22_0225B1BC));

    v0->unk_29C = param0->heapID;
    v0->unk_298 = Pokemon_New(param0->heapID);
    PhotoPokemon_CopyToPokemon(param0->photoMon, v0->unk_298);

    ov22_0225B2D4(v0, param0);
    ov22_022554A8(&v0->unk_00, param0->unk_58, param0->heapID);
    ov22_02259484(&v0->unk_1E8, 21, param0->heapID);

    v0->unk_1F0 = ov22_02254DE0(20, param0->heapID);

    ov22_0225B388(v0, param0);
    ov22_0225B450(v0, param0);
    ov22_0225AF44(&v0->unk_27C, &v0->unk_1F4, param0->heapID);

    v0->unk_2C4 = 1;
    v0->unk_2C8 = 1;

    ov22_0225B490(v0, param0);

    return v0;
}

UnkStruct_ov22_0225B1BC *ov17_021DD778(const UnkStruct_ov22_0225B4E4 *param0)
{
    UnkStruct_ov22_0225B1BC *v0;
    BOOL v1;

    v0 = Heap_Alloc(param0->heapID, sizeof(UnkStruct_ov22_0225B1BC));
    memset(v0, 0, sizeof(UnkStruct_ov22_0225B1BC));

    v0->unk_29C = param0->heapID;
    v0->unk_298 = Pokemon_New(param0->heapID);

    PhotoPokemon_CopyToPokemon(param0->photoMon, v0->unk_298);

    ov22_0225B2D4(v0, param0);
    ov22_02259484(&v0->unk_1E8, 21, param0->heapID);

    v0->unk_1F0 = ov22_02254DE0(20, param0->heapID);

    ov22_0225B388(v0, param0);

    v0->unk_2C4 = 0;
    v0->unk_2C8 = 1;

    ov22_0225B490(v0, param0);

    return v0;
}

/* dp9 twinpatch: D/P ov17_021DD7F4 = Platinum ov22_0225B2D4 (../src/overlay022/ov22_0225AF8C.c), patched, steps: del line 5: param0->unk_00.unk_5C = NARC_ctor(NARC_INDEX_GRAPH;rename ov22_022551B4->ov17_021D78A0;rename ov22_02255338->ov17_021D7A24;rename ov22_0225547C->ov17_021D7B68;rename ov22_0225B588->ov17_021DDA8C */
void ov17_021DD7F4(UnkStruct_ov22_0225B1BC *param0, const UnkStruct_ov22_0225B4E4 *param1)
{
    UnkStruct_ov22_02255CB8 v0;
    SoftwareSpriteManagerTemplate v1;


    v1.numSprites = (700 + 18);
    v1.numChars = (100 + 18);
    v1.numPalettes = (1 + 18);
    v1.heapID = param1->heapID;

    ov17_021D7B68(&param0->unk_00, &v1, param1->heapID);
    ov17_021DDA8C(&param0->unk_00, &v0, param1, param1->heapID);
    ov17_021D78A0(&param0->unk_00, &v0);
    ov17_021D7A24(&v0);
}

void ov17_021DD838(UnkStruct_ov22_0225B1BC *param0)
{
    ov22_0225553C(&param0->unk_00, param0->unk_2A0 + param0->unk_2A8, param0->unk_2A4 + param0->unk_2AC, param0->unk_2B0, &param0->unk_2B4);
}
