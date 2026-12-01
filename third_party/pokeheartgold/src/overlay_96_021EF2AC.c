#include "global.h"

#include "pokeathlon/pokeathlon.h"

#include "save_vars_flags.h"

BOOL ov96_021EF2AC(PokeathlonCourseData *arg0);

BOOL ov96_021EF2AC(PokeathlonCourseData *data) {
    return Save_VarsFlags_CheckFlagInArray(Save_VarsFlags_Get(PokeathlonCourse_GetSaveData(data)), 0xEFU);
}
