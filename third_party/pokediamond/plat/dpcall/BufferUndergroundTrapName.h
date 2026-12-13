/* aliasfix (rn1): D/P `BufferUndergroundTrapName` is NOT Platinum `StringTemplate_SetMoveName` (pair audit: ok). Platinum's prototype of StringTemplate_SetMoveName under the D/P name; ONE copy for every piece. */
#ifndef DPCALL_BUFFERUNDERGROUNDTRAPNAME_H
#define DPCALL_BUFFERUNDERGROUNDTRAPNAME_H

#include "string_template.h"

void BufferUndergroundTrapName(StringTemplate *template, u32 idx, enum Move move);

#endif
