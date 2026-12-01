#include "global.h"

#include "overlay_112_pokewalker_app.h"

typedef int (*UnkFunc_ov112_021EC520)(Ov112PokewalkerApp *work, void *self, int offset, int r3);

extern UnkFunc_ov112_021EC520 ov112_021FF7CC[];
void ov112_021EA864(void *arg0);

int ov112_021EC520(Ov112PokewalkerApp *work, int r1, int r2, int r3);

int ov112_021EC520(Ov112PokewalkerApp *work, int r1, int r2, int r3) {
    int offset = work->unk_8 * 4;
    UnkFunc_ov112_021EC520 func = ov112_021FF7CC[work->unk_8];
    work->unk_8 = func(work, (void *)func, offset, r3);
    if (work->unk_8 == 0x43) {
        work->unk_8 = 0;
        return 3;
    }
    ov112_021EA864(work);
    return 2;
}
