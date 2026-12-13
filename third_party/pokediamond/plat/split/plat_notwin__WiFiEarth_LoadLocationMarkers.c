/* WiFiEarth_LoadLocationMarkers: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/wifi_earth_data.h"
#include "constants/narc.h"
#include "coordinates.h"
#include "geonet_locations.h"
#include "graphics.h"
#include "heap.h"
#include "struct_defs/place_record.h"

void WiFiEarth_AddLocationMarker(WiFiEarthData *wifiEarth, u32 index, s16 x, s16 y, u16 country, u16 region);

void WiFiEarth_LoadLocationMarkers(WiFiEarthData *wifiEarth)
{
    wifiEarth->markers.count = 0;

    PlaceRecord *record;
    u32 byteSize;

    void *placeBuffer = LoadMemberFromNARC_OutFileSize(NARC_INDEX_APPLICATION__WIFI_EARTH__WIFI_EARTH_PLACE, 18, 0, wifiEarth->heapID, 0, &byteSize);
    record = (PlaceRecord *)placeBuffer;
    int recordCount = byteSize / sizeof(PlaceRecord);

    record++;

    for (int i = 1; i < recordCount; i++) {
        if (record->type != 2) {
            WiFiEarth_AddLocationMarker(wifiEarth, wifiEarth->markers.count, record->x, record->y, i, 0);
            wifiEarth->markers.count++;
        }
        record++;
    }

    Heap_Free(placeBuffer);

    void *regionBuffer;
    CoordinatesS16 *regionRecord;
    u32 regionByteSize, narcMemberIndex;
    int countryCount, regionRecordCount;

    int countryIndex = 1;
    countryCount = GeonetLocations_GetLocationListCount();

    while (countryIndex < countryCount) {
        narcMemberIndex = GeonetLocations_GetNarcMemberIndex(countryIndex);
        regionBuffer = LoadMemberFromNARC_OutFileSize(NARC_INDEX_APPLICATION__WIFI_EARTH__WIFI_EARTH_PLACE, narcMemberIndex, 0, wifiEarth->heapID, 0, &regionByteSize);
        regionRecord = (CoordinatesS16 *)regionBuffer;
        regionRecordCount = regionByteSize / sizeof(CoordinatesS16);

        regionRecord++;

        for (int i = 1; i < regionRecordCount; i++) {
            WiFiEarth_AddLocationMarker(wifiEarth, wifiEarth->markers.count, regionRecord->x, regionRecord->y, GeonetLocations_GetCountry(countryIndex), i);
            wifiEarth->markers.count++;
            regionRecord++;
        }

        Heap_Free(regionBuffer);
        countryIndex++;
    }
}
