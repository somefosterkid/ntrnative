/* aliasfix (rn1): D/P `SetLCRNGSeed` is NOT Platinum `Camera_SetAsActive` (pair audit: contradicted). Platinum's prototype of Camera_SetAsActive under the D/P name; ONE copy for every piece. */
#ifndef DPCALL_SETLCRNGSEED_H
#define DPCALL_SETLCRNGSEED_H

#include "camera.h"

void SetLCRNGSeed(Camera *camera);

#endif
