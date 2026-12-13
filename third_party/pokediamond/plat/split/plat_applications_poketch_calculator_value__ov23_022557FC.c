#include "applications/poketch/calculator/value.h"

#include "constants/heap.h"

#include "heap.h"

extern const u64 powersOfTen[11];

static u32 GetLengthLeftOfDecimal(const CalculatorValue *value);
u32 GetLength(const CalculatorValue *value);
static void Simplify(CalculatorValue *value);
static void AlignDecimalPoints(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result1, CalculatorValue *result2);
static BOOL IsEqual(const CalculatorValue *value1, const CalculatorValue *value2);

BOOL CalculatorValue_New(CalculatorValue **dest, u32 maxDigits);

void CalculatorValue_Free(CalculatorValue *value);

void CalculatorValue_Clear(CalculatorValue *value);

void CalculatorValue_CopyPointer(CalculatorValue *dest, const CalculatorValue *src);

void CalculatorValue_Add(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result);

void CalculatorValue_Subtract(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result);

void CalculatorValue_Multiply(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result);

void CalculatorValue_Divide(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result);

BOOL CalculatorValue_AppendDigit(CalculatorValue *value, u32 newDigit)
{
    if (GetLength(value) >= value->maxDigits) {
        return FALSE;
    }

    if (value->decimalPlaces == 0) {
        value->significand *= 10;
        value->significand += newDigit;
    }

    return TRUE;
}

BOOL CalculatorValue_AppendDecimalDigit(CalculatorValue *value, u32 newDigit);

BOOL IsEqual(const CalculatorValue *value, const CalculatorValue *value2);

BOOL CalculatorValue_CanBeDisplayed(const CalculatorValue *value, u32 maxDigits);

BOOL CalculatorValue_GetDisplaySymbols(const CalculatorValue *value, u16 *displaySymbols);

s64 CalculatorValue_GetSignedInt(const CalculatorValue *value);

u32 GetLengthLeftOfDecimal(const CalculatorValue *value);

u32 GetLength(const CalculatorValue *value);

void Simplify(CalculatorValue *value);

void AlignDecimalPoints(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result1, CalculatorValue *result2);
