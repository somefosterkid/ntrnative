/* aliasfix (rn1): D/P `BufferDecorationName` is NOT Platinum `StringTemplate_SetMoveName` (pair audit: ok). Platinum's prototype of StringTemplate_SetMoveName under the D/P name; ONE copy for every piece. */
#ifndef DPCALL_BUFFERDECORATIONNAME_H
#define DPCALL_BUFFERDECORATIONNAME_H

#include "string_template.h"

void BufferDecorationName(StringTemplate *template, u32 idx, enum Move move);

#endif
