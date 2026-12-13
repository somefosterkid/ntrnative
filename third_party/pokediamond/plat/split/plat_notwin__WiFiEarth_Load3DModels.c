/* WiFiEarth_Load3DModels: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/wifi_earth_data.h"
#include "easy3d.h"
#include "narc.h"

void WiFiEarth_Load3DModels(WiFiEarthData *wifiEarth)
{
    wifiEarth->globeResource = NARC_AllocAndReadWholeMemberByIndexPair(0x81, 0, wifiEarth->heapID);
    Easy3D_InitRenderObjFromResource(&wifiEarth->globeRenderObj, &wifiEarth->globeModel, &wifiEarth->globeResource);

    wifiEarth->markerResources[3] = NARC_AllocAndReadWholeMemberByIndexPair(0x81, 1, wifiEarth->heapID);
    Easy3D_InitRenderObjFromResource(&wifiEarth->markerRenderObjs[3], &wifiEarth->markerModels[3], &wifiEarth->markerResources[3]);

    wifiEarth->markerResources[4] = NARC_AllocAndReadWholeMemberByIndexPair(0x81, 2, wifiEarth->heapID);
    Easy3D_InitRenderObjFromResource(&wifiEarth->markerRenderObjs[4], &wifiEarth->markerModels[4], &wifiEarth->markerResources[4]);

    wifiEarth->markerResources[1] = NARC_AllocAndReadWholeMemberByIndexPair(0x81, 3, wifiEarth->heapID);
    Easy3D_InitRenderObjFromResource(&wifiEarth->markerRenderObjs[1], &wifiEarth->markerModels[1], &wifiEarth->markerResources[1]);

    wifiEarth->markerResources[2] = NARC_AllocAndReadWholeMemberByIndexPair(0x81, 4, wifiEarth->heapID);
    Easy3D_InitRenderObjFromResource(&wifiEarth->markerRenderObjs[2], &wifiEarth->markerModels[2], &wifiEarth->markerResources[2]);
}
