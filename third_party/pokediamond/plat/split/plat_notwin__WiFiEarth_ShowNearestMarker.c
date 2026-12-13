/* WiFiEarth_ShowNearestMarker: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/wifi_earth.h"
#include "applications/wifi_earth_data.h"
#include "bg_window.h"
#include "font.h"
#include "message.h"
#include "string_gf.h"
#include "text.h"

void WiFiEarth_ShowNearestMarker(WiFiEarthData *wifiEarth)
{
    if (wifiEarth->inspectMode == FALSE) {
        String *text = String_Init(0x400, wifiEarth->heapID);

        Window_FillRectWithColor(&wifiEarth->messageWindow, 15, 0, 0, 27 * 8, 6 * 8);
        MessageLoader_GetString(wifiEarth->messageLoader, 14, text);
        Text_AddPrinterWithParams(&wifiEarth->messageWindow, FONT_MESSAGE, text, 0, 0, TEXT_SPEED_INSTANT, NULL);
        String_Free(text);
    } else {
        u32 i;
        BOOL found = FALSE;
        s16 xMin = (s16)(wifiEarth->rotationAngle.x - 0x30);
        s16 xMax = (s16)(wifiEarth->rotationAngle.x + 0x30);
        s16 yMin = (s16)(wifiEarth->rotationAngle.y - 0x30);
        s16 yMax = (s16)(wifiEarth->rotationAngle.y + 0x30);

        for (i = 0; i < wifiEarth->markers.count; i++) {
            if (wifiEarth->markers.markers[i].x > xMin && wifiEarth->markers.markers[i].x < xMax && wifiEarth->markers.markers[i].y > yMin && wifiEarth->markers.markers[i].y < yMax && wifiEarth->markers.markers[i].recency != WIFI_EARTH_RECENCY_NONE) {
                String *countryName = String_Init(64, wifiEarth->heapID);
                String *regionName = String_Init(64, wifiEarth->heapID);

                Window_FillRectWithColor(&wifiEarth->messageWindow, 15, 0, 0, 27 * 8, 6 * 8);
                WiFiEarth_GetLocationNames(wifiEarth->markers.markers[i].country, wifiEarth->markers.markers[i].region, countryName, regionName, wifiEarth->heapID);

                if (wifiEarth->markers.markers[i].region != 0) {
                    Text_AddPrinterWithParams(&wifiEarth->messageWindow, FONT_MESSAGE, regionName, 0, 16, TEXT_SPEED_NO_TRANSFER, NULL);
                }

                Text_AddPrinterWithParams(&wifiEarth->messageWindow, FONT_MESSAGE, countryName, 0, 0, TEXT_SPEED_INSTANT, NULL);
                String_Free(regionName);
                String_Free(countryName);
                found = TRUE;
            }
        }

        if (found == FALSE) {
            wifiEarth->inspectMode = FALSE;
        }
    }
}
