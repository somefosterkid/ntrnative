#include "global.h"

#include "heap.h"
#include "overlay_99.h"
#include "overlay_99_pokeathlon_course_record.h"

void ov99_021E5B54(PokeathlonCourseRecord *work, const PokeathlonCourseRecordArgs *args);
BOOL ov99_021E5B70(const PokeathlonCourseRecordArgs *args);

void ov99_021E5B54(PokeathlonCourseRecord *work, const PokeathlonCourseRecordArgs *args) {
    PokeathlonCourseRecordArgs *v0;

    v0 = Heap_Alloc(work->heapId, sizeof(PokeathlonCourseRecordArgs));
    v0->pokeathlon = args->pokeathlon;
    v0->unk4 = args->unk4;
    work->args = v0;
}

BOOL ov99_021E5B70(const PokeathlonCourseRecordArgs *args) {
    return args->unk4;
}
