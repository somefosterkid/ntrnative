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

void Spheres_RemoveBuriedSphere(BuriedSphere *sphere)
{
    int index = -1, i;

    for (i = 0; i < MAX_BURIED_SPHERES; i++) {
        if (sphere == &spheresEnv->buriedSpheres[i]) {
            index = i;
            break;
        }
    }

    GF_ASSERT(index != -1);

    for (; i < MAX_BURIED_SPHERES - 1; i++) {
        MI_CpuCopy8(&spheresEnv->buriedSpheres[i + 1], &spheresEnv->buriedSpheres[i], sizeof(BuriedSphere));
    }

    spheresEnv->buriedSpheres[MAX_BURIED_SPHERES - 1].type = SPHERE_NONE;
    Spheres_RecalculateCoordinatesOrdering(sphere);
}

void Spheres_AddBuriedSphere(BuriedSphere *sphere)
{
    BuriedSphere *emptySlot = Spheres_FindEmptyBuriedSphereSlot(spheresEnv->buriedSpheres);

    if (emptySlot == NULL) {
        emptySlot = Spheres_Dummy(spheresEnv->buriedSpheres);
        // bug: emptySlot will still be null and this function will fail a gf_assert
        Spheres_RemoveBuriedSphere(emptySlot);

        emptySlot = Spheres_FindEmptyBuriedSphereSlot(spheresEnv->buriedSpheres);
        GF_ASSERT(emptySlot);
    }

    MI_CpuCopy8(sphere, emptySlot, sizeof(BuriedSphere));

    Spheres_AddBuriedSphereToCoordinatesOrdering(emptySlot);
    Spheres_SaveBuriedSpheres();
}

BOOL Spheres_IsMiningItemSphere(int miningItemID)
{
    if (miningItemID != 0 && miningItemID < MINING_SPHERES_MAX) {
        return TRUE;
    }

    return FALSE;
}

BOOL Spheres_IsBuriedSphereAtCoordinates(int x, int z)
{
    if (Spheres_GetBuriedSphereAtCoordinates(x, z)) {
        return TRUE;
    }

    return FALSE;
}

int Spheres_GetBuriedSphereXCoordAtIndex(int index)
{
    if (spheresEnv && (spheresEnv->buriedSpheres[index].type != SPHERE_NONE)) {
        return spheresEnv->buriedSpheres[index].x;
    }

    return 0;
}

int Spheres_GetBuriedSphereZCoordAtIndex(int index)
{
    if (spheresEnv && (spheresEnv->buriedSpheres[index].type != SPHERE_NONE)) {
        return spheresEnv->buriedSpheres[index].z;
    }

    return 0;
}

BOOL Spheres_GetQueuedMessage(String *dest)
{
    int netID;
    StringTemplate *template = NULL;
    String *fmtString = NULL;
    BOOL isMessageQueued = FALSE;

    if (!spheresEnv) {
        return FALSE;
    }

    for (netID = 0; netID < MAX_CONNECTED_PLAYERS; netID++) {
        if (spheresEnv->retrievedSpheres[netID] != SPHERE_NONE) {
            template = StringTemplate_Default(HEAP_ID_FIELD1);
            fmtString = String_Init(100, HEAP_ID_FIELD1);

            StringTemplate_SetUndergroundItemNameWithArticle(template, 2, spheresEnv->retrievedSpheres[netID]);
            StringTemplate_CapitalizeArgAtIndex(template, 2);
            MessageLoader_GetString(UndergroundTextPrinter_GetMessageLoader(UndergroundMan_GetCommonTextPrinter()), UndergroundCommon_Text_ItemWasObtainedExclamationPoint, fmtString);
            StringTemplate_Format(template, dest, fmtString);

            spheresEnv->retrievedSpheres[netID] = SPHERE_NONE;
            isMessageQueued = TRUE;
            break;
        }
    }

    if (fmtString) {
        String_Free(fmtString);
    }

    if (template) {
        StringTemplate_Free(template);
    }

    return isMessageQueued;
}

int Spheres_SpawnMiningSpotsNearBuriedSpheres(MATHRandContext16 *rand)
{
    Underground *underground = SaveData_GetUnderground(FieldSystem_GetSaveData(spheresEnv->fieldSystem));
    int i;

    for (i = 0; i < MAX_BURIED_SPHERES; i++) {
        if (Underground_GetBuriedSphereTypeAtIndex(underground, i) != SPHERE_NONE) {
            int x = Underground_GetBuriedSphereXCoordAtIndex(underground, i);
            int z = Underground_GetBuriedSphereZCoordAtIndex(underground, i);
            Mining_SpawnMiningSpotNearBuriedSphere(x, z, rand);
        }
    }

    return i;
}

void SphereRadar_TimerTask(SysTask *sysTask, void *data);

void SphereRadar_Start(void);

void SphereRadar_Exit(void);

int SphereRadar_GetXCoordOfBuriedSphere(int radarIndex);

int SphereRadar_GetZCoordOfBuriedSphere(int radarIndex);
