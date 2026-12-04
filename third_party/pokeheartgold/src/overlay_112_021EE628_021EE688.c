#include "global.h"

#include "overlay_112_pokewalker_app.h"

typedef int (*UnkFunc_ov112_021EE688)(void *work, void *self, int offset, int r3);

extern UnkFunc_ov112_021EE688 ov112_021FF8D8[];

int ov112_021EE688(Ov112PokewalkerApp *work, int r1, int r2, int r3);

int ov112_021EE688(Ov112PokewalkerApp *work, int r1, int r2, int r3) {
    int offset = work->unk_8 * 4;
    UnkFunc_ov112_021EE688 func = ov112_021FF8D8[work->unk_8];
    work->unk_8 = func(work, (void *)func, offset, r3);
    if (work->unk_8 == 8) {
        work->unk_8 = 0;
        return 3;
    }
    return 2;
}
