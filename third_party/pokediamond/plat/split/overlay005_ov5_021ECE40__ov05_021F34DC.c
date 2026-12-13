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


typedef struct UnkStruct_ov05_021F34DC {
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
} UnkStruct_ov05_021F34DC;

BOOL sub_02054AF0(u8 behavior);
void ov05_021F36D8(SysTask *task, void *param1);
Billboard *ov05_021F2E70(BillboardList *param0, const BillboardResources *param1, const VecFx32 *param2);

void ov05_021F34DC(MapObject *param0, int param1)
{
    VecFx32 v0;
    int v1, v2, v3;
    const ObjectEventGfxFileEntry *v7;
    UnkStruct_ov5_021ED0A4 *v8 = ov5_021EDEA8(param0);
    BillboardList *v9 = ov5_021EDC8C(v8);
    Billboard *v10 = ov5_021EB1A0(param0);
    UnkStruct_ov05_021F34DC *v11 = Heap_AllocAtEnd(HEAP_ID_FIELD1, sizeof(UnkStruct_ov05_021F34DC));

    memset(v11, 0, sizeof(UnkStruct_ov05_021F34DC));

    v11->unk_00 = param1;
    v11->unk_50 = param0;
    v2 = MapObject_GetGraphicsID(param0);

    {
        v1 = 0;
        v3 = ov5_021EDD2C(v2);
        v7 = gObjectEventGfxModelsTable;

        do {
            if (v7->id == v3) {
                break;
            }
            v7++;
            v1++;
        } while (v7->id != 0xffff);

        GF_ASSERT(v7->id != 0xffff);
        v11->unk_08 = ov5_021EDCF4(v8, v7->narcIdx, 0);
    }
    {
        v1 = 0;
        v3 = ov5_021EDD38(v2);
        v7 = gObjectEventGfxFrameSeqsTable;

        do {
            if (v7->id == v3) {
                break;
            }
            v7++;
            v1++;
        } while (v7->id != 0xffff);

        GF_ASSERT(v7->id != 0xffff);
        v11->unk_0C = ov5_021EDCF4(v8, v7->narcIdx, 0);
        BillboardGfxSequence_SetData(v11->unk_0C, &v11->unk_14);
    }
    {
        v1 = 0;
        v3 = v2;
        v7 = gObjectEventGfxTexturesTable;

        do {
            if (v7->id == v3) {
                break;
            }
            v7++;
            v1++;
        } while (v7->id != 0xffff);

        GF_ASSERT(v7->id != 0xffff);
        v11->unk_10 = ov5_021EDCF4(v8, v7->narcIdx, 0);
    }

    BillboardResources_SetWithoutKeys(&v11->unk_28, v11->unk_08, NNS_G3dGetTex(v11->unk_10), ov5_021EDD44(v2), &v11->unk_14);

    {
        const VecFx32 *v4 = Billboard_GetPos(v10);

        v0 = *v4;
        v11->unk_24 = ov05_021F2E70(v9, &v11->unk_28, &v0);
        GF_ASSERT(v11->unk_24 != NULL);
    }

    Billboard_SetAnimNum(v11->unk_24, Billboard_GetAnimNum(v10));
    Billboard_SetAnimFrameNum(v11->unk_24, Billboard_GetAnimFrameNum(v10));
    Billboard_SetFrameNum(v11->unk_24, Billboard_GetFrameNum(v10));
    Billboard_AdvanceAnim(v11->unk_24, 0);
    Billboard_SetDrawFlag(v11->unk_24, 1);
    Billboard_TryRequestVRAMTransfer(v11->unk_24);

    {
        if (sub_02062F64(param0) == 1) {
            VecFx32 v12;
            int v13;
            int v14 = MapObject_CalculateTaskPriority(param0, 2);
            u8 v15 = MapObject_GetTileBehaviorFromDir(param0, 1);

            v13 = 0;

            if (sub_02054AF0(v15) == FALSE) {
                v13 = 1;
            }

            MapObject_GetPosPtr(param0, &v12);
            v11->unk_54 = ov5_021F1BA4(MapObject_GetFieldEffectManager(param0), &v11->unk_28, v11->unk_24, &v12, v13, v14);
        }
    }

    sub_02061B48(param0);
    ov5_021EDBC4(v8->unk_104, v2, param0);
    sub_02061AB4(param0, param1);

    {
        int v16 = MapObjectMan_GetTaskBasePriority(v8->unk_104);
        SysTask *v17 = SysTask_ExecuteAfterVBlank(ov05_021F36D8, v11, 0xff);

        GF_ASSERT(v17 != NULL);
        ov05_021F36D8(v17, v11);
    }
}
