#include "unk_0205DFC4.h"

#include <nitro.h>

#include "struct_decls/map_object.h"

#include "field/field_system.h"

#include "field_task.h"
#include "heap.h"
#include "map_object.h"
#include "math_util.h"
#include "party.h"
#include "pokedex.h"
#include "pokemon.h"
#include "savedata.h"

#include "res/text/bank/pokedex_ratings.h"

typedef struct MapObjectShakeData {
    MapObject *mapObj;
    fx32 xOffset;
    fx32 zOffset;
    u16 times;
    u16 degrees;
    u16 speed;
} MapObjectShakeData;

typedef struct MapObjectFlickerData {
    MapObject *mapObj;
    u16 times;
    u16 delay;
    u8 timer;
    u8 hiddenFlag;
} MapObjectFlickerData;

static u8 GetPartnerGameCode(void);
u8 sub_0205E6D8(SaveData *saveData);

u16 GetNumberDigitCount(u32 number);

u16 Item_IsTMHM(u16 item);

u16 Pokedex_GetRatingMessageID_Local(u16 pokemonSeen, u16 reachedEternaCity);

u16 Pokedex_GetRatingMessageID_National(u16 pokemonCaught, u16 playerGender);

u16 SaveData_GetFirstNonEggInParty(SaveData *saveData);

BOOL HasAllLegendaryTitansInParty(SaveData *saveData);

BOOL Task_ShakeMapObject(FieldTask *task)
{
    VecFx32 pos;
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapObjectShakeData *shakeData = FieldTask_GetEnv(task);

    pos.x = FX32_CONST(8);
    pos.z = FX32_CONST(8);
    pos.x = FX_Mul(CalcSineDegrees(shakeData->degrees), shakeData->xOffset);
    pos.z = FX_Mul(CalcSineDegrees(shakeData->degrees), shakeData->zOffset);
    pos.y = 0;

    MapObject_SetSpritePosOffset(shakeData->mapObj, &pos);

    shakeData->degrees += shakeData->speed;

    if (shakeData->degrees >= 360) {
        shakeData->degrees = 0;
        shakeData->times--;
    }

    if (shakeData->times == 0) {
        pos.x = pos.y = pos.z = 0;
        MapObject_SetSpritePosOffset(shakeData->mapObj, &pos);
        Heap_Free(shakeData);
        return TRUE;
    }

    return FALSE;
}

void MapObject_Shake(FieldTask *task, MapObject *mapObj, u16 times, u16 speed, u16 xOffset, u16 zOffset)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapObjectShakeData *shakeData = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(MapObjectShakeData));

    MI_CpuClear8(shakeData, sizeof(MapObjectShakeData));

    shakeData->xOffset = FX32_CONST(xOffset);
    shakeData->zOffset = FX32_CONST(zOffset);
    shakeData->times = times;
    shakeData->speed = speed;
    shakeData->mapObj = mapObj;

    FieldTask_InitCall(fieldSystem->task, Task_ShakeMapObject, shakeData);
}

BOOL Task_FlickerMapObject(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapObjectFlickerData *flickerData = FieldTask_GetEnv(task);

    MapObject_SetHidden(flickerData->mapObj, flickerData->hiddenFlag);

    if (flickerData->timer++ >= flickerData->delay) {
        flickerData->hiddenFlag ^= 1;
        flickerData->timer = 0;

        if (flickerData->times-- == 0) {
            Heap_Free(flickerData);
            return TRUE;
        }
    }

    return FALSE;
}

void MapObject_Flicker(FieldTask *task, MapObject *mapObj, u16 times, u16 delay)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapObjectFlickerData *flickerData = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(MapObjectFlickerData));

    MI_CpuClear8(flickerData, sizeof(MapObjectFlickerData));

    flickerData->times = times;
    flickerData->delay = delay;
    flickerData->mapObj = mapObj;
    flickerData->hiddenFlag = 0;

    FieldTask_InitCall(fieldSystem->task, Task_FlickerMapObject, flickerData);
}
