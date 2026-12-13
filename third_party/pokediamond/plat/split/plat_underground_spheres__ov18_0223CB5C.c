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

void Spheres_ResumeFieldSystem(int unused)
{
    CommPlayerMan_ResumeFieldSystem();
}

void Spheres_PrintSphereGrowth(int growth)
{
    if (growth > 0) {
        UndergroundTextPrinter_SetTwoDigitNumberWithIndex(UndergroundMan_GetCommonTextPrinter(), 0, growth);
        UndergroundTextPrinter_PrintText(UndergroundMan_GetCommonTextPrinter(), UndergroundCommon_Text_ItsSizeGrewBiggerBy, TRUE, Spheres_ResumeFieldSystem);
    } else {
        Spheres_ResumeFieldSystem(growth);
    }
}

void SpheresEnv_Init(void *dest, FieldSystem *fieldSystem)
{
    if (spheresEnv) {
        return;
    }

    spheresEnv = dest;
    MI_CpuFill8(spheresEnv, 0, sizeof(SpheresEnv));
    spheresEnv->fieldSystem = fieldSystem;

    Underground *underground = SaveData_GetUnderground(FieldSystem_GetSaveData(fieldSystem));

    for (int i = 0; i < MAX_BURIED_SPHERES; i++) {
        spheresEnv->buriedSpheres[i].type = Underground_GetBuriedSphereTypeAtIndex(underground, i);
        spheresEnv->buriedSpheres[i].x = Underground_GetBuriedSphereXCoordAtIndex(underground, i);
        spheresEnv->buriedSpheres[i].z = Underground_GetBuriedSphereZCoordAtIndex(underground, i);
        spheresEnv->buriedSpheres[i].initialSize = Underground_GetBuriedSphereInitialSizeAtIndex(underground, i);
        spheresEnv->buriedSpheres[i].growth = Underground_GetBuriedSphereGrowthAtIndex(underground, i);

        if (spheresEnv->buriedSpheres[i].type != SPHERE_NONE) {
            Spheres_AddBuriedSphereToCoordinatesOrdering(&spheresEnv->buriedSpheres[i]);
        }
    }
}

void Spheres_SaveBuriedSpheres(void)
{
    Underground *underground = SaveData_GetUnderground(FieldSystem_GetSaveData(spheresEnv->fieldSystem));

    for (int i = 0; i < MAX_BURIED_SPHERES; i++) {
        Underground_SaveBuriedSphere(underground, spheresEnv->buriedSpheres[i].type, i, spheresEnv->buriedSpheres[i].x, spheresEnv->buriedSpheres[i].z, spheresEnv->buriedSpheres[i].initialSize, spheresEnv->buriedSpheres[i].growth);
    }
}

int SpheresEnv_Size(void)
{
    return sizeof(SpheresEnv);
}

void Spheres_DisableBuriedSphereSparkles(void)
{
    spheresEnv->disableBuriedSphereSparkles = TRUE;
}

void Spheres_EnableBuriedSphereSparkles(void)
{
    spheresEnv->disableBuriedSphereSparkles = FALSE;
}

void SpheresEnv_Free(void)
{
    if (spheresEnv) {
        Heap_Free(spheresEnv);
        spheresEnv = NULL;
    }
}

void Spheres_AdvanceBuriedSphereSparkleTimer(void)
{
    if (spheresEnv->disableBuriedSphereSparkles) {
        return;
    }

    spheresEnv->sparkleTimer++;

    if (spheresEnv->sparkleTimer >= MAX_BURIED_SPHERES * 20) {
        spheresEnv->sparkleTimer = 0;
    }

    if ((spheresEnv->sparkleTimer % 20) == 10) {
        int index = spheresEnv->sparkleTimer / 20;
        int x = Spheres_GetBuriedSphereXCoordAtIndex(index);
        int z = Spheres_GetBuriedSphereZCoordAtIndex(index);

        if (x != 0 && z != 0) {
            ov5_DisplayBuriedSphereSparkle(spheresEnv->fieldSystem, x, z);
        }
    }
}

CoordinatesU16 *Spheres_GetCoordinatesOfBuriedSphereAtOrderedIndex(CoordinatesU16 *coordinates, int index)
{
    if (spheresEnv->buriedSpheresByCoordinates[index] == NULL) {
        return NULL;
    }

    coordinates->x = spheresEnv->buriedSpheresByCoordinates[index]->x;
    coordinates->z = spheresEnv->buriedSpheresByCoordinates[index]->z;

    return coordinates;
}

void Spheres_AddBuriedSphereToCoordinatesOrdering(BuriedSphere *sphere)
{
    CoordinatesU16 coordinates = {
        .x = sphere->x,
        .z = sphere->z
    };

    UndergroundMan_InitCoordsOrderingState(MAX_BURIED_SPHERES, Spheres_GetCoordinatesOfBuriedSphereAtOrderedIndex);

    int index = UndergroundMan_CalcCoordsIndexInsert(&coordinates);

    GF_ASSERT(index < MAX_BURIED_SPHERES);

    for (int i = MAX_BURIED_SPHERES - 1; i > index; i--) {
        spheresEnv->buriedSpheresByCoordinates[i] = spheresEnv->buriedSpheresByCoordinates[i - 1];
    }

    spheresEnv->buriedSpheresByCoordinates[index] = sphere;
}

void Spheres_RecalculateCoordinatesOrdering(BuriedSphere *unused)
{
    MI_CpuClear8(spheresEnv->buriedSpheresByCoordinates, sizeof(u32) * MAX_BURIED_SPHERES);

    for (int i = 0; i < MAX_BURIED_SPHERES; i++) {
        if (spheresEnv->buriedSpheres[i].type != SPHERE_NONE) {
            Spheres_AddBuriedSphereToCoordinatesOrdering(&spheresEnv->buriedSpheres[i]);
        }
    }
}

BuriedSphere *Spheres_FindEmptyBuriedSphereSlot(BuriedSphere *spherePtr)
{
    for (int i = 0; i < MAX_BURIED_SPHERES; i++) {
        if (spherePtr->type == SPHERE_NONE) {
            return spherePtr;
        }

        spherePtr++;
    }

    return NULL;
}

BuriedSphere *Spheres_Dummy(BuriedSphere *sphere)
{
    return sphere;
}

BuriedSphere *Spheres_GetBuriedSphereAtCoordinates(int x, int z)
{
    CoordinatesU16 coordinates = {
        .x = x,
        .z = z
    };

    UndergroundMan_InitCoordsOrderingState(MAX_BURIED_SPHERES, Spheres_GetCoordinatesOfBuriedSphereAtOrderedIndex);

    int index = UndergroundMan_CalcCoordsIndexGet(&coordinates);

    if (index == -1) {
        return NULL;
    }

    return spheresEnv->buriedSpheresByCoordinates[index];
}

void Spheres_ProcessRetrieveBuriedSphereRequest(int unused, int unused2, void *data, void *unused3)
{
    u8 *netID = data;
    int curNetID = CommSys_CurNetId();
    int numberToPrint;

    if (*netID == curNetID) {
        int x = CommPlayer_GetXInFrontOfPlayer(curNetID);
        int z = CommPlayer_GetZInFrontOfPlayer(curNetID);
        BuriedSphere *sphere = Spheres_GetBuriedSphereAtCoordinates(x, z);

        if (sphere) {
            CommPlayerMan_PauseFieldSystem();

            if (UndergroundInventory_TryAddSphere(sphere->type, sphere->initialSize + sphere->growth)) {
                spheresEnv->retrievedSpheres[curNetID] = sphere->type;
                Sound_PlayEffect(SEQ_SE_DP_PIRORIRO2_sseq);
                numberToPrint = MAX_SPHERE_SIZE;

                if (sphere->initialSize + sphere->growth < MAX_SPHERE_SIZE) {
                    numberToPrint = sphere->initialSize + sphere->growth;
                }

                UndergroundTextPrinter_SetTwoDigitNumberWithIndex(UndergroundMan_GetCommonTextPrinter(), 1, numberToPrint);
                UndergroundTextPrinter_SetUndergroundItemNameWithArticleWithIndex(UndergroundMan_GetCommonTextPrinter(), 2, sphere->type);

                numberToPrint = sphere->growth;

                if ((numberToPrint + sphere->initialSize) > MAX_SPHERE_SIZE) {
                    numberToPrint = MAX_SPHERE_SIZE - sphere->initialSize;
                }

                UndergroundTextPrinter_PrintTextWithCallbackParam(UndergroundMan_GetCommonTextPrinter(), UndergroundCommon_Text_YouObtainedSphere, TRUE, Spheres_PrintSphereGrowth, numberToPrint);
                UndergroundTextPrinter_SetDummyField(UndergroundMan_GetCommonTextPrinter());
                Spheres_RemoveBuriedSphere(sphere);
                Spheres_SaveBuriedSpheres();
            } else {
                UndergroundTextPrinter_PrintText(UndergroundMan_GetCommonTextPrinter(), UndergroundCommon_Text_NoRoomForSphere, TRUE, Spheres_ResumeFieldSystem);
            }
        }
    }
}

void TouchRadarSearch_Init(TouchRadarSearchContext *ctx, int radius)
{
    ctx->radius = radius;
    ctx->iterator = 0;
}

BOOL TouchRadarSearch_GetNextCoords(TouchRadarSearchContext *ctx, CoordinatesS16 *out)
{
    int i;
    int iterator = ctx->iterator;
    int x, z;

    for (i = 0; i <= ctx->radius; i++) {
        if (iterator - i * 4 > 0) {
            iterator -= i * 4;
        } else {
            if (iterator != 0) {
                iterator--;
            }

            if (iterator < i * 2) {
                z = i - iterator;
            } else {
                z = iterator - i * 3;
            }

            if (iterator < i) {
                x = iterator;
            } else if (iterator < i * 3) {
                x = i * 3 - (iterator + i);
            } else {
                x = -i + (iterator - i * 3);
            }

            out->x = x;
            out->z = z;
            ctx->iterator++;

            return TRUE;
        }
    }

    return FALSE;
}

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

void SphereRadar_Start(void);

void SphereRadar_Exit(void);

int SphereRadar_GetXCoordOfBuriedSphere(int radarIndex);

int SphereRadar_GetZCoordOfBuriedSphere(int radarIndex);
