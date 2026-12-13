/* aliasfix (rn1): D/P `ReleaseMonLock` is NOT Platinum `Pokemon_ExitDecryptionContext` (pair audit: mixed). Platinum's prototype of Pokemon_ExitDecryptionContext under the D/P name; ONE copy for every piece. */
#ifndef DPCALL_RELEASEMONLOCK_H
#define DPCALL_RELEASEMONLOCK_H

#include "pokemon.h"

BOOL ReleaseMonLock(Pokemon *mon, BOOL encrypt);

#endif
