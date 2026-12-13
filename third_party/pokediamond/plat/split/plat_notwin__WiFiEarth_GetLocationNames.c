/* WiFiEarth_GetLocationNames: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "constants/narc.h"
#include "geonet_locations.h"
#include "inlines.h"
#include "message.h"
#include "string_gf.h"

int WiFiEarth_GetCountryIndex(int country);

BOOL WiFiEarth_GetLocationNames(int country, int region, String *countryName, String *regionName, enum HeapID heapID)
{
    MessageLoader *loader;
    int countryIndex = WiFiEarth_GetCountryIndex(country);
    BOOL hasRegion;

    loader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0x264, heapID);

    MessageLoader_GetString(loader, country, countryName);
    MessageLoader_Free(loader);

    if (countryIndex == 0) {
        countryIndex = 1;
        region = 0;
        hasRegion = FALSE;
    } else {
        hasRegion = TRUE;
    }

    loader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, GeonetLocations_GetBankID(countryIndex), heapID);

    MessageLoader_GetString(loader, region, regionName);
    MessageLoader_Free(loader);

    return hasRegion;
}
