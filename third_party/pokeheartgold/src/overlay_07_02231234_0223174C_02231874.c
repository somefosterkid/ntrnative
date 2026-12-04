#include "global.h"
#include "overlay_07_stat_change_context.h"

void ov07_02231514(StatChangeConfig *, s16, s16);

void ov07_0223151C(StatChangeConfig *, s16, s16);

void ov07_0223172C(void *, StatChangeConfig *);

void ov07_0223174C(void *, StatChangeConfig *);

void ov07_02231874(void *param_1);

void ov07_02231874(void *param_1) {
    StatChangeConfig auStack_20;

    ov07_0223172C(param_1, &auStack_20);
    ov07_02231514(&auStack_20, 0, 3);
    ov07_0223151C(&auStack_20, 0xc, 4);
    ov07_0223174C(param_1, &auStack_20);
    return;
}
