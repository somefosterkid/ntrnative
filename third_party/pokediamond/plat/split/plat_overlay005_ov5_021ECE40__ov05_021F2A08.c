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

int ov5_021ED94C(UnkStruct_ov5_021ED0A4 *param0, int param1)
{
    if (ov5_021ED810(param0, param1) == 1) {
        return 0;
    }

    if (ov5_021ED924(param0, param1) == 1) {
        return 1;
    }

    return 2;
}

int ov5_021ED974(UnkStruct_ov5_021ED0A4 *param0, int param1)
{
    if (ov5_021ED598(param0, param1) == 1) {
        return 0;
    }

    if (ov5_021ED5E8(param0, param1) == 1) {
        return 1;
    }

    return 2;
}

int ov5_021ED99C(UnkStruct_ov5_021ED0A4 *param0, int param1)
{
    if (ov5_021ED6D4(param0, param1) == 1) {
        return 0;
    }

    if (ov5_021ED724(param0, param1) == 1) {
        return 1;
    }

    return 2;
}

void ov5_021ED9C4(UnkStruct_ov5_021ED0A4 *param0, int param1)
{
    int v0 = ov5_021ED82C(param0, param1);

    if (v0 == 0) {
        ov5_021ED3A4(param0, param1);
    }
}

void ov5_021ED9DC(UnkStruct_ov5_021ED0A4 *param0, int param1)
{
    if (ov5_021ED974(param0, param1) == 2) {
        ov5_021ED40C(param0, param1);
    }
}

void ov5_021ED9F4(UnkStruct_ov5_021ED0A4 *param0, int param1)
{
    if (ov5_021ED99C(param0, param1) == 2) {
        ov5_021ED490(param0, param1);
    }
}

void ov5_021EDA0C(UnkStruct_ov5_021ED0A4 *param0, int param1)
{
    int v0 = ov5_021EDD2C(param1);
    ov5_021ED9DC(param0, v0);

    v0 = ov5_021EDD38(param1);
    ov5_021ED9F4(param0, v0);
    ov5_021ED9C4(param0, param1);
}

void ov5_021EDA38(MapObjectManager *param0, UnkStruct_ov5_021ED0A4 *param1)
{
    ov5_021ED63C(param0, param1);
    ov5_021ED778(param0, param1);
    ov5_021ED8B8(param0, param1);
}

int ov5_021EDA54(const MapObjectManager *param0, int param1, const MapObject *param2)
{
    int v0 = 0, v1;
    MapObject *v2 = NULL;

    while (MapObjectMan_FindObjectWithStatus(param0, &v2, &v0, MAP_OBJ_STATUS_0) == 1) {
        if ((param2 != NULL) && (param2 == v2)) {
            continue;
        }

        v1 = MapObject_GetGraphicsID(v2);

        if (BerryPatchGraphics_IsBerryPatch(v1) == 1) {
            v1 = BerryPatchGraphics_GetCurrentGraphicsResourceID(v2);
        }

        if (v1 == param1) {
            return 1;
        }
    }

    return 0;
}

int ov5_021EDAB4(const MapObjectManager *param0, int param1, const MapObject *param2)
{
    int v0, v1 = 0;
    MapObject *v2 = NULL;

    while (MapObjectMan_FindObjectWithStatus(param0, &v2, &v1, MAP_OBJ_STATUS_0) == 1) {
        if ((param2 != NULL) && (param2 == v2)) {
            continue;
        }

        v0 = MapObject_GetGraphicsID(v2);

        if (v0 == 0xffff) {
            continue;
        }

        {
            const ObjectEventGfxRenderDetailsEntry *v3 = ov5_021ECD04(v2);

            if (v3->modelType != 1) {
                continue;
            }
        }

        if (BerryPatchGraphics_IsBerryPatch(v0) == 1) {
            v0 = BerryPatchGraphics_GetCurrentGraphicsResourceID(v2);
        }

        if (v0 != 0xffff) {
            if (ov5_021EDD2C(v0) == param1) {
                return 1;
            }
        }
    }

    return 0;
}

int ov5_021EDB3C(const MapObjectManager *param0, int param1, const MapObject *param2)
{
    int v0, v1 = 0;
    MapObject *v2 = NULL;

    while (MapObjectMan_FindObjectWithStatus(param0, &v2, &v1, MAP_OBJ_STATUS_0) == 1) {
        if ((param2 != NULL) && (v2 == param2)) {
            continue;
        }

        if (v0 == 0xffff) {
            continue;
        }

        {
            const ObjectEventGfxRenderDetailsEntry *v3 = ov5_021ECD04(v2);

            if (v3->modelType != 1) {
                continue;
            }
        }

        v0 = MapObject_GetGraphicsID(v2);

        if (BerryPatchGraphics_IsBerryPatch(v0) == 1) {
            v0 = BerryPatchGraphics_GetCurrentGraphicsResourceID(v2);
        }

        if (v0 != 0xffff) {
            if (ov5_021EDD38(v0) == param1) {
                return 1;
            }
        }
    }

    return 0;
}

void ov5_021EDBC4(const MapObjectManager *param0, int param1, MapObject *param2)
{
    int v0;
    UnkStruct_ov5_021ED0A4 *v1 = sub_0206285C(param0);

    v0 = ov5_021EDD2C(param1);

    if (ov5_021ED974(v1, v0) == 1) {
        if (ov5_021EDAB4(param0, v0, param2) == 0) {
            ResourceHeap_FreeItem(v1->unk_F8, v0);
            ov5_021ED610(v1, v0);
        }
    }

    v0 = ov5_021EDD38(param1);

    if (ov5_021ED99C(v1, v0) == 1) {
        if (ov5_021EDB3C(param0, v0, param2) == 0) {
            ResourceHeap_FreeItem(v1->unk_FC, v0);
            ov5_021ED74C(v1, v0);
        }
    }

    if (ov5_021ED94C(v1, param1) == 1) {
        if (ov5_021EDA54(param0, param1, param2) == 0) {
            TextureResourceManager *v2 = ov5_021EDCB0(v1);

            TextureResourceManager_RemoveTextureWithID(v2, param1);
            ov5_021ED88C(v1, param1);
            ov5_021EDFBC(v1, param1);
            ov5_021EE170(v1, param1);
        }
    }
}

void ov5_021EDC84(UnkStruct_ov5_021ED0A4 *param0, BillboardList *param1)
{
    param0->unk_E0 = param1;
}

BillboardList *ov5_021EDC8C(UnkStruct_ov5_021ED0A4 *param0)
{
    return param0->unk_E0;
}

void ov5_021EDC94(UnkStruct_ov5_021ED0A4 *param0, int param1)
{
    param0->unk_04 = param1;
}

ResourceCollection *ov5_021EDC98(const UnkStruct_ov5_021ED0A4 *param0)
{
    return param0->unk_E8;
}

ResourceCollection *ov5_021EDCA0(const UnkStruct_ov5_021ED0A4 *param0)
{
    return param0->unk_EC;
}

void ov5_021EDCA8(UnkStruct_ov5_021ED0A4 *param0, TextureResourceManager *param1)
{
    param0->unk_F0 = param1;
}

TextureResourceManager *ov5_021EDCB0(const UnkStruct_ov5_021ED0A4 *param0)
{
    return param0->unk_F0;
}

int *ov5_021EDCB8(UnkStruct_ov5_021ED0A4 *param0)
{
    return param0->unk_60;
}

int *ov5_021EDCBC(UnkStruct_ov5_021ED0A4 *param0)
{
    return param0->unk_20;
}

int *ov5_021EDCC0(UnkStruct_ov5_021ED0A4 *param0)
{
    return param0->unk_40;
}

void ov5_021EDCC4(UnkStruct_ov5_021ED0A4 *param0, int param1)
{
    param0->unk_08 = param1;
}

int ov5_021EDCC8(const UnkStruct_ov5_021ED0A4 *param0)
{
    return param0->unk_08;
}

void ov5_021EDCCC(UnkStruct_ov5_021ED0A4 *param0, int param1)
{
    param0->unk_0C = param1;
}

int ov5_021EDCD0(const UnkStruct_ov5_021ED0A4 *param0)
{
    return param0->unk_0C;
}

void ov5_021EDCD4(UnkStruct_ov5_021ED0A4 *param0, int param1)
{
    param0->unk_10 = param1;
}

int ov5_021EDCD8(const UnkStruct_ov5_021ED0A4 *param0)
{
    return param0->unk_10;
}

void ov5_021EDCDC(UnkStruct_ov5_021ED0A4 *param0, int param1)
{
    param0->unk_14 = param1;
}

int ov5_021EDCE0(const UnkStruct_ov5_021ED0A4 *param0)
{
    return param0->unk_14;
}

void ov5_021EDCE4(UnkStruct_ov5_021ED0A4 *param0, int param1)
{
    param0->unk_18 = param1;
}

int ov5_021EDCE8(const UnkStruct_ov5_021ED0A4 *param0)
{
    return param0->unk_18;
}

void ov5_021EDCEC(UnkStruct_ov5_021ED0A4 *param0, int param1)
{
    param0->unk_1C = param1;
}

int ov5_021EDCF0(const UnkStruct_ov5_021ED0A4 *param0)
{
    return param0->unk_1C;
}

void *ov5_021EDCF4(UnkStruct_ov5_021ED0A4 *param0, u32 param1, int param2)
{
    return ov5_021ECD68(param0->unk_104, param1, param2);
}

const ObjectEventGfxModelAnimEntry *ov5_021EDD04(int param0)
{
    const ObjectEventGfxModelAnimEntry *v0 = gObjectEventGfxModelAnimsTable;

    do {
        if (v0->graphicsID == param0) {
            return v0;
        }

        v0++;
    } while (v0->graphicsID != 0xffff);

    GF_ASSERT(FALSE);
    return NULL;
}

int ov5_021EDD2C(int param0)
{
    const ObjectEventGfxModelAnimEntry *v0 = ov5_021EDD04(param0);
    return v0->modelID;
}

int ov5_021EDD38(int param0)
{
    const ObjectEventGfxModelAnimEntry *v0 = ov5_021EDD04(param0);
    return v0->frameSeqID;
}

const BillboardAnim *ov5_021EDD44(int param0)
{
    const ObjectEventGfxModelAnimEntry *v0 = ov5_021EDD04(param0);
    return v0->animations;
}

u32 ov5_021EDD50(int param0);

void ov5_021EDD78(MapObject *param0, int param1)
{
    if (param1 == 1) {
        MapObject_SetStatusFlagOn(param0, MAP_OBJ_STATUS_22);
    } else {
        MapObject_SetStatusFlagOff(param0, MAP_OBJ_STATUS_22);
    }
}

int ov5_021EDD94(MapObject *param0)
{
    if (MapObject_CheckStatus(param0, MAP_OBJ_STATUS_22)) {
        return 1;
    }

    return 0;
}

void ov5_021EDDAC(UnkStruct_ov5_021ED0A4 *param0, int param1)
{
    BillboardListParams v0;
    BillboardList *v1;

    v0.maxElements = param1;
    v0.heapID = HEAP_ID_FIELD1;

    v1 = BillboardList_New(&v0);
    ov5_021EDC84(param0, v1);
    ov5_021EDC94(param0, param1);
}

void ov5_021EDDD4(BillboardList *param0)
{
    BillboardList_Delete(param0);
}

Billboard *ov5_021EDDDC(BillboardList *param0, const BillboardResources *param1, const VecFx32 *param2, u32 param3);

void ov5_021EDE3C(UnkStruct_ov5_021ED0A4 *param0, u32 param1, BillboardResources *param2);

UnkStruct_ov5_021ED0A4 *ov5_021EDEA8(const MapObject *param0);

BOOL ov5_021EDEB4(MapObject *param0, Billboard *param1);

void ov5_021EDED8(MapObject *param0, Billboard *param1);

extern const int Unk_ov5_021FF4C0[4];

int ov5_021EDF18(int param0);

extern const int Unk_ov5_021FF4D0[4];

int ov5_021EDF24(int param0);

extern const int Unk_ov5_021FF4E0[4];

int ov5_021EDF30(int param0);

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

void ov5_021EE294(UnkStruct_ov5_021ED0A4 *param0);

void ov5_021EE2C4(SysTask *param0, void *param1);

void ov5_021EE2D0(UnkStruct_ov5_021ED0A4 *param0, UnkStruct_ov5_021EE294 *param1);

void ov5_021EE320(UnkStruct_ov5_021ED0A4 *param0, int param1, int param2);

void ov5_021EE3C4(UnkStruct_ov5_021ED0A4 *param0);

Billboard *ov5_021EE3FC(MapObject *param0, int param1, UnkFuncPtr_ov5_021EE454 param2, void *param3);

Billboard *ov5_021EE454(MapObject *param0, int param1, UnkFuncPtr_ov5_021EE454 param2, void *param3);

void ov5_021EE698(SysTask *param0, void *param1);
