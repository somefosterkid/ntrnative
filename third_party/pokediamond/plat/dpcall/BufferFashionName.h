/* aliasfix (rn1): D/P `BufferFashionName` is NOT Platinum `StringTemplate_SetMoveName` (pair audit: ok). Platinum's prototype of StringTemplate_SetMoveName under the D/P name; ONE copy for every piece. */
#ifndef DPCALL_BUFFERFASHIONNAME_H
#define DPCALL_BUFFERFASHIONNAME_H

#include "string_template.h"

void BufferFashionName(StringTemplate *template, u32 idx, enum Move move);

#endif
