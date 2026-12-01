#include "global.h"

#include "pokeathlon/pokeathlon.h"
#include "overlay_96_ov96_rd_obj.h"

#if defined(SDK_PORT) || defined(NONMATCHING)
void ov96_021E8228(PokeathlonCourseData *, u32, u32, s32, s32);
#else
void ov96_021E8228(PokeathlonCourseData *, u8, u8, s32, s32);
#endif

void ov96_02218578(void *, s32);


void ov96_02219030(Ov96RdObj *p);

void ov96_02219030(Ov96RdObj *p) {
    Ov96RdObj *o;
    s32 n;

    p->timer5B = 60;
    p->timer58 = 0;
    o = p->link;
    if (o == NULL) {
        n = p->cnt - 10;
        if (n < 0) {
            n = 0;
        }
        p->cnt = n;
        ov96_021E8228(p->data, p->d, p->e, 8, 1);
    } else {
        n = o->cnt + 10;
        if (n > 200) {
            n = 200;
        }
        o->cnt = n;
        ov96_021E8228(o->data, o->d, o->e, 3, 1);
        p->link = NULL;
    }
    ov96_021E8228(p->data, p->d, p->e, 5, 1);
    ov96_021E8228(p->data, p->d, p->e, 1, 1);
    ov96_02218578(p, 3);
}
