#include "underground/spheres.h"

#include <nitro.h>
#include <string.h>

#include "generated/game_records.h"
#include "generated/sphere_types.h"

#include "field/field_system.h"
#include "overlay005/ov5_021F575C.h"
#include "underground/manager.h"
#include "underground/menus.h"
#include "underground/mining.h"
#include "underground/text_printer.h"

#include "comm_player_manager.h"
#include "communication_system.h"
#include "coordinates.h"
#include "field_system.h"
#include "game_records.h"
#include "heap.h"
#include "message.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system_flags.h"
#include "terrain_collision_manager.h"
#include "underground.h"
#include "vars_flags.h"

#include "res/text/bank/underground_common.h"

typedef struct BuriedSphere {
    u16 x;
    u16 z;
    u8 initialSize;
    u8 growth;
    u8 type;
} BuriedSphere;

typedef struct SphereRadarContext {
    u8 unused;
    u16 timer;
} SphereRadarContext;

typedef struct SpheresEnv {
    BuriedSphere buriedSpheres[MAX_BURIED_SPHERES];
    BuriedSphere *buriedSpheresByCoordinates[MAX_BURIED_SPHERES];
    u8 padding[16];
    SysTask *sphereRadarTask;
    SphereRadarContext *sphereRadarContext;
    FieldSystem *fieldSystem;
    u8 retrievedSpheres[MAX_CONNECTED_PLAYERS];
    int sparkleTimer;
    u8 padding2[2];
    u8 disableBuriedSphereSparkles;
} SpheresEnv;

void Spheres_RemoveBuriedSphere(BuriedSphere *sphere);
void Spheres_AddBuriedSphere(BuriedSphere *sphere);
void Spheres_AddBuriedSphereToCoordinatesOrdering(BuriedSphere *sphere);

extern SpheresEnv *spheresEnv;

void Spheres_ResumeFieldSystem(int unused);

void Spheres_PrintSphereGrowth(int growth);

void SpheresEnv_Init(void *dest, FieldSystem *fieldSystem);

void Spheres_SaveBuriedSpheres(void);

int SpheresEnv_Size(void);

void Spheres_DisableBuriedSphereSparkles(void);

void Spheres_EnableBuriedSphereSparkles(void);

void SpheresEnv_Free(void);

void Spheres_AdvanceBuriedSphereSparkleTimer(void);

CoordinatesU16 *Spheres_GetCoordinatesOfBuriedSphereAtOrderedIndex(CoordinatesU16 *coordinates, int index);

void Spheres_AddBuriedSphereToCoordinatesOrdering(BuriedSphere *sphere);

void Spheres_RecalculateCoordinatesOrdering(BuriedSphere *unused);

BuriedSphere *Spheres_FindEmptyBuriedSphereSlot(BuriedSphere *spherePtr);

BuriedSphere *Spheres_Dummy(BuriedSphere *sphere);

BuriedSphere *Spheres_GetBuriedSphereAtCoordinates(int x, int z);

void Spheres_ProcessRetrieveBuriedSphereRequest(int unused, int unused2, void *data, void *unused3);

void TouchRadarSearch_Init(TouchRadarSearchContext *ctx, int radius);

BOOL TouchRadarSearch_GetNextCoords(TouchRadarSearchContext *ctx, CoordinatesS16 *out);

void Spheres_TryBurySphere(enum SphereType sphereType, int sphereSize, int x, int z);

void Spheres_RemoveBuriedSphere(BuriedSphere *sphere);

void Spheres_AddBuriedSphere(BuriedSphere *sphere);

BOOL Spheres_IsMiningItemSphere(int miningItemID);

BOOL Spheres_IsBuriedSphereAtCoordinates(int x, int z);

int Spheres_GetBuriedSphereXCoordAtIndex(int index);

int Spheres_GetBuriedSphereZCoordAtIndex(int index);

BOOL Spheres_GetQueuedMessage(String *dest);

int Spheres_SpawnMiningSpotsNearBuriedSpheres(MATHRandContext16 *rand);

void SphereRadar_TimerTask(SysTask *sysTask, void *data);

void SphereRadar_Start(void)
{
    GF_ASSERT(!spheresEnv->sphereRadarContext);
    GF_ASSERT(!spheresEnv->sphereRadarTask);

    SphereRadarContext *ctx = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(SphereRadarContext));
    MI_CpuFill8(ctx, 0, sizeof(SphereRadarContext));
    ctx->timer = MAX_BURIED_SPHERES;

    spheresEnv->sphereRadarContext = ctx;
    spheresEnv->sphereRadarTask = SysTask_Start(SphereRadar_TimerTask, ctx, 100);
}

void SphereRadar_Exit(void)
{
    if (spheresEnv->sphereRadarTask) {
        SysTask_Done(spheresEnv->sphereRadarTask);
        Heap_Free(spheresEnv->sphereRadarContext);

        spheresEnv->sphereRadarTask = NULL;
        spheresEnv->sphereRadarContext = NULL;
    }
}

int SphereRadar_GetXCoordOfBuriedSphere(int radarIndex)
{
    if (spheresEnv && spheresEnv->sphereRadarContext) {
        // bug: only the first 66 buried spheres can show up on the radar
        int index = spheresEnv->sphereRadarContext->timer / 2;
        index = (index + radarIndex) % MAX_BURIED_SPHERES;

        return Spheres_GetBuriedSphereXCoordAtIndex(index);
    }

    return 0;
}

int SphereRadar_GetZCoordOfBuriedSphere(int radarIndex)
{
    if (spheresEnv && spheresEnv->sphereRadarContext) {
        // bug: only the first 66 buried spheres can show up on the radar
        int index = spheresEnv->sphereRadarContext->timer / 2;
        index = (index + radarIndex) % MAX_BURIED_SPHERES;

        return Spheres_GetBuriedSphereZCoordAtIndex(index);
    }

    return 0;
}
