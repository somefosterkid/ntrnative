#include <nitro.h>
#include <string.h>

#include "generated/first_arrival_to_zones.h"
#include "generated/town_map_description_flag_types.h"

#include "applications/town_map/main.h"
#include "field/field_system.h"

#include "field_overworld_state.h"
#include "field_system.h"
#include "heap.h"
#include "location.h"
#include "map_header.h"
#include "map_matrix.h"
#include "overworld_map_history.h"
#include "player_avatar.h"
#include "save_player.h"
#include "script_manager.h"
#include "system_flags.h"
#include "system_vars.h"
#include "trainer_info.h"
#include "vars_flags.h"

typedef struct TownMapDescriptionFlags {
    u8 areaDescriptionFlagType;
    u8 areaDescriptionFlag;
    u8 landmarkDescriptionFlagType;
    u8 landmarkDescriptionFlag;
} TownMapDescriptionFlags;

typedef struct TownMapDistWorldMapOffset {
    int mapHeader;
    int x;
    int y;
    int z;
} TownMapDistWorldMapOffset;

void PerformTownMapDescriptionsChecks(FieldSystem *fieldSystem, TownMapContext *ctx, const char *flagsFilePath);

extern const TownMapDistWorldMapOffset sDistWorldMapOffsets[10];

extern const u8 sTownMapFlyLocationUnlockFlags[NUM_FLY_LOCATIONS];

void TownMapContext_Init(FieldSystem *fieldSystem, TownMapContext *ctx, enum TownMapMode townMapMode);

void PerformTownMapDescriptionsChecks(FieldSystem *fieldSystem, TownMapContext *ctx, const char *flagsFilePath)
{
    VarsFlags *varsFlags = SaveData_GetVarsFlags(fieldSystem->saveData);

    FSFile flagsFile;
    FS_InitFile(&flagsFile);

    if (!FS_OpenFile(&flagsFile, flagsFilePath)) {
        GF_ASSERT(FALSE);
        return;
    }

    int numFlags;
    int readLength = FS_ReadFile(&flagsFile, &numFlags, sizeof(int));
    GF_ASSERT(readLength >= 0);

    TownMapDescriptionFlags *descFlags = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(TownMapDescriptionFlags));
    MI_CpuClear8(descFlags, sizeof(TownMapDescriptionFlags));

    ctx->numDescChecks = numFlags;

    for (int i = 0; i < numFlags; i++) {
        TownMapLocationDescCheckResults *checksResult = &(ctx->descCheckResults[i]);
        readLength = FS_ReadFile(&flagsFile, descFlags, sizeof(TownMapDescriptionFlags));

        switch (descFlags->areaDescriptionFlagType) {
        case TOWN_MAP_DESC_FLAG_FIRST_ARRIVAL:
            checksResult->areaDescCheckResult = SystemFlag_HandleFirstArrivalToZone(varsFlags, HANDLE_FLAG_CHECK, descFlags->areaDescriptionFlag);
            checksResult->areaDescHasCheck = TRUE;
            break;
        case TOWN_MAP_DESC_FLAG_GENERAL:
            checksResult->areaDescCheckResult = FieldSystem_CheckFlag(fieldSystem, descFlags->areaDescriptionFlag);
            checksResult->areaDescHasCheck = TRUE;
            break;
        }

        switch (descFlags->landmarkDescriptionFlagType) {
        case TOWN_MAP_DESC_FLAG_FIRST_ARRIVAL:
            checksResult->landmarkCheckResult = SystemFlag_HandleFirstArrivalToZone(varsFlags, HANDLE_FLAG_CHECK, descFlags->landmarkDescriptionFlag);
            checksResult->landmarkDescHasCheck = TRUE;
            break;
        case TOWN_MAP_DESC_FLAG_GENERAL:
            checksResult->landmarkCheckResult = FieldSystem_CheckFlag(fieldSystem, descFlags->landmarkDescriptionFlag);
            checksResult->landmarkDescHasCheck = TRUE;
            break;
        }
    }

    FS_CloseFile(&flagsFile);
    Heap_Free(descFlags);
}
