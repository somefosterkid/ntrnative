#include "global.h"

#include "error_handling.h"

#if defined(SDK_PORT) || defined(NONMATCHING)
struct UnkStruct_020F3DCC_t;
typedef struct UnkStruct_020F3DCC_t UnkStruct_020F3DCC;

typedef struct {
    const UnkStruct_020F3DCC *unk_00;
    u8 unk_04[0x20];
} UnkStruct_021037B8;

extern UnkStruct_021037B8 _021037B8[7];

const UnkStruct_020F3DCC *sub_02087FD4(int arg0);

const UnkStruct_020F3DCC *sub_02087FD4(int arg0) {
    if (arg0 >= 7) {
        GF_AssertFail();
        return _021037B8[0].unk_00;
    }
    return _021037B8[arg0].unk_00;
}
#else
extern s32 _02103754;

extern s32 _021037B8;

s32 sub_02087FD4(s32 arg0);

s32 sub_02087FD4(s32 arg0) {
    if (arg0 >= 7) {
        if (arg0 >= 7) {
            GF_AssertFail();
        }
        return *(s32 *)((u8 *)(&_02103754) + 0x64);
    }
    return *(s32 *)(((u8 *)&_021037B8) + (0x24 * arg0));
}
#endif
