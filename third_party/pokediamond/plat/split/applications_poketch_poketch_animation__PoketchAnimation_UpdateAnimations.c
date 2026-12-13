#include "applications/poketch/poketch_animation.h"

#include <nitro.h>
#include <string.h>

#include "graphics.h"
#include "heap.h"

struct PoketchAnimation_AnimatedSpriteData {
    const NNSG2dCellDataBank *cell;
    const NNSG2dAnimBankData *anim;
    NNSG2dCellAnimation spriteAnimation;

    struct PoketchAnimation_AnimatedSpriteData *previousAnimatedSprite;
    struct PoketchAnimation_AnimatedSpriteData *nextAnimatedSprite;

    NNSG2dFVec2 position;
    MtxFx22 *affineTransformationPtr;
    MtxFx22 affineTransformation;
    union {
        struct {
            u16 priority;
            u16 oamPriority;
        };
        u32 combinedPriority;
    };
    u16 cParam;
    u8 isHidden;
    u8 hasAffineTransform;
    u16 charNo;
    u8 flipH;
    u8 flipV;
    u16 rotZ;
    u8 mosaic;
};

struct PoketchAnimation_AnimationManager {
    NNSG2dOamManagerInstance *oamMan;
    PoketchAnimation_AnimatedSpriteData **animatedSpritePtrArray;
    PoketchAnimation_AnimatedSpriteData *lastAnimatedSprite;
    PoketchAnimation_AnimatedSpriteData *animatedSpritePool;
    u16 numSlots;
    u16 nextUnusedSlotIdx;
    GXOamAttr *oam;
    enum HeapID heapID;
};

void ov20_0225403C(PoketchAnimation_AnimatedSpriteData **animatedSpritePtrArray, PoketchAnimation_AnimatedSpriteData *animatedSpritePool, u32 numSlots);
void PoketchAnimation_UnlinkAnimatedSprite(PoketchAnimation_AnimatedSpriteData *animatedSprite);
PoketchAnimation_AnimatedSpriteData *PoketchAnimation_GetNextUnusedAnimSlot(PoketchAnimation_AnimationManager *param0);
void PoketchAnimation_MarkAnimatedSpriteUnused(PoketchAnimation_AnimationManager *animMan, PoketchAnimation_AnimatedSpriteData *animatedSprite);
void ov20_022540A4(PoketchAnimation_AnimationManager *animMan, PoketchAnimation_AnimatedSpriteData *animatedSprite);
void ov20_022540FC(PoketchAnimation_AnimationManager *animMan, PoketchAnimation_AnimatedSpriteData *animatedSprite);

PoketchAnimation_AnimationManager *PoketchAnimation_SetupAnimationManager(NNSG2dOamManagerInstance *oamMan, u32 heapID);

void PoketchAnimation_FreeAnimationManager(PoketchAnimation_AnimationManager *animMan);

void PoketchAnimation_UpdateAnimations(PoketchAnimation_AnimationManager *animMan)
{
    if (animMan->nextUnusedSlotIdx) {
        PoketchAnimation_AnimatedSpriteData *animatedSprite = animMan->lastAnimatedSprite;
        GXOamAttr *oam = animMan->oam;
        s32 numSlots = animMan->numSlots;
        u32 numSlotsUsed;

        while (animatedSprite != NULL) {
            NNS_G2dTickCellAnimation(&animatedSprite->spriteAnimation, FX32_ONE * 2); // Advance cell animation time

            if (animatedSprite->isHidden == FALSE) {
                const NNSG2dSRTControl *srtCtrl = &(animatedSprite->spriteAnimation.srtCtrl);
                NNSG2dFVec2 position;

                position.x = animatedSprite->position.x + (fx32)(srtCtrl->srtData.trans.x << FX32_SHIFT);
                position.y = animatedSprite->position.y + (fx32)(srtCtrl->srtData.trans.y << FX32_SHIFT);

                if (animatedSprite->hasAffineTransform == FALSE) {
                    numSlotsUsed = NNS_G2dMakeCellToOams(oam, numSlots, NNS_G2dGetCellAnimationCurrentCell(&animatedSprite->spriteAnimation), NULL, &(position), 0, FALSE);
                } else {
                    u16 affineIdx;

                    MTX_Identity22(animatedSprite->affineTransformationPtr); // Create 2x2 identity matrix

                    // Apply rotation
                    if (srtCtrl->srtData.SRT_EnableFlag & NNS_G2D_AFFINEENABLE_ROTATE) {
                        u16 rotZ = srtCtrl->srtData.rotZ + animatedSprite->rotZ;
                        MTX_Rot22(animatedSprite->affineTransformationPtr, FX_SinIdx(rotZ), FX_CosIdx(rotZ));
                    } else if (animatedSprite->rotZ) {
                        MTX_Rot22(animatedSprite->affineTransformationPtr, FX_SinIdx(animatedSprite->rotZ), FX_CosIdx(animatedSprite->rotZ));
                    }

                    // Apply scale
                    if (srtCtrl->srtData.SRT_EnableFlag & NNS_G2D_AFFINEENABLE_SCALE) {
                        MTX_ScaleApply22(animatedSprite->affineTransformationPtr, animatedSprite->affineTransformationPtr, FX_Inv(srtCtrl->srtData.scale.x), FX_Inv(srtCtrl->srtData.scale.y));
                    }

                    affineIdx = NNS_G2dEntryOamManagerAffine(animMan->oamMan, animatedSprite->affineTransformationPtr);
                    numSlotsUsed = NNS_G2dMakeCellToOams(oam, numSlots, NNS_G2dGetCellAnimationCurrentCell(&animatedSprite->spriteAnimation), animatedSprite->affineTransformationPtr, &(position), affineIdx, TRUE);
                }

                numSlots -= numSlotsUsed;

                while (numSlotsUsed--) {
                    oam->priority = animatedSprite->oamPriority;
                    oam->cParam += animatedSprite->cParam;
                    oam->charNo += animatedSprite->charNo;
                    oam->flipH ^= animatedSprite->flipH;
                    oam->flipV ^= animatedSprite->flipV;
                    oam->mosaic ^= animatedSprite->mosaic;
                    oam++;
                }
            }

            animatedSprite = animatedSprite->previousAnimatedSprite;
        }

        if (oam > animMan->oam) {
            NNS_G2dEntryOamManagerOam(animMan->oamMan, animMan->oam, oam - animMan->oam);
        }
    }
}

PoketchAnimation_AnimatedSpriteData *PoketchAnimation_SetupNewAnimatedSprite(PoketchAnimation_AnimationManager *animMan, const PoketchAnimation_AnimationData *animData, const PoketchAnimation_SpriteData *spriteData)
{
    PoketchAnimation_AnimatedSpriteData *animatedSprite = PoketchAnimation_GetNextUnusedAnimSlot(animMan);

    if (animatedSprite != NULL) {
        animatedSprite->oamPriority = animData->oamPriority;
        animatedSprite->priority = animData->priority;

        ov20_022540A4(animMan, animatedSprite);

        animatedSprite->cell = spriteData->cell;
        animatedSprite->anim = spriteData->anim;

        NNS_G2dInitCellAnimation(&(animatedSprite->spriteAnimation), NNS_G2dGetAnimSequenceByIdx(animatedSprite->anim, animData->animIdx), animatedSprite->cell);

        animatedSprite->position = animData->translation;
        animatedSprite->cParam = 0;
        animatedSprite->charNo = 0;
        animatedSprite->flipH = ((animData->flip & NNS_G2D_RENDERERFLIP_H) != NNS_G2D_RENDERERFLIP_NONE);
        animatedSprite->flipV = ((animData->flip & NNS_G2D_RENDERERFLIP_V) != NNS_G2D_RENDERERFLIP_NONE);
        animatedSprite->mosaic = FALSE;
        animatedSprite->rotZ = 0;
        animatedSprite->affineTransformationPtr = &(animatedSprite->affineTransformation);
        animatedSprite->hasAffineTransform = animData->hasAffineTransform;
        animatedSprite->isHidden = FALSE;
    }

    return animatedSprite;
}

void PoketchAnimation_RemoveAnimatedSprite(PoketchAnimation_AnimationManager *animMan, PoketchAnimation_AnimatedSpriteData *animatedSprite);

void PoketchAnimation_UpdateAnimationIdx(PoketchAnimation_AnimatedSpriteData *animatedSprite, u32 animIdx);

BOOL ov20_02253F44(PoketchAnimation_AnimatedSpriteData *animatedSprite);

void PoketchAnimation_TranslateSprite(PoketchAnimation_AnimatedSpriteData *animatedSprite, fx32 x, fx32 y);

void ov20_02253F64(PoketchAnimation_AnimatedSpriteData *animatedSprite, fx32 x, fx32 y);

void PoketchAnimation_GetSpritePosition(const PoketchAnimation_AnimatedSpriteData *animatedSprite, fx32 *x, fx32 *y);

void ov20_02253F78(PoketchAnimation_AnimatedSpriteData *animatedSprite, BOOL isHidden);

void ov20_02253F80(PoketchAnimation_AnimationManager *animMan, PoketchAnimation_AnimatedSpriteData *animatedSprite, u32 priority);

void ov20_02253F9C(PoketchAnimation_AnimatedSpriteData *animatedSprite, u32 value);

void PoketchAnimation_SetSpriteCharNo(PoketchAnimation_AnimatedSpriteData *animatedSprite, u32 value);

void PoketchAnimation_SetMosaic(PoketchAnimation_AnimatedSpriteData *animatedSprite, BOOL isMosaic);

void PoketchAnimation_SetSpriteRotation(PoketchAnimation_AnimatedSpriteData *animatedSprite, u16 rotation);

BOOL PoketchAnimation_LoadSpriteFromNARC(PoketchAnimation_SpriteData *spriteData, enum NarcID narcID, u32 spriteID, u32 animID, enum HeapID heapID);

void PoketchAnimation_FreeSpriteData(PoketchAnimation_SpriteData *spriteData);

void ov20_0225403C(PoketchAnimation_AnimatedSpriteData **animatedSpritePtrArray, PoketchAnimation_AnimatedSpriteData *animatedSpritePool, u32 numSlots);

void PoketchAnimation_UnlinkAnimatedSprite(PoketchAnimation_AnimatedSpriteData *animatedSprite);

PoketchAnimation_AnimatedSpriteData *PoketchAnimation_GetNextUnusedAnimSlot(PoketchAnimation_AnimationManager *animMan);

void PoketchAnimation_MarkAnimatedSpriteUnused(PoketchAnimation_AnimationManager *animMan, PoketchAnimation_AnimatedSpriteData *animatedSprite);

void ov20_022540A4(PoketchAnimation_AnimationManager *animMan, PoketchAnimation_AnimatedSpriteData *animatedSprite);

void ov20_022540FC(PoketchAnimation_AnimationManager *animMan, PoketchAnimation_AnimatedSpriteData *animatedSprite);
