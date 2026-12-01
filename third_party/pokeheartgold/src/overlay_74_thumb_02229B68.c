#include "global.h"

#include "heap.h"
#include "sys_task_api.h"
#include "unk_02035900.h"
#include "overlay_74_mystery_gift_link.h"

void ov74_02229CB8(SysTask *task, void *data);

void ov74_02229E14(void *arg0);

extern UnkStruct_ov97_0223F1A4 *ov74_0223D0A4;

#if defined(SDK_PORT) || defined(NONMATCHING)
void ov74_02229B68(void *arg0);
#else
char ov74_02229B68(void *arg0);
#endif

void ov74_02229BC0(void *arg0, s16 arg1);

#if defined(SDK_PORT) || defined(NONMATCHING)
void ov74_02229B68(void *arg0) {
#else
char ov74_02229B68(void *arg0) {
#endif
    if (ov74_0223D0A4 == NULL) {
        ov74_02229E14(arg0);
        ov74_0223D0A4 = Heap_Alloc(HEAP_ID_15, sizeof(UnkStruct_ov97_0223F1A4));
        MI_CpuFill8(ov74_0223D0A4, 0U, sizeof(UnkStruct_ov97_0223F1A4));
        ov74_0223D0A4->unk_24 = 0x32;
        ov74_0223D0A4->unk_1C = SysTask_CreateOnMainQueue(ov74_02229CB8, NULL, 0xAU);
        ov74_0223D0A4->unk_00 = arg0;
        sub_0203778C(&ov74_0223D0A4->unk_04);
    }
}

void ov74_02229BC0(void *arg0, s16 arg1) {
    ov74_0223D0A4->unk_20 = arg0;
    ov74_0223D0A4->unk_24 = arg1;
}
