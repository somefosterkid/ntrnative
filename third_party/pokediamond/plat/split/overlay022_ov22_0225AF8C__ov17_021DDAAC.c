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

/* D/P ov17_021DDAAC = Platinum ov22_0225B5A8 (ov22_0225AF8C.c), D/P differences: LoadMemberFromOpenNARC(param0->unk_5C, v3 + 1,=>LoadMemberFromNARC(NARC_INDEX_GRAPHIC__IMAGECLIP, v3 + 1,; LoadMemberFromOpenNARC(param0->unk_5C, 0,=>LoadMemberFromNARC(NARC_INDEX_GRAPHIC__IMAGECLIP, 0, */
void ov17_021DDAAC(UnkStruct_ov22_0225A0E4 *param0, UnkStruct_ov22_02255CB8 *param1, const UnkStruct_ov22_0225B4E4 *param2, enum HeapID heapID)
{
    int v0;
    int v1;
    void *v2;
    int v3;

    for (v0 = 0; v0 < param2->unk_54; v0++) {
        v3 = sub_0202A624(param2->unk_04[v0]);
        v1 = v3;

        if (ResourceCollection_IsIDUnused(param1->unk_10, v1) == 1) {
            v2 = LoadMemberFromNARC(NARC_INDEX_GRAPHIC__IMAGECLIP, v3 + 1, 0, heapID, 1);

            ResourceCollection_Add(param1->unk_10, v2, v1);
            NNS_G2dGetUnpackedCharacterData(v2, &param1->unk_00[v1].charsData);

            param1->unk_00[v1].softSpriteMan = param0->unk_00;
        }
    }

    v2 = LoadMemberFromNARC(NARC_INDEX_GRAPHIC__IMAGECLIP, 0, 0, heapID, 1);

    ResourceCollection_Add(param1->unk_14, v2, 0);
    NNS_G2dGetUnpackedPaletteData(v2, &param1->unk_08[0].paletteData);

    param1->unk_08[0].softSpriteMan = param0->unk_00;
    param1->unk_08[0].paletteSlot = 3;
}
