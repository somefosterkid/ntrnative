#include "applications/poketch/calculator/value.h"

#include "constants/heap.h"

#include "heap.h"

extern const u64 powersOfTen[11];

u32 GetLengthLeftOfDecimal(const CalculatorValue *value);
u32 GetLength(const CalculatorValue *value);
void Simplify(CalculatorValue *value);
void AlignDecimalPoints(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result1, CalculatorValue *result2);
BOOL IsEqual(const CalculatorValue *value1, const CalculatorValue *value2);

BOOL CalculatorValue_New(CalculatorValue **dest, u32 maxDigits)
{
    *dest = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(CalculatorValue));

    if (*dest) {
        (*dest)->maxDigits = maxDigits;
        CalculatorValue_Clear(*dest);
        return TRUE;
    }

    return FALSE;
}

void CalculatorValue_Free(CalculatorValue *value)
{
    Heap_Free(value);
}

void CalculatorValue_Clear(CalculatorValue *value)
{
    value->significand = 0;
    value->isNegative = FALSE;
    value->decimalPlaces = 0;
    value->invalid = FALSE;
}

void CalculatorValue_CopyPointer(CalculatorValue *dest, const CalculatorValue *src)
{
    *dest = *src;
}

void CalculatorValue_Add(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result)
{
    if ((value1->isNegative == FALSE) && (value2->isNegative == TRUE)) {
        CalculatorValue negatedValue = *value2;

        negatedValue.isNegative = FALSE;
        CalculatorValue_Subtract(value1, &negatedValue, result);
        return;
    }

    if ((value1->isNegative == TRUE) && (value2->isNegative == FALSE)) {
        CalculatorValue negatedValue = *value1;

        negatedValue.isNegative = FALSE;
        CalculatorValue_Subtract(value2, &negatedValue, result);
        return;
    }

    CalculatorValue aligned1, aligned2;

    AlignDecimalPoints(value1, value2, &aligned1, &aligned2);

    result->significand = aligned1.significand + aligned2.significand;
    result->decimalPlaces = aligned1.decimalPlaces;
    result->isNegative = aligned1.isNegative;

    Simplify(result);
}

void CalculatorValue_Subtract(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result)
{
    if (((value1->isNegative == FALSE) && (value2->isNegative == TRUE)) || ((value1->isNegative == TRUE) && (value2->isNegative == FALSE))) {
        CalculatorValue negatedValue = *value2;

        negatedValue.isNegative ^= 1;
        CalculatorValue_Add(value1, &negatedValue, result);
        return;
    }

    if (IsEqual(value1, value2)) {
        CalculatorValue_Clear(result);
        return;
    }

    CalculatorValue temp1, temp2;

    AlignDecimalPoints(value1, value2, &temp1, &temp2);

    value1 = &temp1;
    value2 = &temp2;

    if ((value1->significand < value2->significand) ^ value1->isNegative) {
        const CalculatorValue *swap = value1;
        value1 = value2;
        value2 = swap;
        result->isNegative = value1->isNegative ^ 1;
    } else {
        result->isNegative = value1->isNegative;
    }

    result->significand = value1->significand - value2->significand;
    result->decimalPlaces = value1->decimalPlaces;

    Simplify(result);
}

void CalculatorValue_Multiply(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result);

void CalculatorValue_Divide(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result);

BOOL CalculatorValue_AppendDigit(CalculatorValue *value, u32 newDigit);

BOOL CalculatorValue_AppendDecimalDigit(CalculatorValue *value, u32 newDigit);

BOOL IsEqual(const CalculatorValue *value, const CalculatorValue *value2);

BOOL CalculatorValue_CanBeDisplayed(const CalculatorValue *value, u32 maxDigits);

BOOL CalculatorValue_GetDisplaySymbols(const CalculatorValue *value, u16 *displaySymbols);

s64 CalculatorValue_GetSignedInt(const CalculatorValue *value);

u32 GetLengthLeftOfDecimal(const CalculatorValue *value);

u32 GetLength(const CalculatorValue *value);

void Simplify(CalculatorValue *value);

void AlignDecimalPoints(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result1, CalculatorValue *result2);
