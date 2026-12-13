/* SecretBases_GetBaseExitCoordinates: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov18_02244E24.h"

extern const SecretBasesRodata ov18_022504D0;
BOOL CommServerClient_IsInClosedSecretBase(void);

void SecretBases_GetBaseExitCoordinates(int netID, BaseEntrance *out)
{
    const BaseEntrance entrance = ov18_022504D0.entranceClosed;
    const int baseWidth = 32;

    if (CommServerClient_IsInClosedSecretBase()) {
        out->x = entrance.x;
        out->z = entrance.z;
        return;
    }

    if (netID == 16) {
        netID = 0;
    }

    out->x = entrance.x + netID * baseWidth + baseWidth;
    out->z = entrance.z;
}
