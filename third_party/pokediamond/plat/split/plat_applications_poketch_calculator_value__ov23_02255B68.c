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

BOOL IsEqual(const CalculatorValue *value, const CalculatorValue *value2);

BOOL CalculatorValue_CanBeDisplayed(const CalculatorValue *value, u32 maxDigits);

BOOL CalculatorValue_GetDisplaySymbols(const CalculatorValue *value, u16 *displaySymbols);

s64 CalculatorValue_GetSignedInt(const CalculatorValue *value);

u32 GetLengthLeftOfDecimal(const CalculatorValue *value);

u32 GetLength(const CalculatorValue *value)
{
    u32 length = GetLengthLeftOfDecimal(value);

    if (value->decimalPlaces) {
        length += (1 + value->decimalPlaces);
    }

    return length;
}

void Simplify(CalculatorValue *value)
{
    u32 length;

    // Remove trailing zeroes after decimal point
    if (value->decimalPlaces) {
        CP_SetDiv64_32(value->significand, 10);

        while (CP_GetDivRemainder64() == 0) {
            value->significand = CP_GetDivResult64();
            CP_SetDiv64_32(value->significand, 10);

            if (--value->decimalPlaces == 0) {
                break;
            }
        }
    }

    length = GetLengthLeftOfDecimal(value);

    // Truncate value to fit on screen
    if (value->decimalPlaces) {
        length += 1 + value->decimalPlaces;

        if (length > value->maxDigits) {
            u32 extraLength = length - value->maxDigits;

            if (extraLength <= value->decimalPlaces) {
                CP_SetDiv64_32(value->significand, powersOfTen[extraLength]);
                value->significand = CP_GetDivResult64();
                value->decimalPlaces -= extraLength;
            }
        }
    }
}

void AlignDecimalPoints(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result1, CalculatorValue *result2);
