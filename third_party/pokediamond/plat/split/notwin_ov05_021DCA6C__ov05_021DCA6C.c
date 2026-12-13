#include <nitro.h>

typedef struct UnkStruct_ov05_021DCA6C_2 {
    u8 unk_00[0xF62];
    u16 unk_F62;
} UnkStruct_ov05_021DCA6C_2;

typedef struct UnkStruct_ov05_021DCA6C_1 {
    u8 unk_00[0xC];
    UnkStruct_ov05_021DCA6C_2 *unk_0C;
    u8 unk_10[0x10];
    void (*unk_20)(int, UnkStruct_ov05_021DCA6C_2 *);
} UnkStruct_ov05_021DCA6C_1;

typedef struct UnkStruct_ov05_021DCA6C {
    UnkStruct_ov05_021DCA6C_1 *unk_00;
} UnkStruct_ov05_021DCA6C;

int ov05_021DC6C0(UnkStruct_ov05_021DCA6C *param0, int param1);

void ov05_021DCA6C(UnkStruct_ov05_021DCA6C *param0, int param1)
{
    UnkStruct_ov05_021DCA6C_1 *v0 = &param0->unk_00[param1];

    if (ov05_021DC6C0(param0, param1) == 3) {
        v0->unk_0C->unk_F62 = 5;
        v0->unk_20(0, v0->unk_0C);
    }
}
