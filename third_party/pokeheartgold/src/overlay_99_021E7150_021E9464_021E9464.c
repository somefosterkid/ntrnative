#include "global.h"

#include "error_handling.h"
#include "overlay_99_pokeathlon_event_record.h"

#if defined(SDK_PORT) || defined(NONMATCHING)
void *ov99_021E9430(PokeathlonEventRecordData *, u32, s32);
#else
s32 ov99_021E9430(PokeathlonEventRecordData *, u32, s32);
#endif

void ov99_021E9464(PokeathlonEventRecordData *arg0, s32 *arg1, u16 arg2, s32 arg3, s32 arg4, s32 arg5);

void ov99_021E9464(PokeathlonEventRecordData *arg0, s32 *arg1, u16 arg2, s32 arg3, s32 arg4, s32 arg5) {
    u16 temp_r0;
    int new_var;
    if (arg0 == 0) {
        GF_AssertFail();
    }
    if (arg3 >= 5) {
        GF_AssertFail();
    }
    if (arg4 >= 3) {
        GF_AssertFail();
    }
    s32 temp_r1;
#if defined(SDK_PORT) || defined(NONMATCHING)
    u8 *entry = (u8 *)ov99_021E9430(arg0, (u8)arg2, arg5) + arg3 * 8;
    new_var = arg4 * 2;
    temp_r0 = *((u16 *)((entry + new_var) + 2));
#else
    temp_r1 = ov99_021E9430(arg0, (u8)arg2, arg5);
    temp_r1 = (arg3 * 8) + temp_r1;
    new_var = arg4 * 2;
    temp_r0 = *((u16 *)(((u8 *)(temp_r1 + new_var)) + 2));
#endif
    u32 tmp = ((temp_r1 = 0xFFFFFE00U >> 0x17) & ((0xFFFFFE00U >> 0x16) & temp_r0)) | ((*arg1) & 0xFFFFFE00);
    *arg1 = (0xFFFFC1FF & tmp) | (((u32)((((s32)temp_r0) >> 0xA) << 0x1B)) >> 0x12);
}
