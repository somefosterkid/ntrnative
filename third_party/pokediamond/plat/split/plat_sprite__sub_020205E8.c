#include "sprite.h"

#include <nitro.h>
#include <string.h>

#include "heap.h"
#include "system.h"

typedef void (*SpriteDrawFunc)(const SpriteList *, Sprite *);
typedef void (*SpriteAnimUpdateFunc)(Sprite *);

void SpriteList_Reset(SpriteList *list);
enum CellAnimType SpriteResourcesHeader_GetCellType(const SpriteResourcesHeader *resourceData);
void Sprite_SetCellBank(const NNSG2dCellDataBank *cellBank, Sprite *sprite);
void Sprite_SetCellAnimBank(const NNSG2dCellAnimBankData *cellAnimBank, Sprite *sprite);
void Sprite_SetMultiCellBank(const NNSG2dMultiCellDataBank *multiCellBank, Sprite *sprite);
static void Sprite_SetMultiCellAnimBank(const NNSG2dMultiCellAnimBankData *multiCellAnimBank, Sprite *sprite);
void Sprite_CreateCellAnim(Sprite *sprite, enum HeapID heapID);
void Sprite_CreateVRamCellAnim(const SpriteResourcesHeader *resourceData, Sprite *sprite, enum HeapID heapID);
void Sprite_CreateMultiCellAnim(Sprite *sprite, enum HeapID heapID);
BOOL SpriteList_InitSprite(const SpriteList *list,
    const SpriteResourcesHeader *resourceData,
    Sprite *sprite,
    enum HeapID heapID);
u32 GetPaletteIndexForProxy(const NNSG2dImagePaletteProxy *paletteProxy, u32 vramType);
void SpriteList_DrawSprite(const SpriteList *list, Sprite *sprite);
void SpriteList_DrawSprite_Stub(const SpriteList *list, Sprite *sprite);
void Sprite_UpdateAnimInternal(Sprite *list);
void Sprite_UpdateAnimInternal_Stub(Sprite *list);
void SpriteList_Insert(SpriteList *list, Sprite *sprite);
void SpriteList_Remove(Sprite *sprite);
void SpriteList_InitSprites(SpriteList *list);
Sprite *SpriteList_AllocSprite(SpriteList *list);
BOOL SpriteList_FreeSprite(SpriteList *list, Sprite *sprite);

SpriteList *SpriteList_New(const SpriteListParams *params);

BOOL SpriteList_Delete(SpriteList *list);

BOOL SpriteList_SetActive(SpriteList *list, u8 active);

BOOL SpriteList_DeleteAll(SpriteList *list);

void SpriteList_Update(const SpriteList *list);

void SpriteList_Reset(SpriteList *list);

void Sprite_Reset(Sprite *sprite);

Sprite *SpriteList_AddAffine(const AffineSpriteListTemplate *template);

Sprite *SpriteList_Add(const SpriteListTemplate *template);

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

u32 GetPaletteIndexForProxy(const NNSG2dImagePaletteProxy *paletteProxy, u32 vramType)
{
    u32 paletteSize;

    if (paletteProxy->bExtendedPlt) {
        paletteSize = 32 * 16;
    } else {
        if (paletteProxy->fmt == GX_TEXFMT_PLTT256) {
            paletteSize = 0;
        } else {
            paletteSize = 32;
        }
    }

    return paletteSize != 0
        ? NNS_G2dGetImagePaletteLocation(paletteProxy, vramType) / paletteSize
        : 0;
}

void SpriteList_DrawSprite(const SpriteList *list, Sprite *sprite)
{
    VecFx32 pos = sprite->position;

    NNS_G2dSetRendererImageProxy(list->renderer, &sprite->imageProxy, &sprite->paletteProxy);
    NNS_G2dBeginRendering(list->renderer);
    NNS_G2dPushMtx();

    NNS_G2dSetRndCoreAffineOverwriteMode(&list->renderer->rendererCore, sprite->affineOverwriteMode);

    if (sprite->affineOverwriteMode == NNS_G2D_RND_AFFINE_OVERWRITE_NONE) {
        NNS_G2dSetRndCoreFlipMode(
            &list->renderer->rendererCore,
            sprite->flip & NNS_G2D_RENDERERFLIP_H,
            sprite->flip & NNS_G2D_RENDERERFLIP_V);
    } else {
        NNS_G2dSetRndCoreFlipMode(&list->renderer->rendererCore, FALSE, FALSE);
    }

    NNS_G2dTranslate(pos.x, pos.y, pos.z);

    if (sprite->affineOverwriteMode != NNS_G2D_RND_AFFINE_OVERWRITE_NONE) {
        NNS_G2dTranslate(sprite->affineTranslation.x, sprite->affineTranslation.y, sprite->affineTranslation.z);
        NNS_G2dScale(sprite->affineScale.x, sprite->affineScale.y, sprite->affineScale.z);
        NNS_G2dRotZ(FX_SinIdx(sprite->affineZRotation), FX_CosIdx(sprite->affineZRotation));

        // affineTranslation only serves as a pivot point for rotation and scaling
        // so we undo this translation after applying these transformations.
        NNS_G2dTranslate(-sprite->affineTranslation.x, -sprite->affineTranslation.y, -sprite->affineTranslation.z);
    }

    // Set the overwrite parameters
    // We always want the actual overwrite flags to be equal to overwriteParam
    // so we set the flags that are not in overwriteParam to 0 with the second call
    NNS_G2dSetRendererOverwriteEnable(list->renderer, sprite->overwriteFlags);
    NNS_G2dSetRendererOverwriteDisable(list->renderer, ~sprite->overwriteFlags);

    NNS_G2dSetRendererOverwritePlttNo(list->renderer, sprite->explicitPalette);
    NNS_G2dSetRendererOverwritePlttNoOffset(list->renderer, sprite->explicitPaletteOffset);
    NNS_G2dSetRendererOverwriteMosaicFlag(list->renderer, sprite->explicitMosaic);
    NNS_G2dSetRendererOverwriteOBJMode(list->renderer, sprite->explicitOamMode);
    NNS_G2dSetRendererOverwritePriority(list->renderer, sprite->explicitPriority);

    if (sprite->type == CELL_ANIM_TYPE_CELL || sprite->type == CELL_ANIM_TYPE_VRAM_CELL) {
        CellAnimationData *cellAnim = (CellAnimationData *)&sprite->animData;
        NNS_G2dDrawCellAnimation(&cellAnim->anim);
    } else {
        MultiCellAnimationData *multiCellAnim = (MultiCellAnimationData *)&sprite->animData;
        NNS_G2dDrawMultiCellAnimation(&multiCellAnim->anim);
    }

    NNS_G2dPopMtx();
    NNS_G2dEndRendering();
}

void SpriteList_DrawSprite_Stub(const SpriteList *list, Sprite *sprite)
{
    return;
}

void Sprite_UpdateAnimInternal(Sprite *sprite)
{
    Sprite_UpdateAnim(sprite, sprite->animSpeed);
}

void Sprite_UpdateAnimInternal_Stub(Sprite *sprite)
{
    return;
}

void SpriteList_Insert(SpriteList *list, Sprite *sprite)
{
    // If the list is empty, insert the sprite as the only sprite
    if (list->sentinelData.next == &list->sentinelData) {
        list->sentinelData.next = sprite;
        list->sentinelData.prev = sprite;
        sprite->prev = &list->sentinelData;
        sprite->next = &list->sentinelData;
        return;
    }

    // Check if the sprite should be inserted at the end of the list (lowest priority)
    if (list->sentinelData.prev->priority <= sprite->priority) {
        sprite->prev = list->sentinelData.prev;
        list->sentinelData.prev->next = sprite;
        sprite->next = &list->sentinelData;
        list->sentinelData.prev = sprite;
        return;
    }

    // Insert the sprite in the correct position according to its priority
    Sprite *cur = list->sentinelData.next;
    while (cur != &list->sentinelData) {
        if (cur->priority > sprite->priority) {
            cur->prev->next = sprite;
            sprite->prev = cur->prev;
            cur->prev = sprite;
            sprite->next = cur;
            break;
        }

        cur = cur->next;
    }
}

void SpriteList_Remove(Sprite *sprite)
{
    sprite->prev->next = sprite->next;
    sprite->next->prev = sprite->prev;
}

void SpriteList_InitSprites(SpriteList *list)
{
    for (int i = 0; i < list->capacity; i++) {
        Sprite_Reset(&list->sprites[i]);
        list->freeSprites[i] = list->sprites + i;
    }

    list->freeSpriteHead = 0;
}

Sprite *SpriteList_AllocSprite(SpriteList *list)
{
    if (list->freeSpriteHead >= list->capacity) {
        return NULL;
    }

    Sprite *sprite = list->freeSprites[list->freeSpriteHead];
    list->freeSpriteHead++;

    return sprite;
}

BOOL SpriteList_FreeSprite(SpriteList *list, Sprite *sprite)
{
    if (list->freeSpriteHead <= 0) {
        return FALSE;
    }

    Sprite_Reset(sprite);

    list->freeSpriteHead--;
    list->freeSprites[list->freeSpriteHead] = sprite;

    return TRUE;
}
