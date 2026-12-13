#include <nitro.h>


typedef struct UnkStruct_ov05_021DFC4C_1 {
    u8 unk_00[0x1C];
    u8 unk_1C[0x98];
    int unk_B4;
} UnkStruct_ov05_021DFC4C_1;

typedef struct UnkStruct_ov05_021DFC4C {
    u8 unk_00[0xF64];
    u16 unk_F64;
} UnkStruct_ov05_021DFC4C;

void ov05_021DD350(void *param0, int param1, int param2, int param3, int param4);
void ov05_021DD5B4(void *param0, int param1, int param2);
void ov05_021E0FD0(UnkStruct_ov05_021DFC4C *param0);

void ov05_021DFC4C(UnkStruct_ov05_021DFC4C *param0, UnkStruct_ov05_021DFC4C_1 *param1)
{
    ov05_021DD350(param1->unk_00, 0, 15, 3, -10);

    if (param0->unk_F64 != 0) {
        ov05_021DD5B4(param1->unk_1C, 1, 0);
    }

    param1->unk_B4 = 0;
    ov05_021E0FD0(param0);
}

typedef struct UnkStruct_ov05_021DFC8C_2 {
    u8 unk_00[0x34];
    struct UnkStruct_ov05_021DFC8C_2 *unk_34;
} UnkStruct_ov05_021DFC8C_2;

typedef struct UnkStruct_ov05_021DFC8C {
    u8 unk_00[0xC];
    UnkStruct_ov05_021DFC8C_2 unk_0C;
    u8 unk_44[0xF20];
    u16 unk_F64;
} UnkStruct_ov05_021DFC8C;

int ov05_021DD35C(void *param0);
int ov05_021DD5D0(void *param0);

BOOL ov05_021DFC8C(UnkStruct_ov05_021DFC8C *param0, UnkStruct_ov05_021DFC4C_1 *param1)
{
    int v0;
    int v1;

    v0 = ov05_021DD35C(param1->unk_00);

    if (param1->unk_B4 > 0) {
        param1->unk_B4--;
    } else {
        if (param0->unk_F64 != 0) {
            v1 = ov05_021DD5D0(param1->unk_1C);
        } else {
            v1 = 1;
        }

        if ((v1 == 1) && (v0 == 3)) {
            if (param0->unk_0C.unk_34 == &param0->unk_0C) {
                return 1;
            }
        }
    }

    return 0;
}
