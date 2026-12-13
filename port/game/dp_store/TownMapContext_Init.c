// TownMapContext_Init: what the town map shows: the player's place, his last places, the towns he can fly to. Stands for the
// function in arm9/asm/unk_0205F7A0.s, which the decomp has no C for. Platinum's function (town_map/context.c) without its
// Distortion World offsets, which the D/P asm does not have.
#define PlayerAvatar_GetXPos PlayerAvatar_GetXCoord
#define PlayerAvatar_GetZPos PlayerAvatar_GetZCoord
#define MapMatrix_GetMapHeaderIDAtCoords MapMatrix_GetMapHeader
#define MapHeader_IsOnMainMatrix MapHeader_MapIsOnMainMatrix
#define FieldOverworldState_GetExitLocation LocalFieldData_GetSpecialSpawnWarpPtr
#define SaveData_GetVarsFlags Save_VarsFlags_Get
#define SaveData_GetFieldOverworldState Save_LocalFieldData_Get
#define SaveData_GetTrainerInfo Save_PlayerData_GetProfile
#define SystemVars_CheckHiddenLocation sub_0205F524
#define TrainerInfo_Gender PlayerProfile_GetTrainerGender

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

extern const u8 sTownMapFlyLocationUnlockFlags[NUM_FLY_LOCATIONS];
void PerformTownMapDescriptionsChecks(FieldSystem *fieldSystem, TownMapContext *ctx, const char *flagsFilePath);

void TownMapContext_Init(FieldSystem *fieldSystem, TownMapContext *ctx, enum TownMapMode townMapMode)
{
    TrainerInfo *trainerInfo;
    int i = 0, locHistIdx = 0;
    int playerX, playerZ, currentMap;
    OverworldMapHistory *mapHistory;
    VarsFlags *varsFlags = SaveData_GetVarsFlags(fieldSystem->saveData);
    FieldOverworldState *fieldState = SaveData_GetFieldOverworldState(fieldSystem->saveData);
    Location *exitLocation = FieldOverworldState_GetExitLocation(fieldState);

    memset(ctx, 0, sizeof(TownMapContext));

    playerX = PlayerAvatar_GetXPos(fieldSystem->playerAvatar);
    playerZ = PlayerAvatar_GetZPos(fieldSystem->playerAvatar);

    currentMap = MapMatrix_GetMapHeaderIDAtCoords(fieldSystem->mapMatrix, playerX / MAP_TILES_COUNT_X, playerZ / MAP_TILES_COUNT_Z);

    if (MapHeader_IsOnMainMatrix(currentMap)) {
        ctx->playerX = playerX;
        ctx->playerZ = playerZ;
    } else {
        ctx->playerX = exitLocation->x;
        ctx->playerZ = exitLocation->z;
    }

    trainerInfo = SaveData_GetTrainerInfo(FieldSystem_GetSaveData(fieldSystem));
    ctx->trainerGender = TrainerInfo_Gender(trainerInfo);
    mapHistory = FieldOverworldState_GetMapHistory(SaveData_GetFieldOverworldState(fieldSystem->saveData));

    // Ignore the last entry, which should be the player's current location
    locHistIdx = (mapHistory->historyPointer - 2 + OVERWORLD_MAP_HISTORY_LENGTH) % OVERWORLD_MAP_HISTORY_LENGTH;

    for (i = 0; i < TOWN_MAP_HISTORY_LENGTH; i++) {
        ctx->locationHistory[i].x = mapHistory->items[locHistIdx].mapX;
        ctx->locationHistory[i].z = mapHistory->items[locHistIdx].mapZ;
        ctx->locationHistory[i].isSet = mapHistory->items[locHistIdx].isSet;

        if (mapHistory->items[locHistIdx].faceDirection > 3) {
            ctx->locationHistory[i].faceDirection = 4;
        } else {
            ctx->locationHistory[i].faceDirection = mapHistory->items[locHistIdx].faceDirection;
        }

        locHistIdx = (locHistIdx - 1 + OVERWORLD_MAP_HISTORY_LENGTH) % OVERWORLD_MAP_HISTORY_LENGTH;
    }

    for (i = 0; i < HIDDEN_LOCATION_MAX; i++) {
        if (SystemVars_CheckHiddenLocation(varsFlags, i)) {
            ctx->unlockedHiddenLocations |= (1 << i);
        }
    }

    for (i = 0; i < NUM_FLY_LOCATIONS; i++) {
        ctx->unlockedFlyLocations[i] = SystemFlag_HandleFirstArrivalToZone(varsFlags, HANDLE_FLAG_CHECK, sTownMapFlyLocationUnlockFlags[i]);
    }

    PerformTownMapDescriptionsChecks(fieldSystem, ctx, "data/tmap_flags.dat");

    ctx->townMapMode = townMapMode;
}
