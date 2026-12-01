#include "global.h"

/* DS: the callers were built against the wider return type below; the PC takes the definition's (abilint RET) */
#if defined(SDK_PORT) || defined(NONMATCHING)
u8 ov18_021F2C98(void *pokedexApp, s32 param_2);
#else
u32 ov18_021F2C98();
#endif

s32 ov18_021F2CB4(void *arg0, s32 arg1);

s32 ov18_021F2CB4(void *arg0, s32 arg1) {
    return (ov18_021F2C98(arg0, arg1) >> 1) + 0x15;
}

s32 ov18_021F2CC0(void *arg0, s32 arg1);

s32 ov18_021F2CC0(void *arg0, s32 arg1) {
    return 0x83 - (ov18_021F2C98(arg0, arg1) >> 1);
}
