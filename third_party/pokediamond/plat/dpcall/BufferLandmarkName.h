/* aliasfix (rn1): D/P `BufferLandmarkName` is NOT Platinum `StringTemplate_SetMoveName` (pair audit: ok). Platinum's prototype of StringTemplate_SetMoveName under the D/P name; ONE copy for every piece. */
#ifndef DPCALL_BUFFERLANDMARKNAME_H
#define DPCALL_BUFFERLANDMARKNAME_H

#include "string_template.h"

void BufferLandmarkName(StringTemplate *template, u32 idx, enum Move move);

#endif
