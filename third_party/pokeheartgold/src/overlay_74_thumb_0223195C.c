#include "global.h"
#include "overlay_74_gbamigrator.h"
#include "save_layout.h"
#include "sprite_resources_header.h"
#include "save.h"
#include "options.h"
#include "pm_string.h"
#include "overlay_80_frontier_brain_encounter.h"
#include "overlay_55.h"
#include "overlay_41_sprite_resource_collection.h"
#include "palPark_migration.h"
#include "font.h"
#include "pokemon.h"
#include "save_arrays.h"

struct BgConfig;
struct MigratedPokemon;
struct Options;
struct SaveData;
struct String;
struct Window;
void ov74_022348B0(GBABoxPokemon *gbaBoxMon, int field, const u8 *dataArg);
void MigrateBoxMon(GBABoxPokemon *gbaBoxMon, BoxPokemon *boxMon);

void ov74_0223195C(GBAMigrator *migrator);
int ov74_022319F8(UnkStruct_ov97_02233DAC *param0, String *param1, int param2);

void ov74_0223195C(GBAMigrator *migrator) {
    int i, boxNum, boxPos;
    u16 species;
    GBABoxPokemon *gbaBoxMon;
    Pokemon mon;
    MigratedPokemon *transfer = Save_MigratedPokemon_Get(migrator->saveData);
    BoxPokemon *boxMon = Mon_GetBoxMon(&mon);

    for (i = 0; i < 6; i++) {
        boxPos = migrator->selectedMonData[i].boxPosition;
        boxNum = migrator->selectedMonData[i].boxId;
        gbaBoxMon = &migrator->pokemonStorage->boxes[boxNum][boxPos];

        MigrateBoxMon(gbaBoxMon, boxMon);
        MigratedPokemon_CopyBoxPokemonToSlot(transfer, boxMon, i);
    }

    species = SPECIES_NONE;

    for (i = 0; i < 6; i++) {
        boxPos = migrator->selectedMonData[i].boxPosition;
        boxNum = migrator->selectedMonData[i].boxId;

        if ((boxPos != -1) && (boxNum != 14)) {
            ov74_022348B0(&(migrator->pokemonStorage->boxes[boxNum][boxPos]), GBA_MON_DATA_SPECIES, (u8 *)&species);
        }
    }
}

int ov74_022319F8(UnkStruct_ov97_02233DAC *param0, String *param1, int param2) {
    int v0, v1;

    if (param2 & 0x1) {
        v0 = FontID_String_GetWidth(FONT_MESSAGE, param1, 0);
        v1 = param0->unk_10 * 8;
        return (v1 - v0) / 2;
    } else {
        return param0->unk_18;
    }
}
