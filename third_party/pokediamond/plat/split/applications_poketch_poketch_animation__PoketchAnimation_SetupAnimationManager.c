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

PoketchAnimation_AnimationManager *PoketchAnimation_SetupAnimationManager(NNSG2dOamManagerInstance *oamMan, u32 heapID)
{
    PoketchAnimation_AnimationManager *animMan;
    BOOL success = FALSE;

    do {
        animMan = Heap_Alloc(heapID, sizeof(PoketchAnimation_AnimationManager));

        if (animMan == NULL) {
            break;
        }

        animMan->oam = NULL;
        animMan->animatedSpritePool = NULL;
        animMan->animatedSpritePtrArray = NULL;
        animMan->oamMan = oamMan;
        animMan->heapID = heapID;
        animMan->numSlots = NNS_G2dGetOamManagerOamCapacity(oamMan);
        animMan->oam = Heap_Alloc(heapID, sizeof(GXOamAttr) * animMan->numSlots);

        if (animMan->oam == NULL) {
            break;
        }

        animMan->animatedSpritePool = Heap_Alloc(heapID, sizeof(PoketchAnimation_AnimatedSpriteData) * animMan->numSlots);

        if (animMan->animatedSpritePool == NULL) {
            break;
        }

        animMan->animatedSpritePtrArray = Heap_Alloc(heapID, sizeof(PoketchAnimation_AnimatedSpriteData *) * animMan->numSlots);

        if (animMan->animatedSpritePtrArray == NULL) {
            break;
        }

        ov20_0225403C(animMan->animatedSpritePtrArray, animMan->animatedSpritePool, animMan->numSlots);

        animMan->nextUnusedSlotIdx = 0;
        animMan->lastAnimatedSprite = NULL;

        success = TRUE;
    } while (FALSE);

    if (success == FALSE) {
        if (animMan != NULL) {
            if (animMan->oam != NULL) {
                Heap_FreeExplicit(heapID, animMan->oam);
            }

            if (animMan->animatedSpritePool != NULL) {
                Heap_FreeExplicit(heapID, animMan->animatedSpritePool);
            }

            if (animMan->animatedSpritePtrArray != NULL) {
                Heap_FreeExplicit(heapID, animMan->animatedSpritePtrArray);
            }

            Heap_FreeExplicit(heapID, animMan);
        }

        return NULL;
    }

    return animMan;
}

void PoketchAnimation_FreeAnimationManager(PoketchAnimation_AnimationManager *animMan);

void PoketchAnimation_UpdateAnimations(PoketchAnimation_AnimationManager *animMan);

PoketchAnimation_AnimatedSpriteData *PoketchAnimation_SetupNewAnimatedSprite(PoketchAnimation_AnimationManager *animMan, const PoketchAnimation_AnimationData *animData, const PoketchAnimation_SpriteData *spriteData);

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
