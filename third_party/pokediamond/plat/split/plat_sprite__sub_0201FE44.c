#include "sprite.h"

#include <nitro.h>
#include <string.h>

#include "heap.h"
#include "system.h"

typedef void (*SpriteDrawFunc)(const SpriteList *, Sprite *);
typedef void (*SpriteAnimUpdateFunc)(Sprite *);

void SpriteList_Reset(SpriteList *list);
static enum CellAnimType SpriteResourcesHeader_GetCellType(const SpriteResourcesHeader *resourceData);
static void Sprite_SetCellBank(const NNSG2dCellDataBank *cellBank, Sprite *sprite);
static void Sprite_SetCellAnimBank(const NNSG2dCellAnimBankData *cellAnimBank, Sprite *sprite);
static void Sprite_SetMultiCellBank(const NNSG2dMultiCellDataBank *multiCellBank, Sprite *sprite);
static void Sprite_SetMultiCellAnimBank(const NNSG2dMultiCellAnimBankData *multiCellAnimBank, Sprite *sprite);
static void Sprite_CreateCellAnim(Sprite *sprite, enum HeapID heapID);
static void Sprite_CreateVRamCellAnim(const SpriteResourcesHeader *resourceData, Sprite *sprite, enum HeapID heapID);
static void Sprite_CreateMultiCellAnim(Sprite *sprite, enum HeapID heapID);
BOOL SpriteList_InitSprite(const SpriteList *list,
    const SpriteResourcesHeader *resourceData,
    Sprite *sprite,
    enum HeapID heapID);
u32 GetPaletteIndexForProxy(const NNSG2dImagePaletteProxy *paletteProxy, u32 vramType);
static void SpriteList_DrawSprite(const SpriteList *list, Sprite *sprite);
static void SpriteList_DrawSprite_Stub(const SpriteList *list, Sprite *sprite);
static void Sprite_UpdateAnimInternal(Sprite *list);
static void Sprite_UpdateAnimInternal_Stub(Sprite *list);
void SpriteList_Insert(SpriteList *list, Sprite *sprite);
static void SpriteList_Remove(Sprite *sprite);
void SpriteList_InitSprites(SpriteList *list);
Sprite *SpriteList_AllocSprite(SpriteList *list);
static BOOL SpriteList_FreeSprite(SpriteList *list, Sprite *sprite);

SpriteList *SpriteList_New(const SpriteListParams *params);

BOOL SpriteList_Delete(SpriteList *list);

BOOL SpriteList_SetActive(SpriteList *list, u8 active);

BOOL SpriteList_DeleteAll(SpriteList *list);

void SpriteList_Update(const SpriteList *list);

void SpriteList_Reset(SpriteList *list)
{
    list->sprites = NULL;
    list->capacity = 0;
    list->freeSprites = NULL;
    list->freeSpriteHead = 0;
    list->renderer = NULL;

    Sprite_Reset(&list->sentinelData);
    list->active = FALSE;
}

void Sprite_Reset(Sprite *sprite)
{
    sprite->list = NULL;
    memset(sprite, 0, sizeof(Sprite));

    NNS_G2dInitImageProxy(&sprite->imageProxy);
    NNS_G2dInitImagePaletteProxy(&sprite->paletteProxy);

    sprite->explicitOamMode = GX_OAM_MODE_NORMAL;
}

Sprite *SpriteList_AddAffine(const AffineSpriteListTemplate *template)
{
    Sprite *sprite = SpriteList_AllocSprite(template->list);
    if (sprite == NULL) {
        return NULL;
    }

    sprite->list = template->list;
    sprite->activeAnimID = 0;
    sprite->position = template->position;
    sprite->affineScale = template->affineScale;
    sprite->affineZRotation = template->affineZRotation;
    sprite->vramType = template->vramType;
    sprite->priority = template->priority;
    sprite->affineOverwriteMode = NNS_G2D_RND_AFFINE_OVERWRITE_NONE;
    sprite->flip = NNS_G2D_RENDERERFLIP_NONE;
    sprite->explicitMosaic = FALSE;
    sprite->explicitOamMode = GX_OAM_MODE_NORMAL;
    sprite->overwriteFlags = NNS_G2D_RND_OVERWRITE_PLTTNO_OFFS | NNS_G2D_RND_OVERWRITE_PRIORITY;

    NNS_G2dSetRndCoreAffineOverwriteMode(
        &template->list->renderer->rendererCore,
        sprite->affineOverwriteMode);
    NNS_G2dSetRndCoreFlipMode(
        &template->list->renderer->rendererCore,
        sprite->flip & NNS_G2D_RENDERERFLIP_H,
        sprite->flip & NNS_G2D_RENDERERFLIP_V);

    sprite->draw = TRUE;
    sprite->animate = FALSE;
    sprite->animSpeed = (FX32_ONE * 2);

    if (SpriteList_InitSprite(template->list, template->resourceData, sprite, template->heapID) == FALSE) {
        Sprite_Delete(sprite);
        return NULL;
    }

    sprite->explicitPaletteOffset = GetPaletteIndexForProxy(&sprite->paletteProxy, sprite->vramType);
    sprite->explicitPalette = sprite->explicitPaletteOffset;

    SpriteList_Insert(template->list, sprite);

    return sprite;
}

Sprite *SpriteList_Add(const SpriteListTemplate *template)
{
    AffineSpriteListTemplate affineTemplate;

    affineTemplate.list = template->list;
    affineTemplate.resourceData = template->resourceData;
    affineTemplate.position = template->position;
    affineTemplate.affineScale.x = FX32_ONE;
    affineTemplate.affineScale.y = FX32_ONE;
    affineTemplate.affineScale.z = FX32_ONE;
    affineTemplate.affineZRotation = 0;
    affineTemplate.priority = template->priority;
    affineTemplate.vramType = template->vramType;
    affineTemplate.heapID = template->heapID;

    return SpriteList_AddAffine(&affineTemplate);
}

void Sprite_Delete(Sprite *sprite);

void Sprite_SetPosition(Sprite *sprite, const VecFx32 *position);

void Sprite_SetAffineTranslation(Sprite *sprite, const VecFx32 *translation);

void Sprite_SetAffineScale(Sprite *sprite, const VecFx32 *scale);

void Sprite_SetAffineScaleEx(Sprite *sprite, const VecFx32 *scale, enum AffineOverwriteMode mode);

void Sprite_SetAffineZRotation(Sprite *sprite, u16 angle);

void Sprite_SetAffineZRotationEx(Sprite *sprite, u16 angle, enum AffineOverwriteMode mode);

void Sprite_SetDrawFlag(Sprite *sprite, BOOL draw);

void Sprite_SetAnimateFlag(Sprite *sprite, BOOL animate);

void Sprite_SetAnimSpeed(Sprite *sprite, fx32 speed);

void Sprite_SetAffineOverwriteMode(Sprite *sprite, enum AffineOverwriteMode mode);

void Sprite_SetFlipMode(Sprite *sprite, u32 mode);

const VecFx32 *Sprite_GetPosition(const Sprite *sprite);

const VecFx32 *Sprite_GetAffineScale(const Sprite *sprite);

u16 Sprite_GetAffineZRotation(const Sprite *sprite);

BOOL Sprite_GetDrawFlag(const Sprite *sprite);

BOOL Sprite_GetAnimateFlag(const Sprite *sprite);

u32 Sprite_GetAnimCount(const Sprite *sprite);

void Sprite_SetAnim(Sprite *sprite, u32 animID);

void Sprite_SetAnimNoRestart(Sprite *sprite, u32 animID);

void Sprite_RestartAnim(Sprite *sprite);

u32 Sprite_GetActiveAnim(const Sprite *sprite);

void Sprite_UpdateAnim(Sprite *sprite, fx32 frames);

void Sprite_SetAnimFrame(Sprite *sprite, u16 frame);

u16 Sprite_GetAnimFrame(const Sprite *sprite);

void Sprite_SetExplicitPriority(Sprite *sprite, u8 priority);

u8 Sprite_GetExplicitPriority(const Sprite *sprite);

void Sprite_SetExplicitPalette(Sprite *sprite, u32 palette);

void Sprite_SetExplicitPaletteWithOffset(Sprite *sprite, u32 palette);

u32 Sprite_GetExplicitPalette(const Sprite *sprite);

void Sprite_SetExplicitPaletteOffset(Sprite *sprite, u32 paletteOffset);

void Sprite_SetExplicitPaletteOffsetAutoAdjust(Sprite *sprite, u32 paletteOffset);

u32 Sprite_GetExplicitPaletteOffset(const Sprite *sprite);

void Sprite_SetPriority(Sprite *sprite, u32 priority);

u32 Sprite_GetPriority(const Sprite *sprite);

void Sprite_SetImageProxy(Sprite *sprite, const NNSG2dImageProxy *imageProxy);

NNSG2dImageProxy *Sprite_GetImageProxy(Sprite *sprite);

NNSG2dImagePaletteProxy *Sprite_GetPaletteProxy(Sprite *paletteProxy);

void Sprite_SetMosaicFlag(Sprite *sprite, BOOL mosaic);

NNS_G2D_VRAM_TYPE Sprite_GetVRamType(const Sprite *sprite);

BOOL Sprite_IsAnimated(Sprite *sprite);

void Sprite_SetExplicitOAMMode(Sprite *sprite, GXOamMode mode);

void Utility_Clear2DMainOAM(enum HeapID heapID);

void Utility_Clear2DSubOAM(enum HeapID heapID);

u32 Sprite_GetUserAttrForAnimFrame(const Sprite *sprite, u32 animID, u32 frame);

u32 Sprite_GetUserAttrForCurrentAnimFrame(const Sprite *sprite);

BOOL SpriteList_InitSprite(const SpriteList *list,
    const SpriteResourcesHeader *resourceData,
    Sprite *sprite,
    enum HeapID heapID);

enum CellAnimType SpriteResourcesHeader_GetCellType(const SpriteResourcesHeader *resourceData);

void Sprite_SetCellBank(const NNSG2dCellDataBank *cellBank, Sprite *sprite);

void Sprite_SetCellAnimBank(const NNSG2dCellAnimBankData *cellAnimBank, Sprite *sprite);

void Sprite_SetMultiCellBank(const NNSG2dMultiCellDataBank *multiCellBank, Sprite *sprite);

void Sprite_SetMultiCellAnimBank(const NNSG2dMultiCellAnimBankData *multiCellAnimBank, Sprite *sprite);

void Sprite_CreateCellAnim(Sprite *sprite, enum HeapID heapID);

void Sprite_CreateVRamCellAnim(const SpriteResourcesHeader *resourceData, Sprite *sprite, enum HeapID heapID);

void Sprite_CreateMultiCellAnim(Sprite *sprite, enum HeapID heapID);

u32 GetPaletteIndexForProxy(const NNSG2dImagePaletteProxy *paletteProxy, u32 vramType);

void SpriteList_DrawSprite(const SpriteList *list, Sprite *sprite);

void SpriteList_DrawSprite_Stub(const SpriteList *list, Sprite *sprite);

void Sprite_UpdateAnimInternal(Sprite *sprite);

void Sprite_UpdateAnimInternal_Stub(Sprite *sprite);

void SpriteList_Insert(SpriteList *list, Sprite *sprite);

void SpriteList_Remove(Sprite *sprite);

void SpriteList_InitSprites(SpriteList *list);

Sprite *SpriteList_AllocSprite(SpriteList *list);

BOOL SpriteList_FreeSprite(SpriteList *list, Sprite *sprite);
