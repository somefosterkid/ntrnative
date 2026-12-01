#include "global.h"

#include "overlay_96_ov96rival.h"

void ov96_0220D0F8(Ov96Rival *p);

void ov96_0220D07C(Ov96Rival *p);

void ov96_0220D07C(Ov96Rival *p) {
    if (p->bit9) {
        p->timer++;
        if (p->timer >= 90) {
            ov96_0220D0F8(p);
        }
    } else if (p->key != 0) {
        p->timer++;
        if (p->timer >= 2) {
            p->timer = 0;
            p->key--;
        }
    }
}
