#include "global.h"

#include "pokeathlon/pokeathlon.h"

#include "overlay_96_ov96hurdle_work.h"

typedef struct Ov96StatTable {
    s32 rows[5][5];
} Ov96StatTable;

void ov96_02206E88(PokeathlonCourseData *data, Ov96StatTable *table, int participant, u8 mon, Ov96HurdleRunner *out);

void ov96_02206E88(PokeathlonCourseData *data, Ov96StatTable *table, int participant, u8 mon, Ov96HurdleRunner *out) {
    PokeathlonMonKinds *e = ov96_021E60D8(data, participant, mon);
    out->mons[mon].skill = (f32)table->rows[0][e->statIdx[0]] / 10.0;
    out->mons[mon].stamina = table->rows[4][e->statIdx[1]];
    out->mons[mon].speed = (f32)table->rows[1][e->statIdx[4]] / 10.0;
    out->mons[mon].power = (f32)table->rows[2][e->statIdx[1]] / 10.0;
    out->mons[mon].jump = table->rows[3][e->statIdx[3]];
}
