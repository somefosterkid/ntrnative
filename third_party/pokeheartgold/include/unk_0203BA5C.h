#ifndef POKEHEARTGOLD_UNK_0203BA5C_H
#define POKEHEARTGOLD_UNK_0203BA5C_H

#include "script.h"

#define SPAWN_MAPS_COUNT 30

typedef struct SpawnMapsRow {
    u16 flagIdx : 8;
    u16 isBlackoutSpawn : 1;
    u16 isFlyPoint : 1;
    u16 padding_00 : 6;
    u16 deathSpawnMapNo;
    u16 deathSpawnX : 8;
    u16 deathSpawnY : 8;
    u16 flyPointMapNo;
    u16 flyPointX;
    u16 flyPointY;
    u16 specialWarpMapNo;
    u16 specialWarpX;
    u16 specialWarpY;
} SpawnMapsRow;

extern const SpawnMapsRow sSpawnMaps[SPAWN_MAPS_COUNT];

BOOL GetMomSpawnId(void);
void GetDeathWarpData(u16 spawnId, Location *dest);
void GetSpecialSpawnWarpData(u16 spawnId, Location *dest);
u32 MapHeader_GetSpawnIdForDeathWarp(u32 mapId);

s32 SpawnIdToTableIndex(s32 arg0);

#endif // POKEHEARTGOLD_UNK_0203BA5C_H
