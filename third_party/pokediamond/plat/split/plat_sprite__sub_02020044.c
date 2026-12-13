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

void Sprite_SetPosition(Sprite *sprite, const VecFx32 *position)
{
    sprite->position = *position;
}

void Sprite_SetAffineTranslation(Sprite *sprite, const VecFx32 *translation)
{
    sprite->affineTranslation = *translation;
}

void Sprite_SetAffineScale(Sprite *sprite, const VecFx32 *scale)
{
    sprite->affineScale = *scale;
}

void Sprite_SetAffineScaleEx(Sprite *sprite, const VecFx32 *scale, enum AffineOverwriteMode mode)
{
    Sprite_SetAffineScale(sprite, scale);
    Sprite_SetAffineOverwriteMode(sprite, mode);
}

void Sprite_SetAffineZRotation(Sprite *sprite, u16 angle)
{
    sprite->affineZRotation = angle;
}

void Sprite_SetAffineZRotationEx(Sprite *sprite, u16 angle, enum AffineOverwriteMode mode)
{
    Sprite_SetAffineZRotation(sprite, angle);
    Sprite_SetAffineOverwriteMode(sprite, mode);
}

void Sprite_SetDrawFlag(Sprite *sprite, BOOL draw)
{
    GF_ASSERT(sprite);
    GF_ASSERT(draw < 2); // This value is used as an index into an array of size 2 inside SpriteList_Update

    sprite->draw = draw;
}

void Sprite_SetAnimateFlag(Sprite *sprite, BOOL animate)
{
    GF_ASSERT(sprite);
    GF_ASSERT(animate < 2); // This value is used as an index into an array of size 2 inside SpriteList_Update

    sprite->animate = animate;
}

void Sprite_SetAnimSpeed(Sprite *sprite, fx32 speed)
{
    GF_ASSERT(sprite);
    sprite->animSpeed = speed;
}

void Sprite_SetAffineOverwriteMode(Sprite *sprite, enum AffineOverwriteMode mode)
{
    GF_ASSERT(sprite);
    sprite->affineOverwriteMode = mode;
}

void Sprite_SetFlipMode(Sprite *sprite, u32 mode)
{
    GF_ASSERT(sprite);
    sprite->flip = mode;
    sprite->affineOverwriteMode = NNS_G2D_RND_AFFINE_OVERWRITE_NONE;
}

const VecFx32 *Sprite_GetPosition(const Sprite *sprite)
{
    return &sprite->position;
}

const VecFx32 *Sprite_GetAffineScale(const Sprite *sprite)
{
    return &sprite->affineScale;
}

u16 Sprite_GetAffineZRotation(const Sprite *sprite)
{
    return sprite->affineZRotation;
}

BOOL Sprite_GetDrawFlag(const Sprite *sprite)
{
    return sprite->draw;
}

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
