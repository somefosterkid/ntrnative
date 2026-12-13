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

static int ReadScript_WordIndex(u32 *scriptPtr, u8 index, u8 one);
static int ReadScript_WordIndexZero(u32 *scriptPtr, u8 one);
static int ReadScript_Word(u32 *scriptPtr);
void ReadScript_TransformFunc(PokemonAnim *monAnim, int funcType);
static void Task_RunPokemonAnim(SysTask *task, void *monAnim);
static void RunPokemonAnimScript(PokemonAnim *monAnim);
static void PokemonAnimCmd_End(PokemonAnim *monAnim);
static void PokemonAnimCmd_WaitFrame(PokemonAnim *monAnim);
static void PokemonAnimCmd_SetOriginalPosition(PokemonAnim *monAnim);
static void PokemonAnimCmd_SetVarIf(PokemonAnim *monAnim);
static void PokemonAnimCmd_SetVar(PokemonAnim *monAnim);
static void PokemonAnimCmd_CopyVar(PokemonAnim *monAnim);
static void PokemonAnimCmd_Add(PokemonAnim *monAnim);
static void PokemonAnimCmd_Multiply(PokemonAnim *monAnim);
static void PokemonAnimCmd_Subtract(PokemonAnim *monAnim);
static void PokemonAnimCmd_Divide(PokemonAnim *monAnim);
static void PokemonAnimCmd_Modulo(PokemonAnim *monAnim);
static void PokemonAnimCmd_Loop(PokemonAnim *monAnim);
static void PokemonAnimCmd_LoopEnd(PokemonAnim *monAnim);
static void PokemonAnimCmd_SetSpriteAttribute(PokemonAnim *monAnim);
static void PokemonAnimCmd_AddSpriteAttribute(PokemonAnim *monAnim);
static void PokemonAnimCmd_UpdateSpriteAttribute(PokemonAnim *monAnim);
static void PokemonAnimCmd_Sin(PokemonAnim *monAnim);
static void PokemonAnimCmd_Cos(PokemonAnim *monAnim);
static void PokemonAnimCmd_SetTranslation(PokemonAnim *monAnim);
static void PokemonAnimCmd_AddTranslation(PokemonAnim *monAnim);
static void PokemonAnimCmd_UpdateAttribute(PokemonAnim *monAnim);
static void PokemonAnimCmd_ApplyTranslation(PokemonAnim *monAnim);
static void PokemonAnimCmd_ApplyScaleAndRotation(PokemonAnim *monAnim);
static void PokemonAnimCmd_SetOffset(PokemonAnim *monAnim);
static void PokemonAnimCmd_SetStartDelay(PokemonAnim *monAnim);
static void PokemonAnimCmd_Fade(PokemonAnim *monAnim);
static void PokemonAnimCmd_WaitFade(PokemonAnim *monAnim);
static void PokemonAnimCmd_WaitTransform(PokemonAnim *monAnim);
static void PokemonAnimCmd_SetYNormalization(PokemonAnim *monAnim);
static void PokemonAnimCmd_Transform_Curve(PokemonAnim *monAnim);
static void PokemonAnimCmd_Transform_CurveEven(PokemonAnim *monAnim);
static void PokemonAnimCmd_Transform_Linear(PokemonAnim *monAnim);
static void PokemonAnimCmd_Transform_LinearEven(PokemonAnim *monAnim);
static void PokemonAnimCmd_Transform_LinearBounded(PokemonAnim *monAnim);
static void TransformFunc_Curve(TransformData *transform, PokemonAnim *monAnim);
static void TransformFunc_CurveEven(TransformData *transform, PokemonAnim *monAnim);
static void TransformFunc_Linear(TransformData *transform, PokemonAnim *monAnim);
static void TransformFunc_LinearEven(TransformData *transform, PokemonAnim *monAnim);
static void TransformFunc_LinearBounded(TransformData *transform, PokemonAnim *monAnim);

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

void ReadScript_TransformFunc(PokemonAnim *monAnim, int funcType)
{
    TransformData *transform = TransformFuncData_New(monAnim, funcType);

    ReadScript_U8(monAnim, &transform->calcType);
    ReadScript_U8(monAnim, &transform->startDelay);

    for (u8 i = 0; i < sTransformFuncToParams[funcType].paramCount; i++) {
        ReadScript_Int(monAnim, &transform->vars[i]);
    }

    int index = sTransformFuncToParams[funcType].transformTypeIndex;
    SetTransformFuncPtrs(transform->vars[index], transform, monAnim);

    if (transform->startDelay == 0) {
        transform->func(transform, monAnim);
    } else {
        transform->startDelay--;
    }
}

void TransformFunc_Curve(TransformData *transform, PokemonAnim *monAnim);

void TransformFunc_CurveEven(TransformData *transform, PokemonAnim *monAnim);

void TransformFunc_Linear(TransformData *transform, PokemonAnim *monAnim);

void TransformFunc_LinearEven(TransformData *transform, PokemonAnim *monAnim);

void TransformFunc_LinearBounded(TransformData *transform, PokemonAnim *monAnim);
