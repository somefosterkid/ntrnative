#include "overlay005/ov5_021ECE40.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/map_object.h"
#include "struct_decls/map_object_manager.h"

#include "overlay005/area_light.h"
#include "overlay005/field_effect_manager.h"
#include "overlay005/funcptr_ov5_021EE454.h"
#include "overlay005/object_event_gfx_data.h"
#include "overlay005/ov5_021EB1A0.h"
#include "overlay005/ov5_021ECC20.h"
#include "overlay005/ov5_021F17B8.h"
#include "overlay005/resource_heap.h"
#include "overlay005/struct_ov5_021ED01C.h"
#include "overlay005/struct_ov5_021ED0A4.h"
#include "overlay005/struct_ov5_021EDF3C.h"
#include "overlay005/struct_ov5_021EDFBC.h"
#include "overlay005/struct_ov5_021EE134.h"
#include "overlay005/struct_ov5_021EE294.h"

#include "berry_patch_graphics.h"
#include "billboard.h"
#include "enums.h"
#include "heap.h"
#include "map_object.h"
#include "map_object_move.h"
#include "map_tile_behavior.h"
#include "narc.h"
#include "overworld_anim_manager.h"
#include "resource_collection.h"
#include "sys_task.h"
#include "sys_task_manager.h"

typedef enum {
    UnkEnum_ov5_021ED334_00 = 0,
    UnkEnum_ov5_021ED334_01,
    UnkEnum_ov5_021ED334_02,
} UnkEnum_ov5_021ED334;

typedef struct {
    int unk_00;
    s16 unk_04;
    void *unk_08;
    void *unk_0C;
    void *unk_10;
    BillboardGfxSequence unk_14;
    Billboard *unk_24;
    BillboardResources unk_28;
    MapObject *unk_50;
    OverworldAnimManager *unk_54;
    void *unk_58;
    UnkFuncPtr_ov5_021EE454 unk_5C;
} UnkStruct_ov5_021EE698;

void ov5_021ED094(const MapObject *param0);
void ov5_021ED0A4(UnkStruct_ov5_021ED0A4 *param0, int param1);
void ov5_021ED0F0(UnkStruct_ov5_021ED0A4 *param0);
BillboardResources *ov5_021ED110(UnkStruct_ov5_021ED0A4 *param0, u32 param1);
void ov5_021ED184(UnkStruct_ov5_021ED0A4 *param0, u32 param1);
void ov5_021ED1A4(UnkStruct_ov5_021ED0A4 *param0);
int ov5_021ED1C8(const MapObjectManager *param0, const MapObject *param1, int param2);
void ov5_021ED224(UnkStruct_ov5_021ED0A4 *param0, int param1, int param2, int param3, int param4, int param5, int param6);
void ov5_021ED2AC(UnkStruct_ov5_021ED0A4 *param0);
static const ObjectEventGfxFileEntry *ov5_021ED2D0(int param0, int param1, const ObjectEventGfxFileEntry *param2);
int ov5_021ED2E8(UnkStruct_ov5_021ED0A4 *param0, ResourceHeap *param1, int param2, int param3, const ObjectEventGfxFileEntry *param4);
UnkEnum_ov5_021ED334 ov5_021ED334(UnkStruct_ov5_021ED0A4 *param0, int param1, int param2, const ObjectEventGfxFileEntry *param3);
UnkEnum_ov5_021ED334 ov5_021ED390(UnkStruct_ov5_021ED0A4 *param0, int param1);
UnkEnum_ov5_021ED334 ov5_021ED3A4(UnkStruct_ov5_021ED0A4 *param0, int param1);
void ov5_021ED3B8(UnkStruct_ov5_021ED0A4 *param0, const int *param1);
void ov5_021ED3DC(UnkStruct_ov5_021ED0A4 *param0, int param1);
void ov5_021ED40C(UnkStruct_ov5_021ED0A4 *param0, int param1);
void ov5_021ED43C(UnkStruct_ov5_021ED0A4 *param0, const int *param1);
void ov5_021ED460(UnkStruct_ov5_021ED0A4 *param0, int param1);
void ov5_021ED490(UnkStruct_ov5_021ED0A4 *param0, int param1);
void ov5_021ED4C0(UnkStruct_ov5_021ED0A4 *param0, const int *param1);
void ov5_021ED4E4(UnkStruct_ov5_021ED0A4 *param0, const int *param1, const int *param2, const int *param3);
static void ov5_021ED504(int *param0, int param1, int param2);
int ov5_021ED50C(int *param0, int param1, int param2, int param3);
static int ov5_021ED528(int *param0, int param1, int param2);
int ov5_021ED53C(int *param0, int param1, int param2, int param3);
void ov5_021ED558(UnkStruct_ov5_021ED0A4 *param0);
void ov5_021ED56C(UnkStruct_ov5_021ED0A4 *param0, int param1);
int ov5_021ED598(UnkStruct_ov5_021ED0A4 *param0, int param1);
void ov5_021ED5B4(UnkStruct_ov5_021ED0A4 *param0, int param1);
int ov5_021ED5E8(UnkStruct_ov5_021ED0A4 *param0, int param1);
void ov5_021ED610(UnkStruct_ov5_021ED0A4 *param0, int param1);
void ov5_021ED63C(MapObjectManager *param0, UnkStruct_ov5_021ED0A4 *param1);
void ov5_021ED694(UnkStruct_ov5_021ED0A4 *param0);
void ov5_021ED6A8(UnkStruct_ov5_021ED0A4 *param0, int param1);
int ov5_021ED6D4(UnkStruct_ov5_021ED0A4 *param0, int param1);
void ov5_021ED6F0(UnkStruct_ov5_021ED0A4 *param0, int param1);
void ov5_021ED74C(UnkStruct_ov5_021ED0A4 *param0, int param1);
void ov5_021ED778(MapObjectManager *param0, UnkStruct_ov5_021ED0A4 *param1);
void ov5_021ED7D0(UnkStruct_ov5_021ED0A4 *param0);
void ov5_021ED7E4(UnkStruct_ov5_021ED0A4 *param0, int param1);
int ov5_021ED810(UnkStruct_ov5_021ED0A4 *param0, int param1);
int ov5_021ED82C(UnkStruct_ov5_021ED0A4 *param0, int param1);
void ov5_021ED858(UnkStruct_ov5_021ED0A4 *param0, int param1);
void ov5_021ED88C(UnkStruct_ov5_021ED0A4 *param0, int param1);
void ov5_021ED8B8(MapObjectManager *param0, UnkStruct_ov5_021ED0A4 *param1);
int ov5_021ED924(UnkStruct_ov5_021ED0A4 *param0, int param1);
int ov5_021ED94C(UnkStruct_ov5_021ED0A4 *param0, int param1);
int ov5_021ED974(UnkStruct_ov5_021ED0A4 *param0, int param1);
int ov5_021ED99C(UnkStruct_ov5_021ED0A4 *param0, int param1);
void ov5_021ED9C4(UnkStruct_ov5_021ED0A4 *param0, int param1);
void ov5_021ED9DC(UnkStruct_ov5_021ED0A4 *param0, int param1);
void ov5_021ED9F4(UnkStruct_ov5_021ED0A4 *param0, int param1);
void ov5_021EDA0C(UnkStruct_ov5_021ED0A4 *param0, int param1);
int ov5_021EDA54(const MapObjectManager *param0, int param1, const MapObject *param2);
int ov5_021EDAB4(const MapObjectManager *param0, int param1, const MapObject *param2);
int ov5_021EDB3C(const MapObjectManager *param0, int param1, const MapObject *param2);
int *ov5_021EDCB8(UnkStruct_ov5_021ED0A4 *param0);
int *ov5_021EDCBC(UnkStruct_ov5_021ED0A4 *param0);
int *ov5_021EDCC0(UnkStruct_ov5_021ED0A4 *param0);
void ov5_021EDCC4(UnkStruct_ov5_021ED0A4 *param0, int param1);
int ov5_021EDCC8(const UnkStruct_ov5_021ED0A4 *param0);
void ov5_021EDCCC(UnkStruct_ov5_021ED0A4 *param0, int param1);
int ov5_021EDCD0(const UnkStruct_ov5_021ED0A4 *param0);
void ov5_021EDCD4(UnkStruct_ov5_021ED0A4 *param0, int param1);
int ov5_021EDCD8(const UnkStruct_ov5_021ED0A4 *param0);
void ov5_021EDCDC(UnkStruct_ov5_021ED0A4 *param0, int param1);
int ov5_021EDCE0(const UnkStruct_ov5_021ED0A4 *param0);
void ov5_021EDCE4(UnkStruct_ov5_021ED0A4 *param0, int param1);
int ov5_021EDCE8(const UnkStruct_ov5_021ED0A4 *param0);
void ov5_021EDCEC(UnkStruct_ov5_021ED0A4 *param0, int param1);
int ov5_021EDCF0(const UnkStruct_ov5_021ED0A4 *param0);
void *ov5_021EDCF4(UnkStruct_ov5_021ED0A4 *param0, u32 param1, int param2);
const ObjectEventGfxModelAnimEntry *ov5_021EDD04(int param0);
int ov5_021EDD2C(int param0);
int ov5_021EDD38(int param0);
const BillboardAnim *ov5_021EDD44(int param0);
static u32 ov5_021EDD50(int param0);
void ov5_021EDDAC(UnkStruct_ov5_021ED0A4 *param0, int param1);
void ov5_021EDDD4(BillboardList *param0);
Billboard *ov5_021EDDDC(BillboardList *param0, const BillboardResources *param1, const VecFx32 *param2, u32 param3);
void ov5_021EDE3C(UnkStruct_ov5_021ED0A4 *param0, u32 param1, BillboardResources *param2);
UnkStruct_ov5_021ED0A4 *ov5_021EDEA8(const MapObject *param0);
int ov5_021EDF3C(UnkStruct_ov5_021ED0A4 *param0, int param1, u32 param2, int param3);
void ov5_021EDFBC(UnkStruct_ov5_021ED0A4 *param0, int param1);
int ov5_021EDFF0(UnkStruct_ov5_021ED0A4 *param0, int param1);
void ov5_021EE030(SysTask *param0, void *param1);
void ov5_021EE0E8(UnkStruct_ov5_021ED0A4 *param0, int param1, void *param2, int param3);
void ov5_021EE134(UnkStruct_ov5_021ED0A4 *param0, int param1);
void ov5_021EE170(UnkStruct_ov5_021ED0A4 *param0, int param1);
void ov5_021EE1AC(SysTask *param0, void *param1);
void ov5_021EE1E8(SysTask *param0, void *param1);
void ov5_021EE228(UnkStruct_ov5_021ED0A4 *param0, MapObject *param1, Billboard **param2, int param3);
void ov5_021EE264(UnkStruct_ov5_021ED0A4 *param0, const MapObject *param1);
void ov5_021EE2C4(SysTask *param0, void *param1);
void ov5_021EE294(UnkStruct_ov5_021ED0A4 *param0);
void ov5_021EE2D0(UnkStruct_ov5_021ED0A4 *param0, UnkStruct_ov5_021EE294 *param1);
void ov5_021EE320(UnkStruct_ov5_021ED0A4 *param0, int param1, int param2);
void ov5_021EE3C4(UnkStruct_ov5_021ED0A4 *param0);
Billboard *ov5_021EE454(MapObject *param0, int param1, UnkFuncPtr_ov5_021EE454 param2, void *param3);
void ov5_021EE698(SysTask *param0, void *param1);

void ov5_021ECE40(UnkStruct_ov5_021ED0A4 *param0, const MapObjectManager *param1, int param2, int param3, int param4, int param5, const int *param6, int param7);

void ov5_021ECE94(UnkStruct_ov5_021ED0A4 *param0);

int ov5_021ECEB4(MapObject *param0, Billboard **param1, int param2);

int ov5_021ECF04(MapObject *param0, Billboard **param1);

Billboard *ov5_021ECF1C(MapObject *param0, int param1);

void ov5_021ECF70(const MapObject *param0, Billboard **param1, int param2);

void ov5_021ECFA4(const MapObject *param0, Billboard **param1);

void ov5_021ECFD8(const MapObject *param0, Billboard **param1, int param2);

void ov5_021ED01C(Billboard *param0, UnkStruct_ov5_021ED01C *param1);

void ov5_021ED03C(Billboard *param0, UnkStruct_ov5_021ED01C *param1);

void ov5_021ED060(MapObject *param0, Billboard **param1, int param2);

void ov5_021ED094(const MapObject *param0);

void ov5_021ED0A4(UnkStruct_ov5_021ED0A4 *param0, int param1);

void ov5_021ED0F0(UnkStruct_ov5_021ED0A4 *param0);

BillboardResources *ov5_021ED110(UnkStruct_ov5_021ED0A4 *param0, u32 param1);

int ov5_021ED150(const MapObjectManager *param0, u32 param1, BillboardResources *param2);

void ov5_021ED184(UnkStruct_ov5_021ED0A4 *param0, u32 param1);

void ov5_021ED1A4(UnkStruct_ov5_021ED0A4 *param0);

int ov5_021ED1C8(const MapObjectManager *param0, const MapObject *param1, int param2);

void ov5_021ED224(UnkStruct_ov5_021ED0A4 *param0, int param1, int param2, int param3, int param4, int param5, int param6);

void ov5_021ED2AC(UnkStruct_ov5_021ED0A4 *param0);

const ObjectEventGfxFileEntry *ov5_021ED2D0(int param0, int param1, const ObjectEventGfxFileEntry *param2);

int ov5_021ED2E8(UnkStruct_ov5_021ED0A4 *param0, ResourceHeap *param1, int param2, int param3, const ObjectEventGfxFileEntry *param4);

UnkEnum_ov5_021ED334 ov5_021ED334(UnkStruct_ov5_021ED0A4 *param0, int param1, int param2, const ObjectEventGfxFileEntry *param3);

UnkEnum_ov5_021ED334 ov5_021ED390(UnkStruct_ov5_021ED0A4 *param0, int param1);

UnkEnum_ov5_021ED334 ov5_021ED3A4(UnkStruct_ov5_021ED0A4 *param0, int param1);

void ov5_021ED3B8(UnkStruct_ov5_021ED0A4 *param0, const int *param1);

void ov5_021ED3DC(UnkStruct_ov5_021ED0A4 *param0, int param1);

void ov5_021ED40C(UnkStruct_ov5_021ED0A4 *param0, int param1);

void ov5_021ED43C(UnkStruct_ov5_021ED0A4 *param0, const int *param1);

void ov5_021ED460(UnkStruct_ov5_021ED0A4 *param0, int param1);

void ov5_021ED490(UnkStruct_ov5_021ED0A4 *param0, int param1);

void ov5_021ED4C0(UnkStruct_ov5_021ED0A4 *param0, const int *param1);

void ov5_021ED4E4(UnkStruct_ov5_021ED0A4 *param0, const int *param1, const int *param2, const int *param3);

void ov5_021ED504(int *param0, int param1, int param2);

int ov5_021ED50C(int *param0, int param1, int param2, int param3);

int ov5_021ED528(int *param0, int param1, int param2);

int ov5_021ED53C(int *param0, int param1, int param2, int param3);

void ov5_021ED558(UnkStruct_ov5_021ED0A4 *param0);

void ov5_021ED56C(UnkStruct_ov5_021ED0A4 *param0, int param1);

int ov5_021ED598(UnkStruct_ov5_021ED0A4 *param0, int param1);

void ov5_021ED5B4(UnkStruct_ov5_021ED0A4 *param0, int param1);

int ov5_021ED5E8(UnkStruct_ov5_021ED0A4 *param0, int param1);

void ov5_021ED610(UnkStruct_ov5_021ED0A4 *param0, int param1);

void ov5_021ED63C(MapObjectManager *param0, UnkStruct_ov5_021ED0A4 *param1);

void ov5_021ED694(UnkStruct_ov5_021ED0A4 *param0);

void ov5_021ED6A8(UnkStruct_ov5_021ED0A4 *param0, int param1);

int ov5_021ED6D4(UnkStruct_ov5_021ED0A4 *param0, int param1);

void ov5_021ED6F0(UnkStruct_ov5_021ED0A4 *param0, int param1);

int ov5_021ED724(UnkStruct_ov5_021ED0A4 *param0, int param1);

void ov5_021ED74C(UnkStruct_ov5_021ED0A4 *param0, int param1);

void ov5_021ED778(MapObjectManager *param0, UnkStruct_ov5_021ED0A4 *param1);

void ov5_021ED7D0(UnkStruct_ov5_021ED0A4 *param0);

void ov5_021ED7E4(UnkStruct_ov5_021ED0A4 *param0, int param1);

int ov5_021ED810(UnkStruct_ov5_021ED0A4 *param0, int param1);

int ov5_021ED82C(UnkStruct_ov5_021ED0A4 *param0, int param1);

void ov5_021ED858(UnkStruct_ov5_021ED0A4 *param0, int param1);

void ov5_021ED88C(UnkStruct_ov5_021ED0A4 *param0, int param1);

void ov5_021ED8B8(MapObjectManager *param0, UnkStruct_ov5_021ED0A4 *param1);

int ov5_021ED924(UnkStruct_ov5_021ED0A4 *param0, int param1);

int ov5_021ED94C(UnkStruct_ov5_021ED0A4 *param0, int param1);

int ov5_021ED974(UnkStruct_ov5_021ED0A4 *param0, int param1);

int ov5_021ED99C(UnkStruct_ov5_021ED0A4 *param0, int param1);

void ov5_021ED9C4(UnkStruct_ov5_021ED0A4 *param0, int param1);

void ov5_021ED9DC(UnkStruct_ov5_021ED0A4 *param0, int param1);

void ov5_021ED9F4(UnkStruct_ov5_021ED0A4 *param0, int param1);

void ov5_021EDA0C(UnkStruct_ov5_021ED0A4 *param0, int param1);

void ov5_021EDA38(MapObjectManager *param0, UnkStruct_ov5_021ED0A4 *param1);

int ov5_021EDA54(const MapObjectManager *param0, int param1, const MapObject *param2);

int ov5_021EDAB4(const MapObjectManager *param0, int param1, const MapObject *param2);

int ov5_021EDB3C(const MapObjectManager *param0, int param1, const MapObject *param2);

void ov5_021EDBC4(const MapObjectManager *param0, int param1, MapObject *param2);

void ov5_021EDC84(UnkStruct_ov5_021ED0A4 *param0, BillboardList *param1);

BillboardList *ov5_021EDC8C(UnkStruct_ov5_021ED0A4 *param0);

void ov5_021EDC94(UnkStruct_ov5_021ED0A4 *param0, int param1);

ResourceCollection *ov5_021EDC98(const UnkStruct_ov5_021ED0A4 *param0);

ResourceCollection *ov5_021EDCA0(const UnkStruct_ov5_021ED0A4 *param0);

void ov5_021EDCA8(UnkStruct_ov5_021ED0A4 *param0, TextureResourceManager *param1);

TextureResourceManager *ov5_021EDCB0(const UnkStruct_ov5_021ED0A4 *param0);

int *ov5_021EDCB8(UnkStruct_ov5_021ED0A4 *param0);

int *ov5_021EDCBC(UnkStruct_ov5_021ED0A4 *param0);

int *ov5_021EDCC0(UnkStruct_ov5_021ED0A4 *param0);

void ov5_021EDCC4(UnkStruct_ov5_021ED0A4 *param0, int param1);

int ov5_021EDCC8(const UnkStruct_ov5_021ED0A4 *param0);

void ov5_021EDCCC(UnkStruct_ov5_021ED0A4 *param0, int param1);

int ov5_021EDCD0(const UnkStruct_ov5_021ED0A4 *param0);

void ov5_021EDCD4(UnkStruct_ov5_021ED0A4 *param0, int param1);

int ov5_021EDCD8(const UnkStruct_ov5_021ED0A4 *param0);

void ov5_021EDCDC(UnkStruct_ov5_021ED0A4 *param0, int param1);

int ov5_021EDCE0(const UnkStruct_ov5_021ED0A4 *param0);

void ov5_021EDCE4(UnkStruct_ov5_021ED0A4 *param0, int param1);

int ov5_021EDCE8(const UnkStruct_ov5_021ED0A4 *param0);

void ov5_021EDCEC(UnkStruct_ov5_021ED0A4 *param0, int param1);

int ov5_021EDCF0(const UnkStruct_ov5_021ED0A4 *param0);

void *ov5_021EDCF4(UnkStruct_ov5_021ED0A4 *param0, u32 param1, int param2);

const ObjectEventGfxModelAnimEntry *ov5_021EDD04(int param0);

int ov5_021EDD2C(int param0);

int ov5_021EDD38(int param0);

const BillboardAnim *ov5_021EDD44(int param0);

u32 ov5_021EDD50(int param0);

void ov5_021EDD78(MapObject *param0, int param1);

int ov5_021EDD94(MapObject *param0);

void ov5_021EDDAC(UnkStruct_ov5_021ED0A4 *param0, int param1);

void ov5_021EDDD4(BillboardList *param0);

Billboard *ov5_021EDDDC(BillboardList *param0, const BillboardResources *param1, const VecFx32 *param2, u32 param3);

void ov5_021EDE3C(UnkStruct_ov5_021ED0A4 *param0, u32 param1, BillboardResources *param2)
{
    {
        int v0 = ov5_021EDD2C(param1);
        void *v1 = ResourceHeap_GetItemData(param0->unk_F8, v0);

        param2->modelRes = v1;
    }

    {
        int v2 = ov5_021EDD38(param1);
        void *v3 = ResourceHeap_GetItemData(param0->unk_FC, v2);

        BillboardGfxSequence_SetData(v3, &param2->gfxSequence);
    }

    {
        TextureResourceManager *v4 = ov5_021EDCB0(param0);
        TextureResource *v5 = TextureResourceManager_FindTextureResource(v4, param1);

        param2->texture = TextureResource_GetUnderlyingResource(v5);

        {
            param2->texKey = TextureResource_GetTexKey(v5);
            param2->tex4x4Key = TextureResource_GetTex4x4Key(v5);
            param2->plttKey = TextureResource_GetPaletteKey(v5);
        }
    }

    {
        param2->anims = ov5_021EDD44(param1);
    }
}

UnkStruct_ov5_021ED0A4 *ov5_021EDEA8(const MapObject *param0)
{
    const MapObjectManager *v0 = MapObject_MapObjectManager(param0);
    return (UnkStruct_ov5_021ED0A4 *)sub_0206285C(v0);
}

BOOL ov5_021EDEB4(MapObject *param0, Billboard *param1)
{
    BOOL v0;
    VecFx32 v1;

    ov5_021ECDA0(param0, &v1);

    v1.x += 0;
    v1.y += 0;
    v1.z += (FX32_ONE * 6);

    Billboard_SetPos(param1, &v1);

    return 0;
}

void ov5_021EDED8(MapObject *param0, Billboard *param1)
{
    int v0 = 1;

    if (MapObject_CheckStatusFlag(param0, MAP_OBJ_STATUS_HIDE) == 1) {
        v0 = 0;
    }

    if (MapObject_CheckStatusFlag(param0, MAP_OBJ_STATUS_12) == 1) {
        if (!MapObject_CheckStatusFlag(param0, MAP_OBJ_STATUS_13)) {
            v0 = 0;
        }
    }

    Billboard_SetDrawFlag(param1, v0);
}

extern const int Unk_ov5_021FF4C0[4];

int ov5_021EDF18(int param0)
{
    return Unk_ov5_021FF4C0[param0];
}

extern const int Unk_ov5_021FF4D0[4];

int ov5_021EDF24(int param0)
{
    return Unk_ov5_021FF4D0[param0];
}

extern const int Unk_ov5_021FF4E0[4];

int ov5_021EDF30(int param0)
{
    return Unk_ov5_021FF4E0[param0];
}

int ov5_021EDF3C(UnkStruct_ov5_021ED0A4 *param0, int param1, u32 param2, int param3)
{
    UnkStruct_ov5_021EDF3C *v0 = param0->unk_100;

    if ((v0->unk_04 >= v0->unk_02) || (BillboardList_IsRedrawing(param0->unk_E0) == 1)) {
        int v1 = 0;
        UnkStruct_ov5_021EDFBC *v2 = v0->unk_0C;

        while (v1 < v0->unk_00) {
            if (v2->unk_0C == NULL) {
                v2->unk_0C = param0->unk_F0;
                v2->unk_08 = param3;
                v2->unk_04 = param1;
                v2->unk_00 = param2;
                return 0;
            }

            v1++;
            v2++;
        }

        GF_ASSERT(FALSE);
        return 0;
    }

    {
        void *v3 = ov5_021EDCF4(param0, param2, 0);

        ov5_021EE0E8(param0, param1, v3, param3);
        v0->unk_04++;
        return 1;
    }
}

void ov5_021EDFBC(UnkStruct_ov5_021ED0A4 *param0, int param1)
{
    int v0 = 0;
    UnkStruct_ov5_021EDF3C *v1 = param0->unk_100;
    UnkStruct_ov5_021EDFBC *v2 = v1->unk_0C;

    while (v0 < v1->unk_00) {
        if ((v2->unk_04 == param1) && (v2->unk_0C != NULL)) {
            v2->unk_0C = NULL;
            return;
        }

        v0++;
        v2++;
    }
}

int ov5_021EDFF0(UnkStruct_ov5_021ED0A4 *param0, int param1)
{
    int v0 = 0;
    UnkStruct_ov5_021EDF3C *v1 = param0->unk_100;
    UnkStruct_ov5_021EDFBC *v2 = v1->unk_0C;

    while (v0 < v1->unk_00) {
        if ((v2->unk_04 == param1) && (v2->unk_0C != NULL)) {
            if (v2->unk_08 == 0) {
                return 3;
            }

            return 4;
        }

        v0++;
        v2++;
    }

    return 0;
}

void ov5_021EE030(SysTask *param0, void *param1)
{
    int v0 = 0;
    UnkStruct_ov5_021ED0A4 *v1 = param1;
    UnkStruct_ov5_021EDF3C *v2 = v1->unk_100;
    UnkStruct_ov5_021EDFBC *v3 = v2->unk_0C;

    {
        if (BillboardList_IsRedrawing(v1->unk_E0) == 1) {
            return;
        }
    }

    while ((v2->unk_04 < v2->unk_02) && v0 < v2->unk_00) {
        if (v3->unk_0C != NULL) {
            void *v4 = ov5_021EDCF4(v1, v3->unk_00, 0);

            ov5_021EE0E8(v1, v3->unk_04, v4, v3->unk_08);
            v3->unk_0C = NULL;
            v2->unk_04++;
        }

        v3++;
        v0++;
    }

    {
        int v5;

        v3 = v2->unk_0C;

        for (v0 = 0; v0 < (v2->unk_00 - 1); v0++) {
            if (v3[v0].unk_0C == NULL) {
                for (v5 = v0 + 1; v5 < v2->unk_00; v5++) {
                    if (v3[v5].unk_0C != NULL) {
                        v3[v0] = v3[v5];
                        v3[v5].unk_0C = NULL;
                        break;
                    }
                }
            }
        }
    }

    v2->unk_04 = 0;
}

void ov5_021EE0E8(UnkStruct_ov5_021ED0A4 *param0, int param1, void *param2, int param3)
{
    TextureResource *v0 = TextureResourceManager_AddTextureAndAllocVRam(param0->unk_F0, param2, param1, 1, HEAP_ID_FIELD1);

    GF_ASSERT(v0 != NULL);
    ov5_021EE134(param0, param1);

    if (param3 == 0) {
        ov5_021ED7E4(param0, param1);
    } else {
        ov5_021ED858(param0, param1);
    }
}

void ov5_021EE134(UnkStruct_ov5_021ED0A4 *param0, int param1)
{
    int v0 = 0;
    UnkStruct_ov5_021EDF3C *v1 = param0->unk_100;
    UnkStruct_ov5_021EE134 *v2 = v1->unk_10;

    v1->unk_06 = 1;

    while (v0 < v1->unk_00) {
        if (v2->unk_08 == NULL) {
            v2->unk_08 = param0->unk_F0;
            v2->unk_04 = param1;
            v2->unk_00 = 0;

            v1->unk_06 = 0;
            return;
        }

        v2++;
        v0++;
    }

    GF_ASSERT(FALSE);
}

void ov5_021EE170(UnkStruct_ov5_021ED0A4 *param0, int param1)
{
    int v0 = 0;
    UnkStruct_ov5_021EDF3C *v1 = param0->unk_100;
    UnkStruct_ov5_021EE134 *v2 = v1->unk_10;

    v1->unk_06 = 1;

    while (v0 < v1->unk_00) {
        if ((v2->unk_08 != NULL) && (v2->unk_04 == param1)) {
            v2->unk_08 = NULL;
            v2->unk_00 = 0;
            break;
        }

        v2++;
        v0++;
    }

    v1->unk_06 = 0;
}

void ov5_021EE1AC(SysTask *param0, void *param1)
{
    UnkStruct_ov5_021ED0A4 *v0 = param1;
    UnkStruct_ov5_021EDF3C *v1 = v0->unk_100;

    if (v1->unk_06 == 1) {
        return;
    }

    {
        int v2 = 0;
        UnkStruct_ov5_021EE134 *v3 = v1->unk_10;

        while (v2 < v1->unk_00) {
            if ((v3->unk_00 == 0) && (v3->unk_08 != NULL)) {
                TextureResourceManager_UploadResourceToVRam(v3->unk_08, v3->unk_04);
                v3->unk_00 = 1;
            }

            v3++;
            v2++;
        }
    }
}

void ov5_021EE1E8(SysTask *param0, void *param1)
{
    int v0 = 0;
    UnkStruct_ov5_021ED0A4 *v1 = param1;
    UnkStruct_ov5_021EDF3C *v2 = v1->unk_100;
    UnkStruct_ov5_021EE134 *v3 = v2->unk_10;

    v2->unk_06 = 1;

    while (v0 < v2->unk_00) {
        if ((v3->unk_00 == 1) && (v3->unk_08 != NULL)) {
            TextureResourceManager_DiscardTextureData(v3->unk_08, v3->unk_04);
            v3->unk_00 = 0;
            v3->unk_08 = NULL;
        }

        v3++;
        v0++;
    }

    v2->unk_06 = 0;
}

void ov5_021EE228(UnkStruct_ov5_021ED0A4 *param0, MapObject *param1, Billboard **param2, int param3)
{
    int v0 = 0;
    UnkStruct_ov5_021EDF3C *v1 = param0->unk_100;
    UnkStruct_ov5_021EE294 *v2 = v1->unk_08;

    while (v0 < v1->unk_00) {
        if (v2->unk_04 == NULL) {
            v2->unk_04 = param1;
            v2->unk_08 = param2;
            v2->unk_00 = param3;

            *(v2->unk_08) = NULL;
            ov5_021EDD78(param1, 1);
            return;
        }

        v2++;
        v0++;
    }

    GF_ASSERT(FALSE);
}

void ov5_021EE264(UnkStruct_ov5_021ED0A4 *param0, const MapObject *param1)
{
    int v0 = 0;
    UnkStruct_ov5_021EDF3C *v1 = param0->unk_100;
    UnkStruct_ov5_021EE294 *v2 = v1->unk_08;

    while (v0 < v1->unk_00) {
        if (v2->unk_04 == param1) {
            v2->unk_04 = NULL;
            v2->unk_08 = NULL;

            return;
        }

        v2++;
        v0++;
    }
}

void ov5_021EE294(UnkStruct_ov5_021ED0A4 *param0)
{
    int v0 = 0;
    UnkStruct_ov5_021EDF3C *v1 = param0->unk_100;
    UnkStruct_ov5_021EE294 *v2 = v1->unk_08;

    while (v0 < v1->unk_00) {
        if (v2->unk_04 != NULL) {
            ov5_021EE2D0(param0, v2);
        }

        v2++;
        v0++;
    }
}

void ov5_021EE2C4(SysTask *param0, void *param1)
{
    UnkStruct_ov5_021ED0A4 *v0 = param1;
    ov5_021EE294(v0);
}

void ov5_021EE2D0(UnkStruct_ov5_021ED0A4 *param0, UnkStruct_ov5_021EE294 *param1)
{
    if (ov5_021ED94C(param0, param1->unk_00) != 2) {
        *(param1->unk_08) = ov5_021ECF1C(param1->unk_04, param1->unk_00);
        GF_ASSERT(*(param1->unk_08) != NULL);

        ov5_021EDD78(param1->unk_04, 0);

        if (MapObject_CheckStatusFlag(param1->unk_04, MAP_OBJ_STATUS_21) == 1) {
            sub_02062BA4(param1->unk_04);
        } else {
            sub_02062B68(param1->unk_04);
        }

        param1->unk_04 = NULL;
        param1->unk_08 = NULL;
    }
}

void ov5_021EE320(UnkStruct_ov5_021ED0A4 *param0, int param1, int param2)
{
    u32 v0, v1, v2, v3, v4;
    UnkStruct_ov5_021EDF3C *v5;

    v4 = (sizeof(UnkStruct_ov5_021EE294)) * param1;
    v3 = (sizeof(UnkStruct_ov5_021EDFBC)) * param1;
    v2 = (sizeof(UnkStruct_ov5_021EE134)) * param1;
    v1 = (sizeof(UnkStruct_ov5_021EDF3C)) + v2 + v3 + v4;
    v5 = Heap_Alloc(HEAP_ID_FIELD1, v1);

    GF_ASSERT(v5 != NULL);
    memset(v5, 0, v1);

    v5->unk_00 = param1;
    v5->unk_02 = param2;

    v0 = (uintptr_t)v5 + (sizeof(UnkStruct_ov5_021EDF3C));
    v5->unk_08 = (void *)v0;

    v0 += v4;
    v5->unk_0C = (void *)v0;

    v0 += v3;
    v5->unk_10 = (void *)v0;

    param0->unk_100 = v5;

    v0 = MapObjectMan_GetTaskBasePriority(param0->unk_104);
    v5->unk_18 = SysTask_Start(ov5_021EE030, param0, v0 + 1);
    v5->unk_1C = SysTask_Start(ov5_021EE2C4, param0, v0 + 2);
    v5->unk_20 = SysTask_ExecuteOnVBlank(ov5_021EE1AC, param0, 0xff);
    v5->unk_24 = SysTask_ExecuteAfterVBlank(ov5_021EE1E8, param0, 0xff);
}

void ov5_021EE3C4(UnkStruct_ov5_021ED0A4 *param0)
{
    UnkStruct_ov5_021EDF3C *v0 = param0->unk_100;

    v0->unk_06 = 1;

    SysTask_Done(v0->unk_18);
    SysTask_Done(v0->unk_1C);
    SysTask_Done(v0->unk_20);
    SysTask_Done(v0->unk_24);
    Heap_Free(v0);

    param0->unk_100 = NULL;
}

Billboard *ov5_021EE3FC(MapObject *param0, int param1, UnkFuncPtr_ov5_021EE454 param2, void *param3);

Billboard *ov5_021EE454(MapObject *param0, int param1, UnkFuncPtr_ov5_021EE454 param2, void *param3);

void ov5_021EE698(SysTask *param0, void *param1);
