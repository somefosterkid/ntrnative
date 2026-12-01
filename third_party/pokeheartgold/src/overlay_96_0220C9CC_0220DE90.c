#include "global.h"

#if defined(SDK_PORT) || defined(NONMATCHING)
s32 ov96_0220DE90(void *param_1, void *param_2);

s32 ov96_0220DE90(void *param_1, void *param_2) {
    u8 a = *(u8 *)param_1;
    u8 b = *(u8 *)param_2;

    if (a == b) {
        return 0;
    }
    if (a < b) {
        return 1;
    }
    return -1;
}
#else
u32 ov96_0220DE90(u8 *param_1, u8 *param_2);

u32 ov96_0220DE90(u8 *param_1, u8 *param_2) {
    if (*param_1 == *param_2) {
        return 0;
    }
    if (*param_1 < *param_2) {
        return 1;
    }
    return 0xffffffff;
}
#endif
