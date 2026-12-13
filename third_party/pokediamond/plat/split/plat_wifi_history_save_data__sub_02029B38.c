#include "wifi_history_save_data.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/wi_fi_history.h"

#include "savedata.h"

#include "res/text/bank/country_names.h"

int WiFiHistory_SaveSize(void);

void WiFiHistory_Init(WiFiHistory *wiFiHistory);

WiFiHistory *SaveData_WiFiHistory(SaveData *saveData);

void WiFiHistory_SetCountryAndRegion(WiFiHistory *wiFiHistory, int country, int region);

int WiFiHistory_GetCountry(const WiFiHistory *wiFiHistory)
{
    return wiFiHistory->country;
}

int WiFiHistory_GetRegion(const WiFiHistory *wiFiHistory)
{
    return wiFiHistory->region;
}

int WiFiHistory_GetGeonetCommunicatedWith(const WiFiHistory *wiFiHistory, int country, int region)
{
    GF_ASSERT(country < 256);
    GF_ASSERT(region < 64);

    if (country == Country_Text_None) {
        return 0;
    }

    return (wiFiHistory->geonetCommunicationMap[(country - 1) * 16 + region / 4] >> ((region % 4) * 2)) & 3;
}

void WiFiHistory_SetGeonetCommunicatedWith(WiFiHistory *wiFiHistory, int country, int region, int recency)
{ // 1 = today, 2 = at some point, 3 = self
    u8 *v0;
    u8 v1 = 3;

    GF_ASSERT(recency < 4);
    GF_ASSERT(country < 256);
    GF_ASSERT(region < 64);

    if (country == Country_Text_None) {
        return;
    }

    v0 = &wiFiHistory->geonetCommunicationMap[(country - 1) * 16 + region / 4];

    *v0 &= ((v1 << ((region % 4) * 2)) ^ 0xff);
    *v0 |= recency << ((region % 4) * 2);

    if (country != Country_Text_Japan) {
        WiFiHistory_SetInteractedOutsideJapan(wiFiHistory, TRUE);
    }

}

BOOL WiFiHistory_HasInteractedOutsideJapan(const WiFiHistory *wiFiHistory)
{
    return wiFiHistory->hasInteractedOutsideOfJapan;
}

void WiFiHistory_SetInteractedOutsideJapan(WiFiHistory *wiFiHistory, BOOL interactedOutsideJapan);

void WiFiHistory_UpdateGeonetCommunicationMap(WiFiHistory *wiFiHistory);
