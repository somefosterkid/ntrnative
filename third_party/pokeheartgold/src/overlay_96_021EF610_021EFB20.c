#include "global.h"

#include "pokeathlon/pokeathlon.h"

#include "screen_fade.h"
#include "overlay_96_unk_struct_ov96_021_ef610.h"

void ov96_021EFB20(PokeathlonCourseData *arg0, s32 arg1);

void ov96_021EFB20(PokeathlonCourseData *data, s32 arg1) {
    UnkStruct_ov96_021EF610 *v0;

    v0 = PokeathlonCourse_GetHeapAllocPtr4(data);
    BeginNormalPaletteFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, 0x7FFFU, 4, 1, v0->unk_C);
    v0->unk_18 = arg1;
}
