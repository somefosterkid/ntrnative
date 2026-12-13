/* aliasfix (rn1): D/P `BufferBoxMonOTName` is NOT Platinum `StringTemplate_SetNickname` (pair audit: ok). Platinum's prototype of StringTemplate_SetNickname under the D/P name; ONE copy for every piece. */
#ifndef DPCALL_BUFFERBOXMONOTNAME_H
#define DPCALL_BUFFERBOXMONOTNAME_H

#include "string_template.h"

void BufferBoxMonOTName(StringTemplate *template, u32 idx, BoxPokemon *boxMon);

#endif
