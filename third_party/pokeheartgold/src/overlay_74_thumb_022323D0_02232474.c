#include "global.h"

#include "overlay_74_gbamigrator.h"

s32 ov74_02231764(int speciesGBA);

BOOL ov74_02232474(GBAMigrator *migrator, s32 boxPosition);

BOOL ov74_02232474(GBAMigrator *migrator, s32 boxPosition) {
    return ov74_02231764(AGB_GetBoxMonData(&migrator->pokemonStorage->boxes[migrator->currentBox][boxPosition], 0xB, NULL));
}
