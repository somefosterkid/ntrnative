/* aliasfix (rn1): D/P `BufferUndergroundItemNameWithArticle` is NOT Platinum `StringTemplate_SetMoveName` (pair audit: ok). Platinum's prototype of StringTemplate_SetMoveName under the D/P name; ONE copy for every piece. */
#ifndef DPCALL_BUFFERUNDERGROUNDITEMNAMEWITHARTICLE_H
#define DPCALL_BUFFERUNDERGROUNDITEMNAMEWITHARTICLE_H

#include "string_template.h"

void BufferUndergroundItemNameWithArticle(StringTemplate *template, u32 idx, enum Move move);

#endif
