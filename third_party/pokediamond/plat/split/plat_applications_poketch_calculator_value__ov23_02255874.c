#include "applications/poketch/calculator/value.h"

#include "constants/heap.h"

#include "heap.h"

extern const u64 powersOfTen[11];

u32 GetLengthLeftOfDecimal(const CalculatorValue *value);
u32 GetLength(const CalculatorValue *value);
void Simplify(CalculatorValue *value);
void AlignDecimalPoints(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result1, CalculatorValue *result2);
BOOL IsEqual(const CalculatorValue *value1, const CalculatorValue *value2);

BOOL CalculatorValue_New(CalculatorValue **dest, u32 maxDigits);

void CalculatorValue_Free(CalculatorValue *value);

void CalculatorValue_Clear(CalculatorValue *value);

void CalculatorValue_CopyPointer(CalculatorValue *dest, const CalculatorValue *src);

void CalculatorValue_Add(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result);

void CalculatorValue_Subtract(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result);

void CalculatorValue_Multiply(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result);

void CalculatorValue_Divide(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result);

BOOL CalculatorValue_AppendDigit(CalculatorValue *value, u32 newDigit);

BOOL CalculatorValue_AppendDecimalDigit(CalculatorValue *value, u32 newDigit);

BOOL IsEqual(const CalculatorValue *value, const CalculatorValue *value2)
{
    if (value->significand != value2->significand) {
        return FALSE;
    }

    if (value->decimalPlaces != value2->decimalPlaces) {
        return FALSE;
    }

    if (value->isNegative != value2->isNegative) {
        if (value->significand != 0) {
            return FALSE;
        }
    }

    return TRUE;
}

BOOL CalculatorValue_CanBeDisplayed(const CalculatorValue *value, u32 maxDigits)
{
    u32 length;

    if (value->invalid) {
        return FALSE;
    }

    length = GetLengthLeftOfDecimal(value);

    if (value->decimalPlaces) {
        length += 1 + value->decimalPlaces;
    }

    if (length > maxDigits) {
        return FALSE;
    }

    return TRUE;
}

BOOL CalculatorValue_GetDisplaySymbols(const CalculatorValue *value, u16 *displaySymbols);

s64 CalculatorValue_GetSignedInt(const CalculatorValue *value);

u32 GetLengthLeftOfDecimal(const CalculatorValue *value);

u32 GetLength(const CalculatorValue *value);

void Simplify(CalculatorValue *value);

void AlignDecimalPoints(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result1, CalculatorValue *result2);
