/* SecretBases_AreCoordinatesOnBaseExit: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov18_02244E24.h"

extern const SecretBasesRodata ov18_022504D0;

BOOL SecretBases_AreCoordinatesOnBaseExit(int x, int z)
{
    const BaseEntrance entrance = ov18_022504D0.entranceOpen;
    const int baseWidth = 32;
    int netID;

    for (netID = 0; netID < 8; netID++) {
        if (x == entrance.x + netID * baseWidth + baseWidth && z == entrance.z) {
            return TRUE;
        }
    }

    return FALSE;
}
