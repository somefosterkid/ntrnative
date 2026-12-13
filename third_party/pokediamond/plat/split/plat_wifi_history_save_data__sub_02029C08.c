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

int WiFiHistory_GetCountry(const WiFiHistory *wiFiHistory);

int WiFiHistory_GetRegion(const WiFiHistory *wiFiHistory);

int WiFiHistory_GetGeonetCommunicatedWith(const WiFiHistory *wiFiHistory, int country, int region);

void WiFiHistory_SetGeonetCommunicatedWith(WiFiHistory *wiFiHistory, int country, int region, int recency);

BOOL WiFiHistory_HasInteractedOutsideJapan(const WiFiHistory *wiFiHistory);

void WiFiHistory_SetInteractedOutsideJapan(WiFiHistory *wiFiHistory, BOOL interactedOutsideJapan);

void WiFiHistory_UpdateGeonetCommunicationMap(WiFiHistory *wiFiHistory)
{
    int j; // has to be here for checksum

    for (int i = 0; i < (256 - 1) * 16; i++) {
        u8 bits = wiFiHistory->geonetCommunicationMap[i];

        // loop through every 2 bits to update values set to 1 (interacted today) to 2 (interacted in the past)
        for (j = 0; j < 8; j += 2) {
            if (((bits >> j) & 3) == 1) {
                bits &= ((3 << j) ^ 0xff);
                bits |= (2 << j);
            }
        }

        wiFiHistory->geonetCommunicationMap[i] = bits;
    }

}
