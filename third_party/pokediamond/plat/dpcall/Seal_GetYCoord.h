/* aliasfix (rn1): D/P `Seal_GetYCoord` is NOT Platinum `BallSeal_GetY` (pair audit: none). Platinum's prototype of BallSeal_GetY under the D/P name; ONE copy for every piece. */
#ifndef DPCALL_SEAL_GETYCOORD_H
#define DPCALL_SEAL_GETYCOORD_H

#include "ball_seal_info.h"

u8 Seal_GetYCoord(const BallSeal *seal);

#endif
