#include "global.h"

#include "sys_task.h"
#include "sys_task_api.h"
#include "error_handling.h"
#include "pm_string.h"

s32 ov102_021EC4A4(void);

typedef u16 charcode_t;
extern const struct {
    charcode_t charcode;
    u8 x;
    u8 y;
    u8 up;
    u8 down;
    u8 left;
    u8 right;
    u8 top;
    u8 bottom;
} ov102_021EC820[27];
void ov102_021EC4A8(u32 index, String *out);
void ov102_021EC4CC(u32 index, u32 *outX, u32 *outY);
int ov102_021EC4F8(u32 index);

s32 ov102_021EC4A4(void) {
    return 0x1B;
}

void ov102_021EC4A8(u32 index, String *out) {
    GF_ASSERT(index < NELEMS(ov102_021EC820));
    CopyU16ArrayToStringN(out, &(ov102_021EC820[index].charcode), 1 + 1);
}

void ov102_021EC4CC(u32 index, u32 *outX, u32 *outY) {
    GF_ASSERT(index < NELEMS(ov102_021EC820));

    *outX = ov102_021EC820[index].x;
    *outY = ov102_021EC820[index].y;
}

int ov102_021EC4F8(u32 index) {
    GF_ASSERT(index < NELEMS(ov102_021EC820));
    return ov102_021EC820[index].up;
}