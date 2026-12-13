/* aliasfix (rn1): D/P `BufferTypeName` is NOT Platinum `StringTemplate_SetMoveName` (pair audit: ok). Platinum's prototype of StringTemplate_SetMoveName under the D/P name; ONE copy for every piece. */
#ifndef DPCALL_BUFFERTYPENAME_H
#define DPCALL_BUFFERTYPENAME_H

#include "string_template.h"

void BufferTypeName(StringTemplate *template, u32 idx, enum Move move);

#endif
