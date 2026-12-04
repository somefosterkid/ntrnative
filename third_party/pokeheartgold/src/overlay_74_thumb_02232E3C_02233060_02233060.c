#include "global.h"

#include "palPark_migration.h"
#include "save_arrays.h"
#include "overlay_74_gbamigrator.h"

s32 ov74_02233060(GBAMigrator *migrator);

s32 ov74_02233060(GBAMigrator *migrator) {
    MigratedPokemon *migratedPokemon;
    s32 count;
    s32 box;
    s32 pos;

    migratedPokemon = Save_MigratedPokemon_Get(migrator->saveData);
    count = 0;
    for (box = 0; box < GBA_TOTAL_BOXES_COUNT; box++) {
        for (pos = 0; pos < GBA_IN_BOX_COUNT; pos++) {
            if (AGB_GetBoxMonData(&migrator->pokemonStorage->boxes[box][pos], 5, NULL) != 0) {
                count++;
            }
        }
    }
    if (count < 6) {
        return 5;
    }
    if (MigratedPokemon_CountPokemon(migratedPokemon) != 0) {
        return 6;
    }
    return 0;
}
