#include "type_icon.h"

#include "global.h"

#include "constants/pokemon.h"

// Pokemon types, then the five contest categories (cool, beauty, cute, smart, tough).
#define TYPE_ICON_COUNT (NUMBER_OF_MON_TYPES + 5)

extern const u32 sMoveTypeIconIndex[TYPE_ICON_COUNT];
extern const u8 sMoveTypeIconPaletteIndex[TYPE_ICON_COUNT];

u32 TypeIcon_GetChar(u32 moveType) {
    GF_ASSERT(moveType < NELEMS(sMoveTypeIconIndex));
    return sMoveTypeIconIndex[moveType];
}

u32 TypeIcon_GetPlttSrc(void) {
    return 38;
}

u32 TypeIcon_GetCell(void) {
    return 178;
}

u32 TypeIcon_GetAnim(void) {
    return 179;
}

u8 TypeIcon_GetPltt(u32 moveType) {
    GF_ASSERT(moveType < NELEMS(sMoveTypeIconPaletteIndex));
    return sMoveTypeIconPaletteIndex[moveType];
}
