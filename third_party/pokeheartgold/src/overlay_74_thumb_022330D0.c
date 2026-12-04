#include "global.h"
#include "overlay_74_gbamigrator.h"
#include "sprite_resources_header.h"

#include "render_text.h"
#include "text.h"
#include "touchscreen.h"
#include "unk_0200A090.h"
#include "overlay_80_frontier_brain_encounter.h"
#include "overlay_41_sprite_resource_collection.h"
#include "yes_no_prompt.h"

struct SpriteList;


struct MessageFormat;

struct PlayerProfile;

struct YesNoPrompt;

typedef u16 charcode_t;

enum CannotMigrateMsg {
    CAN_MIGRATE = 0,
    CANNOT_MIGRATE_GBA_PAK_READ_ERROR,
    CANNOT_MIGRATE_WAIT_FOR_FULL_DAY,
    CANNOT_MIGRATE_DIFFERENT_CONSOLE,
    CANNOT_MIGRATE_INTERNAL_CLOCK_ALTERED,
    CANNOT_MIGRATE_LESS_THAN_6_IN_GBA_BOXES,
    CANNOT_MIGRATE_ALREADY_STOCKED,
    CANNOT_MIGRATE_CLOCK_ADJUSTED,
};

void ov74_02232B18(GBAMigrator *migrator);

extern int ov74_0223C9B8[8];

void ov74_02231A1C(GBAMigrator *migrator, UnkStruct_ov97_02233DAC *param1, int param2);

BOOL ov74_022330D0(GBAMigrator *migrator, int canMigrateStatus);

void ov74_02232F5C(GBAMigrator *migrator);
BOOL ov74_02233134(GBAMigrator *migrator, int cannotMigrateID);

BOOL ov74_022330D0(GBAMigrator *migrator, int canMigrateStatus) {
    if (migrator->canMigrateStatus != CAN_MIGRATE) {
        ov74_02232B18(migrator);
        TextFlags_SetCanTouchSpeedUpPrint(TRUE);
        migrator->unk_42C.messageEntryID = ov74_0223C9B8[canMigrateStatus];
        migrator->unk_42C.unk_44 = 1;
        ov74_02231A1C(migrator, &migrator->unk_42C, 0x8 | 0x10);
        migrator->canMigrateStatus = CAN_MIGRATE;
    } else {
        if (TextPrinterCheckActive(migrator->unk_42C.unk_48) == 0) {
            TextFlags_SetCanTouchSpeedUpPrint(FALSE);
            return TRUE;
        }
    }

    return FALSE;
}

BOOL ov74_02233134(GBAMigrator *migrator, int cannotMigrateID) {
    if (migrator->canMigrateStatus != CAN_MIGRATE) {
        ov74_02232B18(migrator);
        TextFlags_SetCanTouchSpeedUpPrint(TRUE);
        migrator->unk_42C.messageEntryID = ov74_0223C9B8[cannotMigrateID];
        migrator->unk_42C.unk_44 = 1;
        ov74_02231A1C(migrator, &migrator->unk_42C, 0x8 | 0x10);
        migrator->canMigrateStatus = CAN_MIGRATE;
    } else {
        if (TextPrinterCheckActive(migrator->unk_42C.unk_48) == 0) {
            ov74_02232F5C(migrator);
            TextFlags_SetCanTouchSpeedUpPrint(FALSE);
            return TRUE;
        }
    }

    return FALSE;
}
