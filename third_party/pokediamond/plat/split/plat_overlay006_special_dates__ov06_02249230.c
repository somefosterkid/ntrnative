#include "overlay006/special_dates.h"

#include <nitro.h>
#include <string.h>

#include "rtc.h"

typedef struct SpecialDate {
    int size;
    const u16 *dayModifier; // high byte is day. low byte is index into sEncounterRateModifiers
} SpecialDate;

// Macros for readability.
#define DateMod(day, modifier) ((day << 8) | (modifier & 0xFF))
#define GetDate(element)       ((element >> 8) & 0xff)
#define GetModifier(element)   (element & 0xff)

#define MODIFIER_MINUS_5  1
#define MODIFIER_PLUS_5   2
#define MODIFIER_MINUS_10 3
#define MODIFIER_PLUS_10  4

extern const u16 sJanuaryDays[4];

extern const u16 sFebruaryDays[4];

extern const u16 sMarchDays[3];

extern const u16 sAprilDays[4];

extern const u16 sMayDays[4];

extern const u16 sJuneDays[1];

extern const u16 sJulyDays[3];

extern const u16 sAugustDays[4];

extern const u16 sSeptemberDays[6];

extern const u16 sOctoberDays[3];

extern const u16 sNovemberDays[4];

extern const u16 sDecemberDays[3];

extern const SpecialDate sSpecialDates[12];

extern const int sEncounterRateModifiers[5];

int SpecialDates_ModifyEncounterRate(const int encounterModifier, const BOOL hasTimePenalty)
{
    u8 i;
    int newModifier;
    RTCDate currentDate;
    const SpecialDate *dates;

    if (hasTimePenalty) { // Exits without applying the date effect if the clock was changed recently.
        return encounterModifier;
    }

    if (encounterModifier == 0) {
        return 0;
    }

    GetCurrentDate(&currentDate);

    GF_ASSERT(currentDate.month > 0);
    GF_ASSERT(currentDate.month <= 12);

    dates = &(sSpecialDates[currentDate.month - 1]);

    for (i = 0; i < dates->size; i++) {
        if (currentDate.day == GetDate(dates->dayModifier[i])) {
            newModifier = encounterModifier + sEncounterRateModifiers[GetModifier(dates->dayModifier[i])];

            if (newModifier < 0) {
                newModifier = 1;
            }

            return newModifier;
        }
    }

    return encounterModifier;
}
