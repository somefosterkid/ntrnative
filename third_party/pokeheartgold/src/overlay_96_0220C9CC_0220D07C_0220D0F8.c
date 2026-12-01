#include "global.h"

#include "overlay_96_ov96rival.h"

void ov96_0220D0F8(Ov96Rival *p);

void ov96_0220D0F8(Ov96Rival *p) {
    Ov96RivalStat *s = &p->statBits[p->idx];
    p->bit9 = 0;
    p->timer = 0;
    p->key = 0;
    s->cur = 10;
}
