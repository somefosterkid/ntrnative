/* CalculatorValue_GetDisplaySymbols: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/poketch/calculator/value.h"

#include "applications/poketch/calculator/value.h"
#include "heap.h"
extern const u64 powersOfTen[11];

BOOL CalculatorValue_GetDisplaySymbols(const CalculatorValue *value, u16 *displaySymbols)
{
    u64 significand;
    u32 numDigits, totalSymbols;
    s32 numLeadingZeros;
    u16 *displayIdx;

    if (value->invalid) {
        return FALSE;
    }

    if (value->significand == 0) {
        *displaySymbols++ = 0;

        if (value->decimalPlaces) {
            *displaySymbols++ = DISPLAY_SYMBOL_DECIMAL;

            for (numLeadingZeros = 0; numLeadingZeros < value->decimalPlaces; numLeadingZeros++) {
                *displaySymbols++ = 0;
            }
        }

        *displaySymbols = DISPLAY_SYMBOL_TERMINATE;
        return TRUE;
    }

    significand = value->significand;
    numDigits = 1;

    if (significand >= 10) {
        const u64 *digitLimit = &powersOfTen[1];

        do {
            digitLimit++;
            numDigits++;
        } while (significand >= *digitLimit);
    }

    totalSymbols = numDigits;
    numLeadingZeros = value->decimalPlaces - numDigits;

    if (numLeadingZeros >= 0) {
        totalSymbols += 2 + numLeadingZeros;
    } else if (value->decimalPlaces) {
        totalSymbols += 1;
    }

    if (totalSymbols + value->isNegative > value->maxDigits) {
        return FALSE;
    }

    if (value->isNegative == 1) {
        *displaySymbols++ = DISPLAY_SYMBOL_NEGATIVE;
    }

    displayIdx = displaySymbols;

    if (numLeadingZeros >= 0) {
        *displayIdx++ = 0;
        *displayIdx++ = 10;

        while (numLeadingZeros--) {
            *displayIdx++ = 0;
        }
    } else {
        s32 integerDigits = numLeadingZeros * -1;

        for (numLeadingZeros = 0; numLeadingZeros < integerDigits; numLeadingZeros++) {
            CP_SetDiv64_64(significand, powersOfTen[numDigits - 1 - numLeadingZeros]);
            *displayIdx++ = 0 + CP_GetDivResult32();
            significand = CP_GetDivRemainder64();
        }

        if (value->decimalPlaces) {
            *displayIdx++ = DISPLAY_SYMBOL_DECIMAL;
        }
    }

    if ((displayIdx - displaySymbols) < totalSymbols) {
        s32 fractionalDigits = totalSymbols - (displayIdx - displaySymbols);

        for (numLeadingZeros = 0; numLeadingZeros < fractionalDigits; numLeadingZeros++) {
            CP_SetDiv64_64(significand, powersOfTen[fractionalDigits - 1 - numLeadingZeros]);
            *displayIdx++ = 0 + CP_GetDivResult32();
            significand = CP_GetDivRemainder64();
        }
    }

    *displayIdx = DISPLAY_SYMBOL_TERMINATE;

    return TRUE;
}
