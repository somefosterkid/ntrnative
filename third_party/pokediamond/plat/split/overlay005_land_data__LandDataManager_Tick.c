#include "pch/global_pch.h"
#include "overlay005/land_data.h"

#include <nitro.h>
#include <string.h>

#include "constants/battle.h"
#include "constants/communication/comm_error.h"
#include "constants/field/map.h"
#include "constants/heap.h"
#include "constants/quadrant.h"

#include "field/field_system.h"
#include "overlay005/area_data.h"
#include "overlay005/area_light.h"
#include "overlay005/bdhc.h"
#include "overlay005/loaded_map_buffers.h"
#include "overlay005/map_prop.h"
#include "overlay005/map_prop_animation.h"
#include "overlay005/model_attributes.h"

#include "comm_manager.h"
#include "easy3d.h"
#include "heap.h"
#include "map_matrix.h"
#include "narc.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"

#define MAP_LAZY_LOADER_SLOT_COUNT            2
#define MAP_LAZY_LOADER_MANAGER_COUNT         2
#define MAP_MODEL_LAZY_LOADER_DATA_CHUNK_SIZE 0xE000

#define LAND_DATA_LOADER_ASSERT_MAP_MATRIX_INDEX(index, matrixWidth, matrixHeight) \
    if (index < 0 || index >= matrixWidth * matrixHeight) {                        \
        return;                                                                    \
    }

#define LAND_DATA_LOADER_ASSERT_LAND_DATA_ID(id) \
    if (id == INVALID_LAND_DATA_ID) {            \
        return;                                  \
    }

typedef struct MapLoadTasksState {
    BOOL mapModelTaskRunning;
    BOOL bdhcTaskRunning;
} MapLoadTasksState;

typedef struct LoadedMap {
    u16 terrainAttributes[TERRAIN_ATTRIBUTES_COUNT];
    NNSG3dRenderObj mapRenderObj;
    NNSG3dResFileHeader *mapModelFile;
    u8 *bdhcFile;
    BDHC *bdhc;
    int mapMatrixIndex;
    BOOL valid;
    MapPropManager *mapPropManager;
} LoadedMap;

typedef struct MapLazyLoader {
    LoadedMap *loadSlots[MAP_LAZY_LOADER_SLOT_COUNT];
    SysTask *mapModelLoadSysTask;
    SysTask *bdhcLoadSysTask;
    MapLoadTasksState mapLoadTasksState;
    int mapMatrixIndexes[MAP_LAZY_LOADER_SLOT_COUNT];
    u8 quadrants[MAP_LAZY_LOADER_SLOT_COUNT];
    u8 nextIndexToLoad;
    BOOL available;
} MapLazyLoader;

typedef void (*InitialLoadMapsFn)(LandDataManager *, const int, const int, const int);
typedef void (*LazyLoadMapsFn)(const u8, AreaDataManager *const, const MapMatrix *, const int, const int, LandDataManager *, MapLazyLoader *);

typedef struct MapLoadFunctions {
    InitialLoadMapsFn initialLoad;
    LazyLoadMapsFn lazyLoad;
} MapLoadFunctions;

typedef struct MapLazyLoaderManager {
    MapLazyLoader loader;
    BOOL loading;
    u8 loadDirection;
} MapLazyLoaderManager;

typedef struct MapLazyLoaderPending {
    LoadedMap *loadSlots[MAP_LAZY_LOADER_SLOT_COUNT];
    BOOL pending;
    u8 trackedTargetDirection;
    int mapMatrixIndexes[MAP_LAZY_LOADER_SLOT_COUNT];
    u8 quadrants[MAP_LAZY_LOADER_SLOT_COUNT];
} MapLazyLoaderPending;

typedef struct MapLazyLoaderTrackedTarget {
    VecFx32 prevPosition;
    VecFx32 const *position;
    fx32 const *higherMovementCoord;
    fx32 const *lowerMovementCoord;
    BOOL moving;
    u8 movingDirection;
    BOOL tracking;
} MapLazyLoaderTrackedTarget;

struct LandDataManager {
    LoadedMapBuffers *loadedMapBufs;
    MapLazyLoaderManager mapLazyLoaderMan[MAP_LAZY_LOADER_MANAGER_COUNT];
    MapLazyLoaderPending lazyLoaderPending;
    BOOL mapQuadrantsToCancelLazyLoad[QUADRANT_COUNT];
    LoadedMap *loadedMaps[QUADRANT_COUNT];
    u8 runningLazyLoaderManCount;
    u8 nextLazyLoaderManIndex;
    u8 activeLazyLoaderManIndex;
    u32 trackedTargetMapMatrixIndex;
    u32 trackedTargetTileIndex;
    u8 trackedTargetLoadedMapsQuadrant;
    u8 trackedTargetMapQuadrant;
    BOOL ending;
    int lazyLoaderSubTask;
    AreaDataManager *areaDataMan;
    MapMatrix *mapMatrix;
    int mapMatrixWidth;
    int mapMatrixHeight;
    int mapMatrixWidthTiles;
    MapLazyLoaderTrackedTarget lazyLoaderTrackedTarget;
    MapPropAnimationManager *mapPropAnimMan;
    MapLoadFunctions const *mapLoadFns;
    NARC *landDataNARC;
    MapLoadedCallback mapLoadedCb;
    void *mapLoadedCbUserData;
    BOOL inDistortionWorld;
    BOOL skipMapProps;
    int offsetTileX;
    int offsetAltitude;
    int offsetTileZ;
    VecFx32 offset;
};

typedef struct LandDataHeader {
    int terrainAttributesSize;
    int mapModelSize;
    int bdhcSize;
    int mapPropsSize;
} LandDataHeader;

typedef struct MapModelLoaderTaskContext {
    NARC *landDataNARC;
    int mapModelDataSize;
    NNSG3dRenderObj *mapRenderObj;
    NNSG3dResFileHeader **mapModelFile;
    NNSG3dResTex *mapTexture;
    u8 currentSubTask;
    BOOL *loadedMapValid;
    BOOL killLoadTask;
    int *loadTaskRunning;
    u32 bytesRead;
} MapModelLoaderTaskContext;

enum LazyLoaderSubTask {
    LAZY_LOADER_SUBTASK_LOAD_MAP,
    LAZY_LOADER_SUBTASK_FINISH_MAP_LOAD,
    LAZY_LOADER_SUBTASK_IDLE,
    LAZY_LOADER_SUBTASK_GRACEFUL_SHUTDOWN
};

enum MapModelLoadSubTask {
    MAP_MODEL_LOADER_SUBTASK_FIRST_FILE_READ,
    MAP_MODEL_LOADER_SUBTASK_FILE_READ,
    MAP_MODEL_LOADER_SUBTASK_BIND_TEXTURE,
    MAP_MODEL_LOADER_SUBTASK_INIT_RENDER_OBJ,
    MAP_MODEL_LOADER_SUBTASK_END_TASK = 5
};

enum Direction {
    DIRECTION_INVALID,
    DIRECTION_EAST,
    DIRECTION_SOUTH,
    DIRECTION_WEST,
    DIRECTION_NORTH
};

SysTask *LandDataManager_LazyLoadMapModel(NARC *landDataNARC, const int mapModelDataSize, NNSG3dRenderObj *mapRenderObj, NNSG3dResFileHeader **mapModelFile, NNSG3dResTex *mapTexture, BOOL *loadedMapValid, BOOL *loadTaskRunning);
NNSG3dResMdl *LandDataManager_LoadMapModel(NARC *landDataNARC, const int mapModelFileSize, NNSG3dRenderObj *mapRenderObj, NNSG3dResFileHeader **mapModelFile, NNSG3dResTex *mapTexture);
void LandDataManager_KillLoadMapModel(SysTask *sysTask);
void LandDataManager_InitMapLazyLoader(LandDataManager *landDataMan);
void LandDataManager_InitAndLoad(LandDataManager *landDataMan, const int trackedTargetTileX, const int trackedTargetTileZ, const int mapMatrixWidthTiles);
void LandDataManager_InitAndLoadWithoutAttributes(LandDataManager *landDataMan, const int trackedTargetTileX, const int trackedTargetTileZ, const int mapMatrixWidthTiles);
void LandDataManager_NewLoadedMaps(LandDataManager *landDataMan);
void LandDataManager_NewLoadedMapsWithoutAttributes(LandDataManager *landDataMan);
void LandDataManager_KillLoadTasks(LandDataManager *landDataMan, const u8 index);
BOOL LandDataManager_SetMapsToLazyLoaderManager(LandDataManager *landDataMan, const int firstMapMatrixIndex, const int secondMapMatrixIndex, const u8 firstQuadrantToLoad, const u8 secondQuadrantToLoad, const u8 lazyLoaderManIndex, const u8 trackedTargetDirection);
void LandDataHeader_Load(NARC *landDataNARC, const int landDataID, LandDataHeader *landDataHeader);
void LandDataManager_LazyLoad(const u8 index, AreaDataManager *const areaDataMan, const MapMatrix *mapMatrix, const int mapMatrixWidth, const int mapMatrixHeight, LandDataManager *landDataMan, MapLazyLoader *loader);
void LandDataManager_LazyLoadWithoutAttributes(const u8 index, AreaDataManager *const areaDataMan, const MapMatrix *mapMatrix, const int mapMatrixWidth, const int mapMatrixHeight, LandDataManager *landDataMan, MapLazyLoader *loader);
void LandDataManager_Load(const int mapMatrixIndex, const u8 loadedMapIndex, AreaDataManager *const areaDataMan, const MapMatrix *mapMatrix, const int mapMatrixWidth, const int mapMatrixHeight, const BOOL isOutdoorsLighting, const LandDataManager *landDataMan);
void LandDataManager_LoadWithoutAttributes(const int mapMatrixIndex, const u8 loadedMapIndex, AreaDataManager *const areaDataMan, const MapMatrix *mapMatrix, const int mapMatrixWidth, const int mapMatrixHeight, const BOOL isOutdoorsLighting, LandDataManager *landDataMan);
void LandDataManager_LoadWithoutModel(const int mapMatrixIndex, const u8 loadedMapIndex, AreaDataManager *const areaDataMan, const MapMatrix *mapMatrix, const int mapMatrixWidth, const int mapMatrixHeight, const BOOL isOutdoorsLighting, LandDataManager *landDataMan);
void LandDataManager_QueueLazyLoadNextMapPair(const int trackedTargetMapMatrixIndex, const u8 trackedTargetDirection, LandDataManager *landDataMan);
void LandDataManager_PrepareLoadingNextMapPair(const u8 firstResetLoadedMap, const u8 secondResetLoadedMap, const u8 firstKeptLoadedMap, const u8 secondKeptLoadedMap, LandDataManager *landDataMan);
void LandDataManager_ResetLoadedMap(const u8 index, LandDataManager *landDataMan);
void LandDataManager_RenderLoadedMap(const u8 index, const LandDataManager *landDataMan, ModelAttributes *const modelAttrs);
BOOL LandDataManager_FindCancellableLazyLoaderManager(const u8 trackedTargetDirection, const LandDataManager *landDataMan, u8 *managerIndex);
BOOL LandDataManager_SetPendingMapsToNextLazyLoaderManager(LandDataManager *landDataMan);
BOOL LandDataManager_IsActiveLazyLoaderAvailable(const LandDataManager *landDataMan);
void LandDataManager_ResetMapQuadrantsToCancelLazyLoad(LandDataManager *landDataMan);
void LandDataManager_CancelMapQuadrantsToLazyLoad(const u8 trackedTargetDirection, LandDataManager *landDataMan);
u8 LandData_GetOppositeQuadrant(const u8 quadrant);
u32 LandData_CalculateNextTileIndex(const u8 trackedTargetDirection, const int mapMatrixHeight, const int mapMatrixWidthTiles, const int trackedTargetTileIndex);
u8 LandData_CalculateNextQuadrant(const u8 direction, const int quadrant);
void LandData_CalculateNextOppositeQuadrant(const u8 direction, const int quadrant, u8 *oppositeQuadrant);
void LandDataManager_QueueLazyLoadMapPair(const int firstMapMatrixIndex, const int secondMapMatrixIndex, const u8 firstQuadrantToLoad, const u8 secondQuadrantToLoad, const u8 trackedTargetDirection, LandDataManager *landDataMan);
int LandData_CalculateTileIndex(const int tileX, const int tileZ, const int mapMatrixWidthTiles);
void LandDataManager_QueueLazyLoadPendingMaps(LandDataManager *landDataMan);
void LandDataManager_UpdateTrackedTargetValues(const int trackedTargetTileX, const int trackedTargetTileZ, LandDataManager *landDataMan);
void LandDataManager_CalculateRenderingPosition(const int mapMatrixIndex, const int mapMatrixWidth, const MapMatrix *mapMatrix, VecFx32 *position);
void LandDataManager_DistortionWorldInitAndLoad(LandDataManager *landDataMan, const int trackedTargetTileX, const int trackedTargetTileZ, const int unused3, const int unused4, const int mapMatrixWidthTiles);
void LandDataManager_DistortionWorldLoad(const int mapMatrixIndex, const u8 loadedMapIndex, const AreaDataManager *areaDataMan, const MapMatrix *mapMatrix, const int mapMatrixWidth, const int mapMatrixHeight, const BOOL isOutdoorsLighting, LandDataManager *landDataMan);
void LandDataManager_DistortionWorldRenderNextFloorMap(const u8 index, const LandDataManager *landDataMan, const ModelAttributes *modelAttrs);

extern const MapLoadFunctions sMapLoadFns;

extern const MapLoadFunctions sMapLoadWithoutAttributesFns;

BOOL LandData_AreMapsInSameColumn(const int lhsX, const int rhsX, const int mapMatrixWidth);

BOOL LandData_AreMapsInSameLine(const int lhsY, const int rhsY, const int mapMatrixWidth);

void LandDataManager_KillLoadTasks(LandDataManager *landDataMan, const u8 index);

void MapLazyLoader_KillTasks(MapLazyLoader *loader);

void LandData_CalculateLoadedMapMatrixIndexes(const int trackedTargetTileX, const int trackedTargetTileZ, const int mapMatrixWidth, const int mapMatrixHeight, const int mapMatrixWidthTiles, int *loadedMapMatrixIndexes);

void LandDataManager_NewLoadedMaps(LandDataManager *landDataMan);

void LandDataManager_DistortionWorldNewLoadedMapsWithoutAttributesAndModel(LandDataManager *landDataMan);

void LandDataManager_NewLoadedMapsWithoutAttributes(LandDataManager *landDataMan);

void LandDataManager_InitLoadedMapsWithoutAttributes(LandDataManager *landDataMan);

void LandDataHeader_Load(NARC *landDataNARC, const int landDataID, LandDataHeader *landDataHeader);

void LandDataManager_LazyLoad(const u8 index, AreaDataManager *const areaDataMan, const MapMatrix *mapMatrix, const int mapMatrixWidth, const int mapMatrixHeight, LandDataManager *landDataMan, MapLazyLoader *loader);

void LandDataManager_LazyLoadWithoutAttributes(const u8 index, AreaDataManager *const areaDataMan, const MapMatrix *mapMatrix, const int mapMatrixWidth, const int mapMatrixHeight, LandDataManager *landDataMan, MapLazyLoader *loader);

void LandDataManager_LazyLoadWithoutAttributesAndProps(const u8 index, const AreaDataManager *areaDataMan, const MapMatrix *mapMatrix, const int mapMatrixWidth, const int mapMatrixHeight, LandDataManager *landDataMan, MapLazyLoader *loader);

void LandDataManager_Load(const int mapMatrixIndex, const u8 loadedMapIndex, AreaDataManager *const areaDataMan, const MapMatrix *mapMatrix, const int mapMatrixWidth, const int mapMatrixHeight, const BOOL isOutdoorsLighting, const LandDataManager *landDataMan);

void LandDataManager_LoadWithoutAttributes(const int mapMatrixIndex, const u8 loadedMapIndex, AreaDataManager *const areaDataMan, const MapMatrix *mapMatrix, const int mapMatrixWidth, const int mapMatrixHeight, const BOOL isOutdoorsLighting, LandDataManager *landDataMan);

void LandDataManager_LoadWithoutModel(const int mapMatrixIndex, const u8 loadedMapIndex, AreaDataManager *const areaDataMan, const MapMatrix *mapMatrix, const int mapMatrixWidth, const int mapMatrixHeight, const BOOL isOutdoorsLighting, LandDataManager *landDataMan);

BOOL LandDataManager_LazyLoadFinished(const MapLoadTasksState *tasksState);

BOOL LandDataManager_SetMapsToLazyLoaderManager(LandDataManager *landDataMan, const int firstMapMatrixIndex, const int secondMapMatrixIndex, const u8 firstQuadrantToLoad, const u8 secondQuadrantToLoad, const u8 lazyLoaderManIndex, const u8 trackedTargetDirection);

void LandDataManager_Tick(FieldSystem *fieldSystem, LandDataManager *landDataMan)
{
    MapLazyLoader *activeLazyLoader = &landDataMan->mapLazyLoaderMan[landDataMan->activeLazyLoaderManIndex].loader;
    MapLazyLoaderTrackedTarget *trackedTarget = &landDataMan->lazyLoaderTrackedTarget;

    // Here, we check for movements from the tracked target and start lazy loading maps if necessary.
    if (trackedTarget->tracking == TRUE) {
        if (trackedTarget->moving) {
            GF_ASSERT(*trackedTarget->lowerMovementCoord <= *trackedTarget->higherMovementCoord);

            if (*trackedTarget->higherMovementCoord - *trackedTarget->lowerMovementCoord >= MAP_OBJECT_TILE_SIZE) {
                // The tracked target has finished moving a tile.
                int trackedTargetTileX, trackedTargetTileZ;

                LandData_ObjectPosToTilePos(trackedTarget->position->x, trackedTarget->position->z, &trackedTargetTileX, &trackedTargetTileZ);
                LandDataManager_UpdateTrackedTargetValues(trackedTargetTileX, trackedTargetTileZ, landDataMan);

                trackedTarget->prevPosition = *trackedTarget->position;

                if (trackedTarget->prevPosition.z % (MAP_OBJECT_TILE_SIZE / 2) != 0) {
                    if (CommManager_SetCommError(COMM_ERROR_RESET_SAVEPOINT)) {
                        return;
                    }
                }

                GF_ASSERT(trackedTarget->prevPosition.z % (MAP_OBJECT_TILE_SIZE / 2) == 0);

                trackedTarget->moving = FALSE;
                trackedTarget->higherMovementCoord = NULL;
                trackedTarget->lowerMovementCoord = NULL;
            }
        } else {
            if (trackedTarget->prevPosition.x != trackedTarget->position->x && trackedTarget->prevPosition.z != trackedTarget->position->z) {
                GF_ASSERT(FALSE);
            } else if (trackedTarget->prevPosition.x != trackedTarget->position->x || trackedTarget->prevPosition.z != trackedTarget->position->z) {
                // The tracked target has started moving: check in which direction it is moving,
                // and start lazy loading the next maps in that direction if necessary.
                trackedTarget->moving = TRUE;

                if (trackedTarget->prevPosition.x != trackedTarget->position->x) {
                    if (trackedTarget->prevPosition.x > trackedTarget->position->x) {
                        trackedTarget->higherMovementCoord = &trackedTarget->prevPosition.x;
                        trackedTarget->lowerMovementCoord = &trackedTarget->position->x;
                        trackedTarget->movingDirection = DIRECTION_WEST;
                    } else {
                        trackedTarget->higherMovementCoord = &trackedTarget->position->x;
                        trackedTarget->lowerMovementCoord = &trackedTarget->prevPosition.x;
                        trackedTarget->movingDirection = DIRECTION_EAST;
                    }

                    if (trackedTarget->prevPosition.x % (MAP_OBJECT_TILE_SIZE / 2) != 0) {
                        if (CommManager_SetCommError(COMM_ERROR_RESET_SAVEPOINT)) {
                            return;
                        }
                    }

                    GF_ASSERT(trackedTarget->prevPosition.x % (MAP_OBJECT_TILE_SIZE / 2) == 0);
                } else {
                    if (landDataMan->lazyLoaderTrackedTarget.prevPosition.z > landDataMan->lazyLoaderTrackedTarget.position->z) {
                        trackedTarget->higherMovementCoord = &trackedTarget->prevPosition.z;
                        trackedTarget->lowerMovementCoord = &trackedTarget->position->z;
                        trackedTarget->movingDirection = DIRECTION_NORTH;
                    } else {
                        trackedTarget->higherMovementCoord = &trackedTarget->position->z;
                        trackedTarget->lowerMovementCoord = &trackedTarget->prevPosition.z;
                        trackedTarget->movingDirection = DIRECTION_SOUTH;
                    }

                    if (trackedTarget->prevPosition.z % (MAP_OBJECT_TILE_SIZE / 2) != 0) {
                        if (CommManager_SetCommError(COMM_ERROR_RESET_SAVEPOINT)) {
                            return;
                        }
                    }

                    GF_ASSERT(trackedTarget->prevPosition.z % (MAP_OBJECT_TILE_SIZE / 2) == 0);
                }

                LandDataManager_CheckLazyLoadNextMapPair(trackedTarget->movingDirection, landDataMan);
            }
        }
    }

    // Here, we run the logic for lazy loading maps.
    switch (landDataMan->lazyLoaderSubTask) {
    case LAZY_LOADER_SUBTASK_LOAD_MAP:
        if (landDataMan->mapQuadrantsToCancelLazyLoad[activeLazyLoader->quadrants[activeLazyLoader->nextIndexToLoad]] != TRUE) {
            landDataMan->mapLoadFns->lazyLoad(activeLazyLoader->nextIndexToLoad, landDataMan->areaDataMan, landDataMan->mapMatrix, landDataMan->mapMatrixWidth, landDataMan->mapMatrixHeight, landDataMan, activeLazyLoader);
        }

        activeLazyLoader->nextIndexToLoad++;
        landDataMan->lazyLoaderSubTask = LAZY_LOADER_SUBTASK_FINISH_MAP_LOAD;

        break;

    case LAZY_LOADER_SUBTASK_FINISH_MAP_LOAD:
        if (landDataMan->mapQuadrantsToCancelLazyLoad[activeLazyLoader->quadrants[activeLazyLoader->nextIndexToLoad - 1]] == TRUE) {
            MapLazyLoader_KillTasks(activeLazyLoader);
            landDataMan->mapQuadrantsToCancelLazyLoad[activeLazyLoader->quadrants[activeLazyLoader->nextIndexToLoad - 1]] = FALSE;
        }

        if (activeLazyLoader->nextIndexToLoad <= MAP_LAZY_LOADER_SLOT_COUNT && LandDataManager_LazyLoadFinished(&activeLazyLoader->mapLoadTasksState) == TRUE) {
            if (activeLazyLoader->nextIndexToLoad >= MAP_LAZY_LOADER_SLOT_COUNT) {
                activeLazyLoader->available = TRUE;
            } else {
                landDataMan->lazyLoaderSubTask = LAZY_LOADER_SUBTASK_LOAD_MAP;
            }

            if (activeLazyLoader->loadSlots[activeLazyLoader->nextIndexToLoad - 1]->valid == TRUE) {
                NNSG3dResMdlSet *mapModelSet = NNS_G3dGetMdlSet(activeLazyLoader->loadSlots[activeLazyLoader->nextIndexToLoad - 1]->mapModelFile);
                /* the D/P NitroSystem NNS_G3dGetMdlByIdx(set, 0): no NULL / bounds checks */
                NNSG3dResDictEntryHeader *mdlEntries = (NNSG3dResDictEntryHeader *)((u8 *)&mapModelSet->dict + mapModelSet->dict.ofsEntry);
                NNSG3dResMdl *mapModel = (NNSG3dResMdl *)((u8 *)mapModelSet + ((NNSG3dResDictMdlSetData *)mdlEntries->data)->offset);

                if (AreaDataManager_IsOutdoorsLighting(landDataMan->areaDataMan) == TRUE) {
                    AreaLight_UseGlobalModelAttributes(mapModel);
                }
            }

            if (landDataMan->mapLoadedCb != NULL) {
                const int loadedMapMatrixIndex = activeLazyLoader->loadSlots[activeLazyLoader->nextIndexToLoad - 1]->mapMatrixIndex;

                if (0 <= loadedMapMatrixIndex && loadedMapMatrixIndex < landDataMan->mapMatrixWidth * landDataMan->mapMatrixHeight) {
                    landDataMan->mapLoadedCb(landDataMan->mapLoadedCbUserData, activeLazyLoader->loadSlots[activeLazyLoader->nextIndexToLoad - 1]->mapMatrixIndex, activeLazyLoader->loadSlots[activeLazyLoader->nextIndexToLoad - 1]->mapPropManager);
                }
            }
        }

        break;

    case LAZY_LOADER_SUBTASK_IDLE:
        break;

    case LAZY_LOADER_SUBTASK_GRACEFUL_SHUTDOWN:
        if (LandDataManager_LazyLoadFinished(&activeLazyLoader->mapLoadTasksState) == TRUE) {
            landDataMan->runningLazyLoaderManCount = 0;
        }

        break;
    }

    if (landDataMan->runningLazyLoaderManCount == 0) {
        landDataMan->activeLazyLoaderManIndex = 0;
        landDataMan->nextLazyLoaderManIndex = 0;
        landDataMan->lazyLoaderSubTask = LAZY_LOADER_SUBTASK_IDLE;
        return;
    }

    // Here, we retire the active lazy loader if it has finished loading maps.
    if (LandDataManager_IsActiveLazyLoaderAvailable(landDataMan) == TRUE) {
        landDataMan->mapLazyLoaderMan[landDataMan->activeLazyLoaderManIndex].loading = FALSE;

        LandDataManager_ResetMapQuadrantsToCancelLazyLoad(landDataMan);

        landDataMan->runningLazyLoaderManCount--;
        landDataMan->activeLazyLoaderManIndex = (landDataMan->activeLazyLoaderManIndex + 1) % MAP_LAZY_LOADER_MANAGER_COUNT;

        if (landDataMan->runningLazyLoaderManCount != 0) {
            landDataMan->lazyLoaderSubTask = LAZY_LOADER_SUBTASK_LOAD_MAP;
        } else {
            landDataMan->activeLazyLoaderManIndex = 0;
            landDataMan->nextLazyLoaderManIndex = 0;
            landDataMan->lazyLoaderSubTask = LAZY_LOADER_SUBTASK_IDLE;
        }

        if (landDataMan->lazyLoaderPending.pending == TRUE) {
            landDataMan->lazyLoaderPending.pending = FALSE;

            LandDataManager_CancelMapQuadrantsToLazyLoad(landDataMan->lazyLoaderPending.trackedTargetDirection, landDataMan);
            LandDataManager_QueueLazyLoadPendingMaps(landDataMan);
        }
    }
}

void LandDataManager_QueueLazyLoadMapPair(const int firstMapMatrixIndex, const int secondMapMatrixIndex, const u8 firstQuadrantToLoad, const u8 secondQuadrantToLoad, const u8 trackedTargetDirection, LandDataManager *landDataMan);

void LandDataManager_ResetLoadedMap(const u8 index, LandDataManager *landDataMan);

void LandDataManager_PrepareLoadingNextMapPair(const u8 firstResetLoadedMap, const u8 secondResetLoadedMap, const u8 firstKeptLoadedMap, const u8 secondKeptLoadedMap, LandDataManager *landDataMan);

void LandDataManager_QueueLazyLoadNextMapPair(const int trackedTargetMapMatrixIndex, const u8 trackedTargetDirection, LandDataManager *landDataMan);

void LandDataManager_RenderLoadedMap(const u8 index, const LandDataManager *landDataMan, ModelAttributes *const modelAttrs);

int LandData_CalculateMapMatrixIndex(const u32 tileIndex, const int mapMatrixWidth, const int mapMatrixWidthTiles);

int LandData_CalculateTileIndex(const int tileX, const int tileZ, const int mapMatrixWidthTiles);

u32 LandData_CalculateMapMatrixIndexU32(const u32 tileIndex, const int mapMatrixWidth, const int mapMatrixWidthTiles);

u8 LandData_GetOppositeQuadrant(const u8 quadrant);

u32 LandData_CalculateNextTileIndex(const u8 trackedTargetDirection, const int mapMatrixHeight, const int mapMatrixWidthTiles, const int trackedTargetTileIndex);

u8 LandData_CalculateNextQuadrant(const u8 direction, const int quadrant);

void LandData_CalculateNextOppositeQuadrant(const u8 direction, const int quadrant, u8 *oppositeQuadrant);

u8 LandData_GetOppositeDirection(const u8 direction);

BOOL LandDataManager_FindCancellableLazyLoaderManager(const u8 trackedTargetDirection, const LandDataManager *landDataMan, u8 *managerIndex);

BOOL LandDataManager_SetPendingMapsToNextLazyLoaderManager(LandDataManager *landDataMan);

void LandDataManager_QueueLazyLoadPendingMaps(LandDataManager *landDataMan);

BOOL LandDataManager_IsActiveLazyLoaderAvailable(const LandDataManager *landDataMan);

void LandDataManager_ResetMapQuadrantsToCancelLazyLoad(LandDataManager *landDataMan);

void LandDataManager_CancelMapQuadrantsToLazyLoad(const u8 trackedTargetDirection, LandDataManager *landDataMan);

void LandDataManager_InitAndLoad(LandDataManager *landDataMan, const int trackedTargetTileX, const int trackedTargetTileZ, const int mapMatrixWidthTiles);

void LandDataManager_InitAndLoadWithoutAttributes(LandDataManager *landDataMan, const int trackedTargetTileX, const int trackedTargetTileZ, const int mapMatrixWidthTiles);

void LandDataManager_InitMapLazyLoader(LandDataManager *landDataMan);

void LandDataManager_UpdateTrackedTargetValues(const int trackedTargetTileX, const int trackedTargetTileZ, LandDataManager *landDataMan);

void LandDataManager_CalculateRenderingPosition(const int mapMatrixIndex, const int mapMatrixWidth, const MapMatrix *mapMatrix, VecFx32 *position);

LandDataManager *LandDataManager_New(MapMatrix *mapMatrix, AreaDataManager *areaDataMan, MapPropAnimationManager *mapPropAnimMan, const BOOL skipAttributes);

void LandDataManager_InitialLoad(LandDataManager *landDataMan, const int playerTileX, const int playerTileZ);

void LandDataManager_CheckLazyLoadNextMapPair(const u8 trackedTargetDirection, LandDataManager *landDataMan);

void LandDataManager_RenderLoadedMaps(const LandDataManager *landDataMan, ModelAttributes *const modelAttrs);

void LandData_ObjectPosToTilePos(fx32 objectPositionX, fx32 objectPositionZ, int *tileX, int *tileZ);

void LandDataManager_End(LandDataManager *landDataMan);

void LandDataManager_FreeNARCAndLoadedMapBuffers(LandDataManager *landDataMan);

BOOL LandDataManager_HasEnded(const LandDataManager *landDataMan);

void LandDataManager_TrackTarget(VecFx32 const *position, LandDataManager *landDataMan);

void LandDataManager_ForgetTrackedTarget(LandDataManager *landDataMan);

void LandDataManager_GetLoadedMapPropManager(const u8 index, const LandDataManager *landDataMan, MapPropManager **mapPropMan);

u8 LandDataManager_GetTrackedTargetLoadedMapsQuadrant(const LandDataManager *landDataMan);

u8 LandDataManager_CalculateMapQuadrantOfTile(const u32 tileIndex, const int mapMatrixWidthTiles);

u8 LandDataManager_GetRelativeLoadedMapsQuadrant(const int mapMatrixIndex, const u8 unused1, const LandDataManager *landDataMan);

int LandDataManager_GetLoadedMapMatrixIndex(const LandDataManager *landDataMan, const u8 loadedMapIndex);

BOOL LandDataManager_GetRelativeLoadedMapsQuadrantOfTile(const LandDataManager *landDataMan, const int tileX, const int tileZ, u8 *result);

const BDHC *LandDataManager_GetLoadedMapBDHC(const LandDataManager *landDataMan, const u8 loadedMapIndex);

u16 const *LandDataManager_GetLoadedMapTerrainAttributes(const LandDataManager *landDataMan, const u8 loadedMapIndex);

void LandDataManager_SetMapLoadedCallback(LandDataManager *landDataMan, MapLoadedCallback mapLoadedCb, void *cbUserData);

void LandDataManager_KillLoadMapModel(SysTask *sysTask);

void LandDataManager_LazyLoadMapModelTask(SysTask *sysTask, void *sysTaskParam);

SysTask *LandDataManager_LazyLoadMapModel(NARC *landDataNARC, const int mapModelDataSize, NNSG3dRenderObj *mapRenderObj, NNSG3dResFileHeader **mapModelFile, NNSG3dResTex *mapTexture, BOOL *loadedMapValid, BOOL *loadTaskRunning);

NNSG3dResMdl *LandDataManager_LoadMapModel(NARC *landDataNARC, const int mapModelFileSize, NNSG3dRenderObj *mapRenderObj, NNSG3dResFileHeader **mapModelFile, NNSG3dResTex *mapTexture);

NARC *LandDataManager_GetLandDataNARC(LandDataManager *landDataMan);

LandDataManager *LandDataManager_DistortionWorldNew(MapMatrix *mapMatrix, AreaDataManager *areaDataMan, NARC *landDataNARC);

void LandDataManager_DistortionWorldInit(LandDataManager *landDataMan, MapMatrix *mapMatrix, AreaDataManager *areaDataMan, NARC *landDataNARC);

void LandDataManager_DistortionWorldEnd(LandDataManager *landDataMan);

void LandDataManager_DistortionWorldInitLoadedMapPropManagers(LandDataManager *landDataMan);

void LandDataManager_DistortionWorldFreeLoadedMapBuffers(LandDataManager *landDataMan);

void LandDataManager_DistortionWorldInitialLoad(LandDataManager *landDataMan, const int playerTileX, const int playerTileZ);

void LandDataManager_DistortionWorldInitAndLoad(LandDataManager *landDataMan, const int trackedTargetTileX, const int trackedTargetTileZ, const int unused3, const int unused4, const int mapMatrixWidthTiles);

void LandDataManager_DistortionWorldInitLoadedMaps(LandDataManager *landDataMan, const int trackedTargetTileX, const int trackedTargetTileZ, int *loadedMapMatrixIndexes);

void LandDataManager_DistortionWorldLoadAndInvalidate(LandDataManager *landDataMan, int loadedMapIndex, int mapMatrixIndex);

void LandDataManager_DistortionWorldLoad(const int mapMatrixIndex, const u8 loadedMapIndex, const AreaDataManager *areaDataMan, const MapMatrix *mapMatrix, const int mapMatrixWidth, const int mapMatrixHeight, const BOOL isOutdoorsLighting, LandDataManager *landDataMan);

void LandDataManager_DistortionWorldRenderInactiveFloor(const LandDataManager *landDataMan, const ModelAttributes *modelAttrs);

void LandDataManager_DistortionWorldRenderNextFloorMap(const u8 index, const LandDataManager *landDataMan, const ModelAttributes *modelAttrs);

void LandDataManager_DistortionWorldEndWithoutFreeing(LandDataManager *landDataMan);

void LandDataManager_DistortionWorldPrepareNextFloor(MapMatrix *mapMatrix, AreaDataManager *areaDataMan, LandDataManager *src, LandDataManager *dest, const int trackedTargetTileX, const int trackedTargetTileZ);

void LandDataManager_DistortionWorldPreparePreviousFloor(LandDataManager *dest, LandDataManager *src);

void LandDataManager_DistortionWorldTick(FieldSystem *fieldSystem, LandDataManager *landDataMan);

void LandDataManager_DistortionWorldInitWithoutNARC(LandDataManager *landDataMan, MapMatrix *mapMatrix, AreaDataManager *areaDataMan);

void LandDataManager_DistortionWorldInvalidateLoadedMaps(LandDataManager *landDataMan, const int trackedTargetTileX, const int trackedTargetTileZ, int *loadedMapMatrixIndexes);

void LandDataManager_DistortionWorldLoadEntire(LandDataManager *landDataMan, int loadedMapIndex, int mapMatrixIndex);

void LandDataManager_DistortionWorldSetOffsets(LandDataManager *landDataMan, int offsetTileX, int offsetAltitude, int offsetTileZ);

void LandDataManager_SetInDistortionWorld(LandDataManager *landDataMan, BOOL inDistortionWorld);

int LandDataManager_GetOffsetTileX(const LandDataManager *landDataMan);

int LandDataManager_GetOffsetTileZ(const LandDataManager *landDataMan);

void LandDataManager_GetOffset(const LandDataManager *landDataMan, VecFx32 *offset);

void LandDataManager_SetSkipMapProps(LandDataManager *landDataMan, BOOL skipMapProps);

void LandDataManager_SetMapMatrix(LandDataManager *landDataMan, MapMatrix *mapMatrix);

void LandDataManager_SetLoadedMapValid(LandDataManager *landDataMan, int index, BOOL valid);

void LandDataManager_DistortionWorldUpdateTrackedTargetValues(LandDataManager *landDataMan, int trackedTargetTileX, int trackedTargetTileZ);
