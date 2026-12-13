#include "applications/poketch/calculator/value.h"

#include "constants/heap.h"

#include "heap.h"

extern const u64 powersOfTen[11];

u32 GetLengthLeftOfDecimal(const CalculatorValue *value);
u32 GetLength(const CalculatorValue *value);
static void Simplify(CalculatorValue *value);
void AlignDecimalPoints(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result1, CalculatorValue *result2);
static BOOL IsEqual(const CalculatorValue *value1, const CalculatorValue *value2);

BOOL CalculatorValue_New(CalculatorValue **dest, u32 maxDigits);

void CalculatorValue_Free(CalculatorValue *value);

void CalculatorValue_Clear(CalculatorValue *value);

void CalculatorValue_CopyPointer(CalculatorValue *dest, const CalculatorValue *src);

void CalculatorValue_Add(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result);

void CalculatorValue_Subtract(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result);

void CalculatorValue_Multiply(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result);

void CalculatorValue_Divide(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result)
{
    CalculatorValue dividend, divisor;
    u64 remainder;
    u32 resultLength;

    if (value2->significand == 0) {
        result->invalid = TRUE;
        return;
    }

    AlignDecimalPoints(value1, value2, &dividend, &divisor);
    value1 = &dividend;
    value2 = &divisor;

    CP_SetDiv64_64(dividend.significand, divisor.significand);

    result->significand = CP_GetDivResult64();
    result->decimalPlaces = 0;

    resultLength = GetLengthLeftOfDecimal(result);

    remainder = CP_GetDivRemainder64();
    while (remainder) {
        if (resultLength + 1 + result->decimalPlaces >= result->maxDigits) {
            break;
        }

        remainder *= 10;

        CP_SetDiv64_64(remainder, divisor.significand);

        result->significand *= 10;
        result->significand += CP_GetDivResult64();
        result->decimalPlaces++;

        remainder = CP_GetDivRemainder64();
    }

    result->isNegative = value1->isNegative ^ value2->isNegative;
}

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
