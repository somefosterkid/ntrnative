#include "global.h"

#include "comm_cmd_manager.h"

#include "heap.h"
#include "unk_02037C94.h"
#include "unk_02033AE0.h"
#include "overlay_74_mystery_gift_link.h"

extern UnkStruct_ov97_0223F1A4 *ov74_0223D0A4;

void ov74_02229DF8(void);


#if defined(SDK_PORT) || defined(NONMATCHING)
#include "unk_02033AE0.h"
void ov74_02229DA0(int, int, void *, void *);
u32 ov74_02229DCC(void);
void *ov74_02229DD4(int, void *, int);
void ov74_02229DE0(int, int, void *, void *);

const CommCmdTable _0223B368[] = {
    { ov74_02229DA0, ov74_02229DCC, ov74_02229DD4 },
    { ov74_02229DE0, sub_020342C0, NULL },
};
#else
extern const CommCmdTable _0223B368[];
#endif
void ov74_02229E14(void *arg0);

void ov74_02229DF8(void) {
    Heap_FreeExplicit(HEAP_ID_15, ov74_0223D0A4);
    ov74_0223D0A4 = NULL;
    sub_02037E9C();
}

void ov74_02229E14(void *arg0) {
    sub_0203410C(_0223B368, 2, arg0);
}
