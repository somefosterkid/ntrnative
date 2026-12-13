/* aliasfix (rn1): D/P `BufferPoketchAppName` is NOT Platinum `StringTemplate_SetMoveName` (pair audit: ok). Platinum's prototype of StringTemplate_SetMoveName under the D/P name; ONE copy for every piece. */
#ifndef DPCALL_BUFFERPOKETCHAPPNAME_H
#define DPCALL_BUFFERPOKETCHAPPNAME_H

#include "string_template.h"

void BufferPoketchAppName(StringTemplate *template, u32 idx, enum Move move);

#endif
