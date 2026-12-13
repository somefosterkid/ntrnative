#include "sprite.h"

#include "global.h"

#include "math_util.h"
#include "system.h"

// Sprite::animationData holds the record of the sprite's SpriteAnimType (see SpriteAnimationStorage in sprite.h). On the DS
// it is raw u32 storage, reinterpreted per type.
#ifdef SDK_PORT
#define SPRITE_CELL_ANIM(sprite)          (&(sprite)->animationData.cell)
#define SPRITE_CELL_TRANSFER_ANIM(sprite) (&(sprite)->animationData.cellTransfer)
#define SPRITE_MULTI_ANIM(sprite)         (&(sprite)->animationData.multi)
#else
#define SPRITE_CELL_ANIM(sprite)          ((SpriteAnimationData *)(sprite)->animationData)
#define SPRITE_CELL_TRANSFER_ANIM(sprite) ((SpriteAnimationDataWithTransfer *)(sprite)->animationData)
#define SPRITE_MULTI_ANIM(sprite)         ((SpriteMultiAnimationData *)(sprite)->animationData)
#endif

static void SpriteList_Init(SpriteList *spriteList);
static void Sprite_Init(Sprite *sprite);
static u32 Sprite_GetExAttrByAnimSeqAndFrame(const Sprite *sprite, u32 seq, u32 frame);
static BOOL SpriteList_LoadCellAndAnimForSprite(SpriteList *spriteList, const SpriteResourcesHeader *resHdr, Sprite *sprite, enum HeapID heapID);
static SpriteAnimType SpriteResourcesHeader_GetSpriteAnimType(const SpriteResourcesHeader *resHdr);
static void Sprite_SetCellBankPtr(const NNSG2dCellDataBank *cellData, Sprite *sprite);
static void Sprite_SetAnimBankPtr(const NNSG2dCellAnimBankData *cellAnim, Sprite *sprite);
static void Sprite_SetMultiCellBankPtr(const NNSG2dMultiCellDataBank *mcelData, Sprite *sprite);
static void Sprite_SetMultiAnimBankPtr(const NNSG2dMultiCellAnimBankData *mcelAnim, Sprite *sprite);
static void Sprite_InitCellAnimation(Sprite *sprite, enum HeapID heapID);
static void Sprite_InitCellAnimationWithTransfer(const SpriteResourcesHeader *resHdr, Sprite *sprite, enum HeapID heapID);
static void Sprite_InitMultiCellAnimation(Sprite *sprite, enum HeapID heapID);
static u32 Sprite_GetPaletteVramOffset(NNSG2dImagePaletteProxy *proxy, NNS_G2D_VRAM_TYPE vramType);
static void SpriteList_DrawSprite_Active(SpriteList *spriteList, Sprite *sprite);
static void SpriteList_DrawSprite_Inactive(SpriteList *spriteList, Sprite *sprite);
static void Sprite_AnimFunc_Active(Sprite *sprite);
static void Sprite_AnimFunc_Inactive(Sprite *sprite);
static void SpriteList_InsertSprite(SpriteList *spriteList, Sprite *sprite);
static void Sprite_EjectFromList(Sprite *sprite);
static void SpriteList_InitStack(SpriteList *spriteList);
static Sprite *SpriteList_AllocSpriteFromStack(SpriteList *spriteList);
static BOOL SpriteList_FreeSpriteToStack(SpriteList *spriteList, Sprite *sprite);

extern void (*const sRenderFuncs[2])(SpriteList *spriteList, Sprite *sprite);

extern void (*const sAnimFuncs[2])(Sprite *sprite);

SpriteList *SpriteList_Create(SpriteListParam *param);

BOOL SpriteList_Delete(SpriteList *spriteList);

BOOL SpriteList_DeleteAllSprites(SpriteList *spriteList);

void SpriteList_RenderAndAnimateSprites(SpriteList *spriteList) {
    GF_ASSERT(spriteList != NULL);

    if (!spriteList->flag) {
        return;
    }

    Sprite *sprite = spriteList->dummy.next;
    while (sprite != &spriteList->dummy) {
        sRenderFuncs[sprite->drawFlag](spriteList, sprite);
        sAnimFuncs[sprite->animActive](sprite);
        sprite = sprite->next;
    }
}

void SpriteList_Init(SpriteList *spriteList);

void Sprite_Init(Sprite *sprite);

Sprite *Sprite_CreateAffine(const SpriteTemplate *template);

Sprite *Sprite_Create(const SimpleSpriteTemplate *simpleTemplate);

void Sprite_Delete(Sprite *sprite);

void Sprite_SetMatrix(Sprite *sprite, VecFx32 *vec);

void Sprite_SetAffineMatrix(Sprite *sprite, VecFx32 *vec);

void Sprite_SetAffineScale(Sprite *sprite, VecFx32 *vec);

void Sprite_SetScaleAndAffineType(Sprite *sprite, VecFx32 *vec, u8 affine);

void Sprite_SetAffineZRotation(Sprite *sprite, u32 rotation);

void Sprite_SetRotationAndAffineType(Sprite *sprite, u32 rotation, u8 affine);

void Sprite_SetDrawFlag(Sprite *sprite, BOOL flag);

void Sprite_SetAnimActiveFlag(Sprite *sprite, BOOL flag);

void Sprite_SetAnimSpeed(Sprite *sprite, fx32 frame);

void Sprite_SetAffineOverwriteMode(Sprite *sprite, u8 affine);

void Sprite_SetFlipMode(Sprite *sprite, BOOL flip);

VecFx32 *Sprite_GetMatrixPtr(Sprite *sprite);

VecFx32 *Sprite_GetScalePtr(Sprite *sprite);

u16 Sprite_GetRotation(Sprite *sprite);

BOOL Sprite_GetDrawFlag(Sprite *sprite);

BOOL Sprite_GetAnimActiveFlag(Sprite *sprite);

u32 Sprite_GetNumAnimSeqs(Sprite *sprite);

void Sprite_SetAnimCtrlSeq(Sprite *sprite, int seq);

void Sprite_TryChangeAnimSeq(Sprite *sprite, int seq);

void Sprite_ResetAnimCtrlState(Sprite *sprite);

u16 Sprite_GetAnimationNumber(Sprite *sprite);

void Sprite_UpdateAnim(Sprite *sprite, fx32 frames);

void Sprite_SetAnimationFrame(Sprite *sprite, u16 frameIndex);

u16 Sprite_GetAnimationFrame(Sprite *sprite);

void Sprite_SetPriority(Sprite *sprite, u8 priority);

u8 Sprite_GetPriority(Sprite *sprite);

void Sprite_SetPaletteOverride(Sprite *sprite, int index);

void Sprite_SetPalIndexRespectVramOffset(Sprite *sprite, int index);

int Sprite_GetPalIndex(Sprite *sprite);

void Sprite_SetPalOffset(Sprite *sprite, u32 offset);

void Sprite_SetPalOffsetRespectVramOffset(Sprite *sprite, u8 offset);

u8 Sprite_GetPalOffset(Sprite *sprite);

void Sprite_SetDrawPriority(Sprite *sprite, u32 priority);

u32 Sprite_GetDrawPriority(Sprite *sprite);

void Sprite_SetImageProxy(Sprite *sprite, NNSG2dImageProxy *proxy);

NNSG2dImageProxy *Sprite_GetImageProxy(Sprite *sprite);

void Sprite_SetPaletteProxy(Sprite *sprite, NNSG2dImagePaletteProxy *proxy);

NNSG2dImagePaletteProxy *Sprite_GetPaletteProxy(Sprite *sprite);

void Sprite_SetMosaic(Sprite *sprite, BOOL mosaic);

NNS_G2D_VRAM_TYPE Sprite_GetVramType(Sprite *sprite);

int Sprite_IsAnimated(Sprite *sprite);

void Sprite_SetOamMode(Sprite *sprite, GXOamMode mode);

GXOamMode Sprite_GetOamMode(Sprite *sprite);

void ClearMainOAM(enum HeapID heapID);

void ClearSubOAM(enum HeapID heapID);

u32 Sprite_GetExAttrByAnimSeqAndFrame(const Sprite *sprite, u32 seq, u32 frame);

u32 Sprite_GetCurrentAnimFrameExAttr(Sprite *sprite);

NNSG2dCellAnimation *Sprite_GetCellAnim(Sprite *sprite);

BOOL SpriteList_LoadCellAndAnimForSprite(SpriteList *spriteList, const SpriteResourcesHeader *resHdr, Sprite *sprite, enum HeapID heapID);

SpriteAnimType SpriteResourcesHeader_GetSpriteAnimType(const SpriteResourcesHeader *resHdr);

void Sprite_SetCellBankPtr(const NNSG2dCellDataBank *cellData, Sprite *sprite);

void Sprite_SetAnimBankPtr(const NNSG2dCellAnimBankData *cellAnim, Sprite *sprite);

void Sprite_SetMultiCellBankPtr(const NNSG2dMultiCellDataBank *mcelData, Sprite *sprite);

void Sprite_SetMultiAnimBankPtr(const NNSG2dMultiCellAnimBankData *mcelAnim, Sprite *sprite);

void Sprite_InitCellAnimation(Sprite *sprite, enum HeapID heapID);

void Sprite_InitCellAnimationWithTransfer(const SpriteResourcesHeader *resHdr, Sprite *sprite, enum HeapID heapID);

void Sprite_InitMultiCellAnimation(Sprite *sprite, enum HeapID heapID);

u32 Sprite_GetPaletteVramOffset(NNSG2dImagePaletteProxy *proxy, NNS_G2D_VRAM_TYPE vramType);

void SpriteList_DrawSprite_Active(SpriteList *spriteList, Sprite *sprite);

void SpriteList_DrawSprite_Inactive(SpriteList *spriteList, Sprite *sprite);

void Sprite_AnimFunc_Active(Sprite *sprite);

void Sprite_AnimFunc_Inactive(Sprite *sprite);

void SpriteList_InsertSprite(SpriteList *spriteList, Sprite *sprite);

void Sprite_EjectFromList(Sprite *sprite);

void SpriteList_InitStack(SpriteList *spriteList);

Sprite *SpriteList_AllocSpriteFromStack(SpriteList *spriteList);

BOOL SpriteList_FreeSpriteToStack(SpriteList *spriteList, Sprite *sprite);
