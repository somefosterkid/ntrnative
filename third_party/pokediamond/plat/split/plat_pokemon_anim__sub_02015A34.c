#include "pokemon_anim.h"

#include <nitro.h>
#include <string.h>

#include "constants/graphics.h"
#include "generated/pokemon_anim_constants.h"

#include "heap.h"
#include "narc.h"
#include "pokemon_sprite.h"
#include "sys_task.h"

#define NUM_POKEMON_ANIMS         143
#define NUM_POKEMON_ANIM_COMMANDS 34

#define MAX_ANIM_SCRIPT_COMMANDS 256
#define MAX_ANIM_RADIANS         0x10000

typedef void (*PokemonAnimCmd)(PokemonAnim *);

typedef struct {
    TransformFunc func;
    int paramCount;
    int transformTypeIndex;
} TransformFuncParameters;

int ReadScript_WordIndex(u32 *scriptPtr, u8 index, u8 one);
int ReadScript_WordIndexZero(u32 *scriptPtr, u8 one);
int ReadScript_Word(u32 *scriptPtr);
void ReadScript_TransformFunc(PokemonAnim *monAnim, int funcType);
void Task_RunPokemonAnim(SysTask *task, void *monAnim);
void RunPokemonAnimScript(PokemonAnim *monAnim);
void PokemonAnimCmd_End(PokemonAnim *monAnim);
void PokemonAnimCmd_WaitFrame(PokemonAnim *monAnim);
void PokemonAnimCmd_SetOriginalPosition(PokemonAnim *monAnim);
void PokemonAnimCmd_SetVarIf(PokemonAnim *monAnim);
void PokemonAnimCmd_SetVar(PokemonAnim *monAnim);
void PokemonAnimCmd_CopyVar(PokemonAnim *monAnim);
void PokemonAnimCmd_Add(PokemonAnim *monAnim);
void PokemonAnimCmd_Multiply(PokemonAnim *monAnim);
void PokemonAnimCmd_Subtract(PokemonAnim *monAnim);
void PokemonAnimCmd_Divide(PokemonAnim *monAnim);
void PokemonAnimCmd_Modulo(PokemonAnim *monAnim);
void PokemonAnimCmd_Loop(PokemonAnim *monAnim);
void PokemonAnimCmd_LoopEnd(PokemonAnim *monAnim);
void PokemonAnimCmd_SetSpriteAttribute(PokemonAnim *monAnim);
void PokemonAnimCmd_AddSpriteAttribute(PokemonAnim *monAnim);
void PokemonAnimCmd_UpdateSpriteAttribute(PokemonAnim *monAnim);
void PokemonAnimCmd_Sin(PokemonAnim *monAnim);
void PokemonAnimCmd_Cos(PokemonAnim *monAnim);
void PokemonAnimCmd_SetTranslation(PokemonAnim *monAnim);
void PokemonAnimCmd_AddTranslation(PokemonAnim *monAnim);
void PokemonAnimCmd_UpdateAttribute(PokemonAnim *monAnim);
void PokemonAnimCmd_ApplyTranslation(PokemonAnim *monAnim);
void PokemonAnimCmd_ApplyScaleAndRotation(PokemonAnim *monAnim);
void PokemonAnimCmd_SetOffset(PokemonAnim *monAnim);
void PokemonAnimCmd_SetStartDelay(PokemonAnim *monAnim);
void PokemonAnimCmd_Fade(PokemonAnim *monAnim);
void PokemonAnimCmd_WaitFade(PokemonAnim *monAnim);
void PokemonAnimCmd_WaitTransform(PokemonAnim *monAnim);
void PokemonAnimCmd_SetYNormalization(PokemonAnim *monAnim);
void PokemonAnimCmd_Transform_Curve(PokemonAnim *monAnim);
void PokemonAnimCmd_Transform_CurveEven(PokemonAnim *monAnim);
void PokemonAnimCmd_Transform_Linear(PokemonAnim *monAnim);
void PokemonAnimCmd_Transform_LinearEven(PokemonAnim *monAnim);
void PokemonAnimCmd_Transform_LinearBounded(PokemonAnim *monAnim);
void TransformFunc_Curve(TransformData *transform, PokemonAnim *monAnim);
void TransformFunc_CurveEven(TransformData *transform, PokemonAnim *monAnim);
void TransformFunc_Linear(TransformData *transform, PokemonAnim *monAnim);
void TransformFunc_LinearEven(TransformData *transform, PokemonAnim *monAnim);
void TransformFunc_LinearBounded(TransformData *transform, PokemonAnim *monAnim);

extern const PokemonAnimCmd sPokemonAnimCmds[NUM_POKEMON_ANIM_COMMANDS];

extern const TransformFuncParameters sTransformFuncToParams[];

PokemonAnimManager *PokemonAnimManager_New(enum HeapID heapID, int animCount, u8 flipSprite);

void PokemonAnimManager_Free(PokemonAnimManager *monAnimMan);

void PokemonAnimManager_InitAnim(PokemonAnimManager *monAnimMan, PokemonSprite *monSprite, const PokemonAnimTemplate *animTemplate, u8 index);

BOOL PokemonAnimManager_HasAnimCompleted(PokemonAnimManager *monAnimMan, u8 index);

void PokemonAnimManager_DeleteAnim(PokemonAnimManager *monAnimMan, u8 index);

void Task_RunPokemonAnim(SysTask *task, void *monAnim);

void RunPokemonAnimScript(PokemonAnim *monAnim);

// The final parameter here is only ever invoked with a value of 1.
int ReadScript_WordIndex(u32 *scriptPtr, u8 index, u8 one);

int ReadScript_WordIndexZero(u32 *scriptPtr, u8 one);

int ReadScript_Word(u32 *scriptPtr);

TransformData *TransformFuncData_New(PokemonAnim *monAnim, u8 funcType);

void ReadScript_Int(PokemonAnim *monAnim, int *outInt);

void ReadScript_U8(PokemonAnim *monAnim, u8 *outU8);

void ReadScript_VarIndex(PokemonAnim *monAnim, u8 *outIndex);

void ReadScript_TwoVarIndexes(PokemonAnim *monAnim, u8 *outIndex1, u8 *outIndex2);

void ReadScript_VarAndIntOrVar(PokemonAnim *monAnim, u8 *outDestIndex, int *outOperand1, int *outOperand2);

void ReadScript_TwoIntOrVar(PokemonAnim *monAnim, u8 *outDestIndex, int *outOperand1, int *outOperand2);

void ReadScript_TrigOperands(PokemonAnim *monAnim, u8 *outDestIndex, int *outRadians, int *outAmplitude);

u8 CompareValues(int *value1, int *value2);

void ApplyYNormalization(PokemonAnim *monAnim);

void PokemonAnimCmd_End(PokemonAnim *monAnim);

void PokemonAnimCmd_WaitFrame(PokemonAnim *monAnim);

void PokemonAnimCmd_SetOriginalPosition(PokemonAnim *monAnim);

void PokemonAnimCmd_CopyVar(PokemonAnim *monAnim);

void PokemonAnimCmd_Add(PokemonAnim *monAnim);

void PokemonAnimCmd_Multiply(PokemonAnim *monAnim);

void PokemonAnimCmd_Subtract(PokemonAnim *monAnim);

void PokemonAnimCmd_Divide(PokemonAnim *monAnim);

void PokemonAnimCmd_Modulo(PokemonAnim *monAnim);

void PokemonAnimCmd_SetVarIf(PokemonAnim *monAnim);

void PokemonAnimCmd_SetVar(PokemonAnim *monAnim);

void PokemonAnimCmd_Loop(PokemonAnim *monAnim);

void PokemonAnimCmd_LoopEnd(PokemonAnim *monAnim);

void PokemonAnimCmd_SetSpriteAttribute(PokemonAnim *monAnim);

void PokemonAnimCmd_AddSpriteAttribute(PokemonAnim *monAnim);

void PokemonAnimCmd_UpdateSpriteAttribute(PokemonAnim *monAnim);

void PokemonAnimCmd_Sin(PokemonAnim *monAnim);

void PokemonAnimCmd_Cos(PokemonAnim *monAnim);

void PokemonAnimCmd_SetTranslation(PokemonAnim *monAnim);

void PokemonAnimCmd_AddTranslation(PokemonAnim *monAnim);

void PokemonAnimCmd_UpdateAttribute(PokemonAnim *monAnim);

void PokemonAnimCmd_ApplyTranslation(PokemonAnim *monAnim);

void PokemonAnimCmd_ApplyScaleAndRotation(PokemonAnim *monAnim);

void PokemonAnimCmd_SetOffset(PokemonAnim *monAnim);

void PokemonAnimCmd_SetStartDelay(PokemonAnim *monAnim);

void PokemonAnimCmd_Fade(PokemonAnim *monAnim);

void PokemonAnimCmd_WaitFade(PokemonAnim *monAnim);

void PokemonAnimCmd_WaitTransform(PokemonAnim *monAnim);

void PokemonAnimCmd_SetYNormalization(PokemonAnim *monAnim);

void PokemonAnimCmd_Transform_Curve(PokemonAnim *monAnim);

void PokemonAnimCmd_Transform_CurveEven(PokemonAnim *monAnim);

void PokemonAnimCmd_Transform_Linear(PokemonAnim *monAnim);

void PokemonAnimCmd_Transform_LinearEven(PokemonAnim *monAnim);

void PokemonAnimCmd_Transform_LinearBounded(PokemonAnim *monAnim);

void CalcNextTransformValue(u8 calcType, int *originalValue, int *currentValue, int *nextValue);

void SetTransformFuncPtrs(u8 transformType, TransformData *transform, PokemonAnim *monAnim);

void ReadScript_TransformFunc(PokemonAnim *monAnim, int funcType);

void TransformFunc_Curve(TransformData *transform, PokemonAnim *monAnim)
{
    int *vars = transform->vars;
    u16 radians = (vars[3] * (vars[6] + 1)) + vars[4];

    switch (vars[0]) {
    case TRANSFORM_CURVE_SIN:
        *transform->transformMemberPtr = FX_Whole(FX_SinIdx(radians) * vars[2]);
        break;
    case TRANSFORM_CURVE_COS:
        *transform->transformMemberPtr = FX_Whole(FX_CosIdx(radians) * vars[2]);
        break;
    case TRANSFORM_CURVE_NEGATIVE_SIN:
        *transform->transformMemberPtr = -FX_Whole(FX_SinIdx(radians) * vars[2]);
        break;
    case TRANSFORM_CURVE_NEGATIVE_COS:
        *transform->transformMemberPtr = -FX_Whole(FX_CosIdx(radians) * vars[2]);
        break;
    default:
        GF_ASSERT(FALSE);
    }

    CalcNextTransformValue(transform->calcType, &(transform->originalValue), transform->transformMemberPtr, transform->animMemberPtr);

    vars[6]++;

    if (vars[6] >= vars[5]) {
        transform->active = FALSE;
    }
}

void TransformFunc_CurveEven(TransformData *transform, PokemonAnim *monAnim)
{
    int *vars = transform->vars;
    u16 radians = ((vars[3] * (vars[6] + 1)) / vars[5]) + vars[4];

    switch (vars[0]) {
    case TRANSFORM_CURVE_SIN:
        *transform->transformMemberPtr = FX_Whole(FX_SinIdx(radians) * vars[2]);
        break;
    case TRANSFORM_CURVE_COS:
        *transform->transformMemberPtr = FX_Whole(FX_CosIdx(radians) * vars[2]);
        break;
    case TRANSFORM_CURVE_NEGATIVE_SIN:
        *transform->transformMemberPtr = -FX_Whole(FX_SinIdx(radians) * vars[2]);
        break;
    case TRANSFORM_CURVE_NEGATIVE_COS:
        *transform->transformMemberPtr = -FX_Whole(FX_CosIdx(radians) * vars[2]);
        break;
    default:
        GF_ASSERT(FALSE);
    }

    CalcNextTransformValue(transform->calcType, &(transform->originalValue), transform->transformMemberPtr, transform->animMemberPtr);

    vars[6]++;

    if (vars[6] >= vars[5]) {
        transform->active = FALSE;
    }
}

void TransformFunc_Linear(TransformData *transform, PokemonAnim *monAnim)
{
    int *vars = transform->vars;
    int distance = vars[1] + (vars[2] * vars[4]);

    *transform->transformMemberPtr += distance;

    CalcNextTransformValue(transform->calcType, &(transform->originalValue), transform->transformMemberPtr, transform->animMemberPtr);

    vars[4]++;

    if (vars[4] >= vars[3]) {
        transform->active = FALSE;
    }
}

void TransformFunc_LinearEven(TransformData *transform, PokemonAnim *monAnim)
{
    int *vars = transform->vars;
    int distance = ((vars[3] + 1) * vars[1]) / vars[2];

    *transform->transformMemberPtr = distance;

    CalcNextTransformValue(transform->calcType, &(transform->originalValue), transform->transformMemberPtr, transform->animMemberPtr);

    vars[3]++;

    if (vars[3] >= vars[2]) {
        transform->active = FALSE;
    }
}

void TransformFunc_LinearBounded(TransformData *transform, PokemonAnim *monAnim)
{
    int *vars = transform->vars;
    int distance = vars[1] + (vars[2] * vars[4]);

    *transform->transformMemberPtr += distance;

    if (transform->calcType == TRANSFORM_CALC_SET || transform->calcType == TRANSFORM_CALC_INCREMENT) {
        if (distance < 0) {
            if (*transform->transformMemberPtr <= vars[3]) {
                *transform->transformMemberPtr = vars[3];
                transform->active = FALSE;
            }
        } else {
            if (*transform->transformMemberPtr >= vars[3]) {
                *transform->transformMemberPtr = vars[3];
                transform->active = FALSE;
            }
        }
    } else if (transform->calcType == TRANSFORM_CALC_ADD) {
        int v2 = transform->originalValue + *transform->transformMemberPtr;

        if (distance < 0) {
            if (v2 <= vars[3]) {
                *transform->transformMemberPtr += (vars[3] - v2);
                transform->active = FALSE;
            }
        } else {
            if (v2 >= vars[3]) {
                *transform->transformMemberPtr -= (v2 - vars[3]);
                transform->active = FALSE;
            }
        }
    } else {
        GF_ASSERT(FALSE);
    }

    CalcNextTransformValue(transform->calcType, &(transform->originalValue), transform->transformMemberPtr, transform->animMemberPtr);

    vars[4]++;
}
