#include "geonet_locations.h"

#include <nitro.h>
#include <string.h>

#include "constants/geonet_globe.h"
#include "generated/text_banks.h"

#define NUM_SELECTABLE_COUNTRIES 130

typedef struct GeonetLocationData {
    u8 country;
    u8 narcMemberID;
    u16 bankID;
    const u8 *locationList;
    u32 locationCount;
} GeonetLocationData;

extern const u8 sSelectableArgentinaStates[24];

extern const u8 sSelectableAustraliaStates[7];

extern const u8 sSelectableBrazilStates[27];

extern const u8 sSelectableCanadaStates[13];

extern const u8 sSelectableChinaStates[31];

extern const u8 sSelectableGermanyStates[16];

extern const u8 sSelectableSpainStates[17];

extern const u8 sSelectableFinlandStates[6];

extern const u8 sSelectableFranceStates[22];

extern const u8 sSelectableGreatBritainStates[12];

extern const u8 sSelectableIndiaStates[35];

extern const u8 sSelectableItalyStates[20];

extern const u8 sSelectableJapanStates[50];

extern const u8 sSelectableNorwayStates[20];

extern const u8 sSelectablePolandStates[16];

extern const u8 sSelectableRussiaStates[7];

extern const u8 sSelectableSwedenStates[24];

extern const u8 sSelectableUnitedStatesStates[51];

extern const u8 sSelectableCountries[COUNTRY_COUNT - 1];

extern const GeonetLocationData sCountryStateData[19];

u32 GeonetLocations_GetLocationListCount(void)
{
    return NELEMS(sCountryStateData);
}

u32 GeonetLocations_GetIndexFromCountry(u32 country)
{
    for (int i = 0; i < NELEMS(sCountryStateData); i++) {
        if (sCountryStateData[i].country == country) {
            return i;
        }
    }

    return COUNTRY_NONE;
}

u32 GeonetLocations_GetLocationCountFromCountry(u32 country);

u32 GeonetLocations_GetBankIDFromCountry(u32 country)
{
    u32 index = GeonetLocations_GetIndexFromCountry(country);
    return GeonetLocations_GetBankID(index);
}

u32 GeonetLocations_GetBankID(u32 index)
{
    GF_ASSERT(index < NELEMS(sCountryStateData));
    return sCountryStateData[index].bankID;
}

u32 GeonetLocations_GetCountry(u32 index)
{
    GF_ASSERT(index < NELEMS(sCountryStateData));
    return sCountryStateData[index].country;
}

u32 GeonetLocations_GetNarcMemberIndex(u32 index)
{
    GF_ASSERT(index < NELEMS(sCountryStateData));
    return sCountryStateData[index].narcMemberID;
}

const u8 *GeonetLocations_GetLocationList(u32 index)
{
    GF_ASSERT(index < NELEMS(sCountryStateData));
    return sCountryStateData[index].locationList;
}

u32 GeonetLocations_GetLocationCount(u32 index)
{
    GF_ASSERT(index < NELEMS(sCountryStateData));
    return sCountryStateData[index].locationCount;
}
