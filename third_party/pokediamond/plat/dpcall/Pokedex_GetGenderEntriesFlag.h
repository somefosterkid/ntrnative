/* aliasfix (rn1): D/P `Pokedex_GetGenderEntriesFlag` is NOT Platinum `Pokedex_CanDetectForms` (pair audit: ok). Platinum's prototype of Pokedex_CanDetectForms under the D/P name; ONE copy for every piece. */
#ifndef DPCALL_POKEDEX_GETGENDERENTRIESFLAG_H
#define DPCALL_POKEDEX_GETGENDERENTRIESFLAG_H

#include "pokedex.h"

BOOL Pokedex_GetGenderEntriesFlag(const Pokedex *pokedex);

#endif
