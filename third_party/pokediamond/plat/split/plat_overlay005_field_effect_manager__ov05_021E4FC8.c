#include "overlay005/field_effect_manager.h"

#include <nitro.h>
#include <string.h>

#include "constants/field/field_effect_renderer.h"

#include "struct_decls/map_object.h"

#include "field/field_system.h"
#include "overlay005/area_light.h"
#include "overlay005/field_effect_renderer.h"
#include "overlay005/resource_heap.h"

#include "billboard.h"
#include "heap.h"
#include "map_object.h"
#include "narc.h"
#include "overworld_anim_manager.h"
#include "resource_collection.h"
#include "simple3d.h"
#include "sys_task.h"
#include "sys_task_manager.h"

typedef struct UnkStruct_ov5_021DF8FC_t {
    enum HeapID heapID;
    u16 unk_04;
    u16 unk_06;
    u16 unk_08;
    u16 unk_0A;
    BillboardList *unk_0C;
    ResourceHeap *modelResHeap;
    ResourceHeap *metadataResHeap;
    TextureResourceManager *texResMan;
    UnkStruct_ov5_021DF8C8 *unk_1C;
    BillboardResources *unk_20;
} UnkStruct_ov5_021DF8FC;

typedef struct UnkStruct_ov5_021DF8C8_t {
    u32 unk_00;
    BillboardResources *unk_04;
} UnkStruct_ov5_021DF8C8;

typedef struct FieldEffectTexture {
    BOOL valid;
    u32 texID;
    TextureResourceManager *texResMan;
} FieldEffectTexture;

u32 GetHeapID(const FieldEffectManager *fieldEffMan);
void OpenArchive(FieldEffectManager *fieldEffMan);
void CloseArchive(FieldEffectManager *fieldEffMan);
void ResetAllRenderers(FieldEffectManager *fieldEffMan);
void InitRenderer(FieldEffectManager *fieldEffMan, u32 id);
void FieldEffectRenderer_Free(FieldEffectManager *fieldEffMan, FieldEffectRenderer *fieldEffRenderer);
void FreeRenderers(FieldEffectManager *fieldEffMan);
FieldEffectRenderer *FindFreeRenderer(FieldEffectManager *fieldEffMan);
FieldEffectRenderer *GetRenderer(FieldEffectManager *fieldEffMan, u32 id);
void FieldEffectRenderer_Reset(FieldEffectRenderer *fieldEffRenderer);
void FieldEffectRenderer_Init(FieldEffectRenderer *fieldEffRenderer, u32 id, void *context);
int FieldEffectRenderer_IsInvalid(const FieldEffectRenderer *fieldEffRenderer);
const FieldEffectRendererFuncs *GetRendererFuncs(u32 id);
void InitAnimManagerList(FieldEffectManager *fieldEffMan);
void FinishAndFreeAnimations(FieldEffectManager *fieldEffMan);
void RenderFieldEffects(FieldEffectManager *fieldEffMan);
void ov5_021DF754(FieldEffectManager *param0, enum HeapID heapID, u32 param2, u32 param3, u32 param4, u32 param5, u32 param6, u32 param7, u32 param8);
void ov5_021DF7C4(FieldEffectManager *fieldEffMan);
void ov5_021DF8C8(FieldEffectManager *fieldEffMan, UnkStruct_ov5_021DF8FC *graphicsManager, u32 objectCount);
void ov5_021DF8FC(UnkStruct_ov5_021DF8FC *graphicsManager);
BillboardResources *ov5_021DF9B4(UnkStruct_ov5_021DF8FC *graphicsManager, u32 id);
void ov5_021DF910(UnkStruct_ov5_021DF8FC *graphicsManager, u32 id);
BillboardResources *ov5_021DF930(UnkStruct_ov5_021DF8FC *graphicsManager, u32 id, void *modelData, BillboardGfxSequence *textureData, void *textureResource, TextureResource *texture, const BillboardAnim *effectData);
void UploadTextureResourceToVRamDuringVBlank(FieldEffectManager *fieldEffMan, u32 texID, TextureResourceManager *texResMan);
void UploadTextureResourceToVRamTask(SysTask *task, void *context);
void DiscardTextureDataTask(SysTask *task, void *context);

FieldEffectManager *FieldEffectManager_New(FieldSystem *fieldSystem, u32 rendererCount, enum HeapID heapID);

void FieldEffectManager_InitAnimManagerList(FieldEffectManager *fieldEffMan, u32 animManCount);

void ov5_021DF488(FieldEffectManager *fieldEffMan, enum HeapID heapID, u32 param2, u32 param3, u32 param4, u32 param5, u32 param6, u32 param7, u32 param8);

void FieldEffectManager_InitRenderer(FieldEffectManager *fieldEffMan, u32 id);

void FieldEffectManager_InitRenderers(FieldEffectManager *fieldEffMan, const u32 *idIter);

int FieldEffectManager_HasRenderer(FieldEffectManager *fieldEffMan, u32 id);

void FieldEffectManager_Render(FieldEffectManager *fieldEffMan);

void FieldEffectManager_Free(FieldEffectManager *fieldEffMan);

void *FieldEffectManager_HeapAlloc(const FieldEffectManager *fieldEffMan, u32 size, BOOL allocAtEnd);

void *FieldEffectManager_HeapAllocInit(const FieldEffectManager *fieldEffMan, u32 size, BOOL allocAtEnd, u32 initValue);

void FieldEffectManager_HeapFree(void *data);

void *FieldEffectManager_GetRendererContext(FieldEffectManager *fieldEffMan, u32 id);

FieldSystem *FieldEffectManager_GetFieldSystem(const FieldEffectManager *fieldEffMan);

FieldEffectManager *MapObject_GetFieldEffectManager(const MapObject *mapObject);

u32 GetHeapID(const FieldEffectManager *fieldEffMan);

void OpenArchive(FieldEffectManager *fieldEffMan);

void CloseArchive(FieldEffectManager *fieldEffMan);

u32 FieldEffectManager_GetNARCMemberSize(FieldEffectManager *fieldEffMan, u32 memberIndex);

void FieldEffectManager_ReadNARCWholeMember(FieldEffectManager *fieldEffMan, u32 memberIndex, void *dest);

void *FieldEffectManager_AllocAndReadNARCWholeMember(FieldEffectManager *fieldEffMan, u32 memberIndex, BOOL allocAtEnd);

void ResetAllRenderers(FieldEffectManager *fieldEffMan);

void InitRenderer(FieldEffectManager *fieldEffMan, u32 id);

void FieldEffectRenderer_Free(FieldEffectManager *fieldEffMan, FieldEffectRenderer *fieldEffRenderer);

void FreeRenderers(FieldEffectManager *fieldEffMan);

FieldEffectRenderer *FindFreeRenderer(FieldEffectManager *fieldEffMan);

FieldEffectRenderer *GetRenderer(FieldEffectManager *fieldEffMan, u32 id);

void FieldEffectRenderer_Reset(FieldEffectRenderer *fieldEffRenderer);

void FieldEffectRenderer_Init(FieldEffectRenderer *fieldEffRenderer, u32 id, void *context);

int FieldEffectRenderer_IsInvalid(const FieldEffectRenderer *fieldEffRenderer);

const FieldEffectRendererFuncs *GetRendererFuncs(u32 id);

void InitAnimManagerList(FieldEffectManager *fieldEffMan);

void FinishAndFreeAnimations(FieldEffectManager *fieldEffMan);

void RenderFieldEffects(FieldEffectManager *fieldEffMan);

OverworldAnimManager *FieldEffectManager_InitAnimManager(const FieldEffectManager *fieldEffMan, const OverworldAnimManagerFuncs *funcs, const VecFx32 *initialPos, int userInt, const void *userData, int sysTaskPriority);

void FieldEffectManager_FinishAnimManager(OverworldAnimManager *animMan);

void ov5_021DF754(FieldEffectManager *param0, enum HeapID heapID, u32 param2, u32 param3, u32 param4, u32 param5, u32 param6, u32 param7, u32 param8);

void ov5_021DF7C4(FieldEffectManager *fieldEffMan);

Billboard *ov5_021DF7F8(FieldEffectManager *param0, const BillboardResources *param1, const VecFx32 *param2);

Billboard *ov5_021DF84C(FieldEffectManager *param0, u32 param1, const VecFx32 *param2);

BillboardResources *ov5_021DF864(FieldEffectManager *param0, u32 param1, u32 param2, u32 param3, u32 param4, int param5, const BillboardAnim *param6);

void ov5_021DF8C8(FieldEffectManager *param0, UnkStruct_ov5_021DF8FC *param1, u32 param2);

void ov5_021DF8FC(UnkStruct_ov5_021DF8FC *param0);

void ov5_021DF910(UnkStruct_ov5_021DF8FC *param0, u32 param1);

BillboardResources *ov5_021DF930(UnkStruct_ov5_021DF8FC *param0, u32 param1, void *param2, BillboardGfxSequence *param3, void *param4, TextureResource *param5, const BillboardAnim *param6)
{
    BillboardResources *v0 = NULL;

    {
        u32 v1 = param0->unk_04;
        UnkStruct_ov5_021DF8C8 *v2 = param0->unk_1C;

        do {
            if (v2->unk_00 == param1) {
                return v2->unk_04;
            }

            v2++;
            v1--;
        } while (v1);

        v2 = param0->unk_1C;
        v1 = param0->unk_04;

        do {
            if (v2->unk_00 == 14) {
                v2->unk_00 = param1;
                v0 = v2->unk_04;
                break;
            }

            v2++;
            v1--;
        } while (v1);
    }

    GF_ASSERT(v0 != NULL);
    memset(v0, 0, sizeof(BillboardResources));

    v0->modelRes = param2;
    v0->gfxSequence = *param3;
    v0->texture = param4;

    if (param5 != NULL) {
        v0->texKey = sub_020211AC(param5);
        v0->tex4x4Key = sub_020211BC(param5);
        v0->plttKey = sub_020211CC(param5);
    }

    v0->anims = param6;
    return v0;
}

BillboardResources *ov5_021DF9B4(UnkStruct_ov5_021DF8FC *param0, u32 param1)
{
    u32 v0 = param0->unk_04;
    UnkStruct_ov5_021DF8C8 *v1 = param0->unk_1C;

    do {
        if (v1->unk_00 == param1) {
            return v1->unk_04;
        }

        v1++;
        v0--;
    } while (v0);

    GF_ASSERT(FALSE);
    return NULL;
}

void ov5_021DF9D4(FieldEffectManager *fieldEffMan, u32 slotID);

void ov5_021DF9E0(FieldEffectManager *fieldEffMan, u32 slotID, u32 resourceID);

void *ov5_021DF9FC(FieldEffectManager *fieldEffMan, u32 slotID);

void ov5_021DFA08(FieldEffectManager *fieldEffMan, u32 slotID);

void ov5_021DFA14(FieldEffectManager *fieldEffMan, u32 slotID, u32 resourceID);

void ov5_021DFA30(FieldEffectManager *fieldEffMan, u32 slotID);

void ov5_021DFA3C(FieldEffectManager *fieldEffMan, u32 slotID, u32 param2, u32 param3);

void ov5_021DFA7C(FieldEffectManager *fieldEffMan, u32 slotID);

void UploadTextureResourceToVRamDuringVBlank(FieldEffectManager *fieldEffMan, u32 texID, TextureResourceManager *texResMan);

void UploadTextureResourceToVRamTask(SysTask *task, void *context);

void DiscardTextureDataTask(SysTask *task, void *context);

void FieldEffectManager_LoadModel(FieldEffectManager *fieldEffMan, Simple3DModel *model, u32 modelIndex, u32 memberIdx, BOOL allocAtEnd);

void FieldEffectManager_LoadAnimation(FieldEffectManager *fieldEffMan, Simple3DAnimation *anim, u32 unused, u32 memberIndex, BOOL allocAtEnd);

void FieldEffectManager_ApplyAnimCopyToModel(FieldEffectManager *fieldEffMan, Simple3DAnimation *destAnim, const Simple3DModel *model, Simple3DAnimation *srcAnim, u32 unused);
