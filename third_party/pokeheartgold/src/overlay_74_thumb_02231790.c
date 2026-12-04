#include "global.h"
#include "overlay_74_gbamigrator.h"
#include "sprite_resources_header.h"

#include "bg_window.h"
#include "options.h"
#include "pm_string.h"
#include "save.h"
#include "touchscreen.h"
#include "unk_0200A090.h"
#include "palPark_migration.h"
#include "save_arrays.h"
#include "system.h"
#include "overlay_80_frontier_brain_encounter.h"
#include "overlay_41_sprite_resource_collection.h"
#include "yes_no_prompt.h"

struct SpriteList;


struct MessageFormat;

struct PlayerProfile;

struct YesNoPrompt;

typedef u16 charcode_t;

enum AGBGameType {
    AGB_TYPE_RUBY = 0,
    AGB_TYPE_SAPPHIRE,
    AGB_TYPE_LEAFGREEN,
    AGB_TYPE_FIRERED,
    AGB_TYPE_EMERALD,
};

u8 PmAgbCartridge_GetVersionInternal(void);

void ov74_02231790(GBAMigrator *migrator);

u32 ov74_02233F68(void);
enum SaveResult {
    SAVE_RESULT_PROCEED = 0,
    SAVE_RESULT_PROCEED_FINAL,
    SAVE_RESULT_OK,
    SAVE_RESULT_CORRUPT,
};
BOOL ov74_02233E8C(void);
int ov74_02233ED4(void);
int ov74_02233F14(void);
enum SleepType {
    SLEEP_TYPE_SAVE_DATA = 1,
};
void ov74_0223195C(GBAMigrator *migrator);
int ov74_022317D8(GBAMigrator *migrator);

void ov74_02231790(GBAMigrator *migrator) {
    switch (PmAgbCartridge_GetVersionInternal()) {
    case AGB_TYPE_RUBY:
        migrator->gbaVersion = VERSION_RUBY;
        break;
    case AGB_TYPE_SAPPHIRE:
        migrator->gbaVersion = VERSION_SAPPHIRE;
        break;
    case AGB_TYPE_LEAFGREEN:
        migrator->gbaVersion = VERSION_LEAFGREEN;
        break;
    case AGB_TYPE_FIRERED:
        migrator->gbaVersion = VERSION_FIRERED;
        break;
    case AGB_TYPE_EMERALD:
        migrator->gbaVersion = VERSION_EMERALD;
        break;
    default:
        migrator->gbaVersion = -1;
        break;
    }
}

int ov74_022317D8(GBAMigrator *migrator) {
    int v0;
    u8 v1[16];
    int saveResult;
    MigratedPokemon *transferData;
    UnkStruct_ov97_02233B8C *v4 = &migrator->unk_E8F0;

    switch (v4->unk_00) {
    case 0:
        ov74_0223195C(migrator);
        transferData = Save_MigratedPokemon_Get(migrator->saveData);
        MigratedPokemon_RecordMigration(transferData, ov74_02233F68());
        v4->unk_00++;
        break;
    case 1:
        v4->unk_04 = 1 + OS_GetTick() % 120;
        v4->unk_00++;
        break;
    case 2:
        if (--v4->unk_04 == 0) {
            v4->unk_00++;
        }
        break;
    case 3:
        Save_PrepareForAsyncWrite(migrator->saveData, 2);
        v4->unk_00++;
        break;
    case 4:
        saveResult = Save_WriteFileAsync(migrator->saveData);

        if (saveResult == SAVE_RESULT_CORRUPT) {
            return 12;
        }

        if (saveResult == SAVE_RESULT_PROCEED_FINAL) {
            v4->unk_00++;
        }
        break;
    case 5:
        CTRDG_ReadAgbFlash(0, 0, v1, sizeof(v1));
        v4->unk_00++;
        break;
    case 6:
        v0 = ov74_02233E8C();

        if (v0 == 0) {
            Sys_ClearSleepDisableFlag(SLEEP_TYPE_SAVE_DATA);
            return 12;
        }

        v4->unk_00++;
        break;
    case 7:
        if (ov74_02233F14() == 9) {
            break;
        }

        if (ov74_02233F14() == 11) {
            v4->unk_00++;
        } else {
            v0 = ov74_02233ED4();

            if (v0 == 8) {
                Sys_ClearSleepDisableFlag(SLEEP_TYPE_SAVE_DATA);
                return 12;
            }
        }
        break;
    case 8:
        do {
            saveResult = Save_WriteFileAsync(migrator->saveData);

            if (saveResult == SAVE_RESULT_CORRUPT) {
                return 12;
            }
        } while (saveResult != SAVE_RESULT_OK);

        ov74_02233ED4();
        Sys_SetSleepDisableFlag(SLEEP_TYPE_SAVE_DATA);
        v4->unk_00++;
        break;
    case 9:
        v0 = ov74_02233ED4();

        if (v0 == 8) {
            Sys_ClearSleepDisableFlag(SLEEP_TYPE_SAVE_DATA);
            return 12;
        }

        if (v0 == 0) {
            Sys_ClearSleepDisableFlag(SLEEP_TYPE_SAVE_DATA);
            return 11;
        }
        break;
    }

    return 10;
}
