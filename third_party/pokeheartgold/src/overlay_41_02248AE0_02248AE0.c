#include "global.h"

void *ov41_02248ABC(void *arg0, int param1, int param2);

s32 ov41_02248AE0(void *arg0, int arg1, int arg2);

s32 ov41_02248AE0(void *arg0, int arg1, int arg2) {
    s32 v2;
    void *v0;
    void *v1;

    v2 = 0;
    v0 = ov41_02248ABC(arg0, arg1, arg2);
    v1 = *(void **)((u8 *)v0 + 8);
    if (v1 != v0) {
        do {
            v1 = *(void **)((u8 *)v1 + 8);
            v2 += 1;
        } while (v1 != v0);
    }
    return v2;
}
