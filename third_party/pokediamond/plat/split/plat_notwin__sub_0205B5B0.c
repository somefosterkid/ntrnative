/* sub_0205B5B0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "map_object.h"
#include "sound_playback.h"
#include "struct_decls/map_object.h"

#include "../notwin/sub_0205B5B0.h"

void MapObject_StepDir(MapObject *mapObj, int facing);
void MapObject_UpdateCoords(MapObject *mapObj);
void MapObject_SetFlagsBits(MapObject *mapObj, u32 bits);
void MapObject_SetOrQueueFacing(MapObject *mapObj, int facing);
void MapObject_IncrementMovementStep(MapObject *mapObj);

void sub_0205B5B0(MapObject *mapObj, int facing, fx32 distance, s16 duration, u16 moveParam, s16 param5, u16 param6)
{
    JumpMovementData *data = MapObject_InitMovementData(mapObj, sizeof(JumpMovementData));

    data->facing = facing;
    data->distance = distance;
    data->duration = duration;
    data->unk_0E = moveParam;
    data->unk_0F = param5;
    data->unk_08 = param6;

    if (distance == 0) {
        MapObject_UpdateCoords(mapObj);
    } else {
        MapObject_StepDir(mapObj, facing);
    }

    MapObject_SetFlagsBits(mapObj, 0x10004);
    MapObject_SetOrQueueFacing(mapObj, facing);
    sub_02062A0C(mapObj, moveParam);
    MapObject_IncrementMovementStep(mapObj);
    Sound_PlayEffect(0x60B);
}
