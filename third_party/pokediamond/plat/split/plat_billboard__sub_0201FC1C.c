#include "billboard.h"

#include "billboard_vram_transfer.h"
#include "easy3d.h"
#include "heap.h"

enum BillboardAnimStatus {
    BILLBOARD_ANIM_STATUS_RUNNING = 0,
    BILLBOARD_ANIM_STATUS_FINISHED,
};

enum BillboardRedraw {
    BILLBOARD_REDRAW_NONE = 0,
    BILLBOARD_REDRAW_NEEDED,
    BILLBOARD_REDRAW_FINISHED,
};

enum BillboardResourceValue {
    BILLBOARD_RESOURCE_MODEL_RES = 0,
    BILLBOARD_RESOURCE_TEXTURE,
};

BillboardList *FindFirstFreeBillboardList(void);
void BillboardList_Reset(BillboardList *list);
void BillboardList_Draw(BillboardList *list);
static void UpdateTexPlttAddressesForCurrentFrame(Billboard *billboard);
static void UpdateModelTextureAddresses(NNSG3dResMdl *model, const NNSG3dResTex *texture, u8 textureIdx);
static void UpdateMaterialTextureAddresses(NNSG3dResMat *material, const NNSG3dResDictTexToMatIdxData *texToMatDict, u32 textureAddress);
static void UpdateModelPlttAddresses(NNSG3dResMdl *model, const NNSG3dResTex *texture, u8 plttIdx);
static void UpdateMaterialPlttAddresses(NNSG3dResMat *material, const NNSG3dResDictPlttToMatIdxData *plttToMatDict, u32 plttAddress);
void BillboardList_InitBillboards(BillboardList *list);
Billboard *BillboardList_AllocBillboard(BillboardList *list);
BOOL BillboardList_FreeBillboard(BillboardList *list, Billboard *billboard);
void AppendBillboardToList(Billboard *sentinel, Billboard *newBillboard);
void BillboardList_Remove(Billboard *billboard);
void Billboard_SetKeysAndBindModelSet(Billboard *billboard);
void ReleaseVRAMKeysAndModelSet(Billboard *billboard);
void *BillboardResources_GetValue(const BillboardResources *resources, int value);
const BillboardAnim *Billboard_GetAnimAt(const BillboardAnim *anims, int index);
NNSG3dResMdlSet *RetrieveBillboardResources(const BillboardResources *resources, NNSG3dResMdl **outModel, NNSG3dResTex **outTexture);
NNSG3dResTex *BillboardResources_GetTexture(const BillboardResources *resources);
void SetAndAppendBillboard(Billboard *billboard, const BillboardResources *resources);
void AllocResourcesAndAppendBillboard(Billboard *billboard, const BillboardResources *resources);
void ResetResourcesAndAppendBillboard(Billboard *billboard, const BillboardResources *resources);
fx32 GetAnimStartFrame(const Billboard *billboard, int animNum);
int GetAndAdvanceAnim(Billboard *billboard, fx32 numFrames);
int AdvanceAnim(const BillboardAnim *anim, fx32 *currFrame, fx32 numFrames);
void AllocTextureVRAM(const NNSG3dResTex *texture, NNSG3dTexKey *texKey, NNSG3dTexKey *tex4x4Key, NNSG3dPlttKey *plttKey);
void ReleaseVRAMKeys(NNSG3dResTex *texture, NNSG3dTexKey *texKey, NNSG3dTexKey *tex4x4Key, NNSG3dPlttKey *outPlttKey);
void SetKeysAndBindModelSet(NNSG3dResTex *texture, NNSG3dResMdlSet *modelSet, NNSG3dTexKey *texKey, NNSG3dTexKey *tex4x4Key, NNSG3dPlttKey *plttKey);
void FreeVRAMKeys(NNSG3dTexKey *texKey, NNSG3dTexKey *tex4x4Key, NNSG3dPlttKey *plttKey);
BOOL AreTexturesSameSize(const NNSG3dResTex *texture1, const NNSG3dResTex *texture2);
void Billboard_ResetVRAMTransfer(BillboardList *unused, Billboard *billboard);
void Billboard_AllocTextureAndSetModel(Billboard *billboard, const BillboardResources *resources);
void Billboard_InitAnimAndRequestTransfer(const BillboardList *list, Billboard *billboard, const BillboardResources *resources);
void SetBillboardModelSetAndAnimTexture(Billboard *billboard, const BillboardResources *resources);
void SetBillboardGfxSeqAndResetVRAMTransfer(Billboard *billboard, const BillboardResources *resources);

extern BillboardList *sBillboardLists;
extern int sBillboardListCount;

void BillboardList_Reset(BillboardList *list);

void Billboard_Reset(Billboard *billboard);

void BillboardLists_Create(int count, enum HeapID heapID);

void BillboardLists_Delete(void);

void BillboardLists_Draw(void);

BillboardList *BillboardList_New(const BillboardListParams *params);

BOOL BillboardList_Delete(BillboardList *list);

BOOL BillboardList_DeleteAll(BillboardList *list);

BOOL BillboardList_IsRedrawing(BillboardList *list);

void BillboardList_ResetRedraw(BillboardList *list);

BillboardList *FindFirstFreeBillboardList(void);

void BillboardList_Draw(BillboardList *list);

void AllocResourcesAndAppendBillboard(Billboard *billboard, const BillboardResources *resources);

void ResetResourcesAndAppendBillboard(Billboard *billboard, const BillboardResources *resources);

void AllocTextureVRAM(const NNSG3dResTex *texture, NNSG3dTexKey *texKey, NNSG3dTexKey *tex4x4Key, NNSG3dPlttKey *plttKey);

void ReleaseVRAMKeys(NNSG3dResTex *texture, NNSG3dTexKey *texKey, NNSG3dTexKey *tex4x4Key, NNSG3dPlttKey *outPlttKey);

void SetKeysAndBindModelSet(NNSG3dResTex *texture, NNSG3dResMdlSet *modelSet, NNSG3dTexKey *texKey, NNSG3dTexKey *tex4x4Key, NNSG3dPlttKey *plttKey);

void FreeVRAMKeys(NNSG3dTexKey *texKey, NNSG3dTexKey *tex4x4Key, NNSG3dPlttKey *plttKey);

BOOL AreTexturesSameSize(const NNSG3dResTex *texture1, const NNSG3dResTex *texture2);

void Billboard_ResetVRAMTransfer(BillboardList *unused, Billboard *billboard);

void Billboard_AllocTextureAndSetModel(Billboard *billboard, const BillboardResources *resources);

void Billboard_InitAnimAndRequestTransfer(const BillboardList *list, Billboard *billboard, const BillboardResources *resources);

void SetBillboardModelSetAndAnimTexture(Billboard *billboard, const BillboardResources *resources);

void SetBillboardGfxSeqAndResetVRAMTransfer(Billboard *billboard, const BillboardResources *resources);

Billboard *BillboardList_Append(const BillboardTemplate *template);

BOOL Billboard_Delete(Billboard *billboard);

void BillboardResources_Set(BillboardResources *resources, void *modelRes, const NNSG3dResTex *texture, const BillboardAnim *anims, const BillboardGfxSequence *gfxSequence, NNSGfdTexKey texKey, NNSGfdTexKey tex4x4Key, NNSGfdPlttKey plttKey);

void BillboardResources_SetWithoutKeys(BillboardResources *resources, void *modelRes, const NNSG3dResTex *texture, const BillboardAnim *anims, const BillboardGfxSequence *gfxSequence);

void Billboard_SetPos(Billboard *billboard, const VecFx32 *pos);

const VecFx32 *Billboard_GetPos(const Billboard *billboard);

void Billboard_SetScale(Billboard *billboard, const VecFx32 *scale);

const VecFx32 *Billboard_GetScale(const Billboard *billboard);

void Billboard_SetRotMatrix(Billboard *billboard, const MtxFx33 *rotMatrix);

const MtxFx33 *Billboard_GetRotMatrix(const Billboard *billboard);

void Billboard_SetDrawFlag(Billboard *billboard, u8 draw);

u8 Billboard_GetDrawFlag(const Billboard *billboard);

void Billboard_SetAnimNum(Billboard *billboard, int animNum);

int Billboard_GetAnimNum(const Billboard *billboard);

int Billboard_AdvanceAnim(Billboard *billboard, fx32 numFrames);

void Billboard_SetFrameNum(Billboard *billboard, fx32 frameNum);

fx32 Billboard_GetFrameNum(const Billboard *billboard);

void Billboard_SetAnimFrameNum(Billboard *billboard, fx32 animFrameNum);

fx32 Billboard_GetAnimFrameNum(const Billboard *billboard);

NNSG3dResMdl *Billboard_GetModel(const Billboard *billboard);

int Billboard_GetState(const Billboard *billboard);

void Billboard_TryRequestVRAMTransfer(Billboard *billboard);

NNSG3dResMdl *Billboard_GetModel2(Billboard *billboard);

NNSG3dResTex *Billboard_GetTexture(Billboard *billboard);

NNSG3dRenderObj *Billboard_GetRenderObj(Billboard *billboard);

void Billboard_SetCallback(Billboard *billboard, BillboardCallback callback, void *callbackParam);

void UpdateTexPlttAddressesForCurrentFrame(Billboard *billboard);

void UpdateModelTextureAddresses(NNSG3dResMdl *model, const NNSG3dResTex *texture, u8 textureIdx);

void UpdateMaterialTextureAddresses(NNSG3dResMat *material, const NNSG3dResDictTexToMatIdxData *texToMatDict, u32 textureAddress);

void UpdateModelPlttAddresses(NNSG3dResMdl *model, const NNSG3dResTex *texture, u8 plttIdx);

void UpdateMaterialPlttAddresses(NNSG3dResMat *material, const NNSG3dResDictPlttToMatIdxData *plttToMatDict, u32 plttAddress);

void BillboardList_InitBillboards(BillboardList *list);

Billboard *BillboardList_AllocBillboard(BillboardList *list);

BOOL BillboardList_FreeBillboard(BillboardList *list, Billboard *billboard);

void AppendBillboardToList(Billboard *sentinel, Billboard *newBillboard);

void BillboardList_Remove(Billboard *billboard);

NNSG3dResMdlSet *RetrieveBillboardResources(const BillboardResources *resources, NNSG3dResMdl **outModel, NNSG3dResTex **outTexture);

NNSG3dResTex *BillboardResources_GetTexture(const BillboardResources *resources);

void SetAndAppendBillboard(Billboard *billboard, const BillboardResources *resources);

fx32 GetAnimStartFrame(const Billboard *billboard, int animNum);

int GetAndAdvanceAnim(Billboard *billboard, fx32 numFrames);

int AdvanceAnim(const BillboardAnim *anim, fx32 *currentFrame, fx32 numFrames)
{
    int status = BILLBOARD_ANIM_STATUS_RUNNING;

    if (anim->startFrame * FX32_ONE > *currentFrame || anim->endFrame * FX32_ONE < *currentFrame) {
        *currentFrame = anim->startFrame * FX32_ONE;
    } else if (anim->endFrame * FX32_ONE < *currentFrame + numFrames) {
        if (anim->animType == BILLBOARD_ANIM_TYPE_LOOP) {
            *currentFrame = anim->startFrame * FX32_ONE;
        } else {
            status = BILLBOARD_ANIM_STATUS_FINISHED;
            *currentFrame = anim->endFrame * FX32_ONE;
        }
    } else {
        *currentFrame += numFrames;
    }

    return status;
}

void Billboard_SetKeysAndBindModelSet(Billboard *billboard);

void ReleaseVRAMKeysAndModelSet(Billboard *billboard);

void *BillboardResources_GetValue(const BillboardResources *resources, int value);

const BillboardAnim *Billboard_GetAnimAt(const BillboardAnim *anims, int index);
