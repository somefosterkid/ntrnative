#ifndef POKEDIAMOND_UNK_0200BA78_H
#define POKEDIAMOND_UNK_0200BA78_H

#include "global.h"

#include "message_format.h"

void FontSpecialChars_DrawPartyScreenText(struct UnkStruct_0200B870 *param0,
    int param1,
    u32 value,
    u32 n,
    enum PrintingMode mode,
    struct Window *window,
    int x,
    int y);

void FontSpecialChars_DrawBattleScreenText(
    struct UnkStruct_0200B870 *param0, u32 value, u32 n, enum PrintingMode mode, void *dest);

#endif // POKEDIAMOND_UNK_0200BA78_H
