/* FieldMapChange_UpdateGameData: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum body, D/P asm)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/fieldmap.h"
#include "field/field_system.h"
#include "field_overworld_state.h"
#include "field_overworld_weather.h"
#include "global/assert.h"
#include "map_header.h"
#include "savedata_misc.h"
#include "script_manager.h"
#include "spawn_locations.h"
#include "system_vars.h"
#include "vars_flags.h"

void FieldMapChange_UpdateGameData(FieldSystem *fieldSystem, BOOL param1)
{
    enum MapHeaderID mapHeaderID = fieldSystem->location->mapHeaderID;
    FieldOverworldState *fieldState = Save_LocalFieldData_Get(fieldSystem->saveData);

    sub_0204AB44(fieldSystem);
    ResetTempFlagsAndVars(fieldSystem);

    if (!param1) {
        sub_020636DC(fieldSystem);
    } else {
        sub_02063684(fieldSystem);
    }

    SystemVars_ResetVsSeeker(Save_VarsFlags_Get(fieldSystem->saveData));

    if (!param1) {
        sub_0204B0F8(fieldSystem);
    }

    if (!param1) {
        sub_02025484(MiscSaveBlock_GetPersistedMapFeatures(fieldSystem->saveData));
    }

    VarsFlags *varsFlags = Save_VarsFlags_Get(fieldSystem->saveData);
    u16 weather = FieldSystem_GetWeather(fieldSystem, mapHeaderID);

    if ((weather == 14 && sub_0205F2C4(varsFlags) == TRUE)
        || (weather == 16 && sub_0205F294(varsFlags) == TRUE)) {
        weather = 0;
    }

    LocalFieldData_SetWeatherType(fieldState, weather);

    if (param1) {
        int cam1 = FieldOverworldState_GetCameraType(fieldState);
        int cam2 = MapHeader_GetCameraType(mapHeaderID);

        GF_ASSERT(cam1 == cam2);
    } else {
        FieldOverworldState_SetCameraType(fieldState, MapHeader_GetCameraType(mapHeaderID));
    }

    if (!param1) {
        u16 warpId = GetMapBlackOutWarpId(mapHeaderID);

        if (warpId != 0) {
            LocalFieldData_SetBlackoutSpawn(fieldState, warpId);
        }
    }

    FieldSystem_RunInitScript(fieldSystem, 2);

    fieldSystem->unk74 = 0;
    fieldSystem->unk76 = 0;
}
