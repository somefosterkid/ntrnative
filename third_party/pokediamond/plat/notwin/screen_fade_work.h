#ifndef DP_NOTWIN_SCREEN_FADE_WORK_H
#define DP_NOTWIN_SCREEN_FADE_WORK_H

// The single definition of the screen fade's per-effect work records (UnkStruct_02010FC0, the 1536-byte scanline parameter
// planes, and the records built on it) that the screen fade pieces (Platinum, D/P and HG flavours) used to carry as local
// copies. Flavour neutral: the includer provides enum DSScreen, HardwareWindowSettings, ScreenFadeHBlanks and enum HeapID first.
// The pieces whose D/P layout differs from Platinum's (UnkStruct_0200F898/0200FD8C/0200FE6C/0200FEA4/0200FF30) use the _DP/_DP1 variants below.

// D/P variants of the fade records whose Platinum layout differs (the Platinum pieces keep theirs local). _DP is the layout of
// notwin/screen_fade_funcs_dp_* (Diamond/Pearl sub_02010D1C ff.), _DP1 the one of notwin/screen_fade_funcs_dp1 (sub_020109E8).
// Member names are those of the D/P asm walks (unk_02 of the _DP1/FF30 records is the second word, not offset 2).
typedef struct UnkStruct_0200F898_DP {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
} UnkStruct_0200F898_DP;

typedef struct UnkStruct_0200F898_DP1 {
    u8 unk_00;
    u8 unk_01;
    u16 unk_02;
} UnkStruct_0200F898_DP1;

typedef struct UnkStruct_0200FD8C_DP {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
} UnkStruct_0200FD8C_DP;

typedef struct UnkStruct_0200FD8C_DP1 {
    int unk_00;
    int unk_01;
    int unk_02;
    int unk_03;
} UnkStruct_0200FD8C_DP1;

typedef struct UnkStruct_0200FE6C_DP {
    const UnkStruct_0200F898_DP *unk_00;
    u8 unk_04;
    u8 unk_06;
} UnkStruct_0200FE6C_DP;

typedef struct UnkStruct_0200FE6C_DP1 {
    const UnkStruct_0200F898_DP1 *unk_00;
    u8 unk_04;
    u8 unk_06;
} UnkStruct_0200FE6C_DP1;

typedef struct UnkStruct_0200FEA4_DP {
    u16 unk_00;
    u16 unk_02;
    u8 unk_04;
    u8 unk_05;
    u16 unk_06;
} UnkStruct_0200FEA4_DP;

typedef struct UnkStruct_0200FEA4_DP1 {
    int unk_00;
    int unk_02;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
} UnkStruct_0200FEA4_DP1;

typedef struct UnkStruct_0200FF30_DP {
    int unk_00;
    int unk_02;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
} UnkStruct_0200FF30_DP;

typedef struct UnkStruct_0200FB7C {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
    u8 unk_08;
    u8 unk_09;
    u8 unk_0A;
    u8 unk_0B;
} UnkStruct_0200FB7C;

typedef struct UnkStruct_0200FC2C {
    u16 unk_00;
    u16 unk_02;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07;
} UnkStruct_0200FC2C;

typedef struct UnkStruct_0200FD34 {
    u16 unk_00;
    u16 unk_02;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07;
} UnkStruct_0200FD34;

typedef struct UnkStruct_020101B0 {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
} UnkStruct_020101B0;

typedef struct UnkStruct_02010318 {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    enum DSScreen screen;
} UnkStruct_02010318;

typedef struct UnkStruct_02010EA4 {
    UnkStruct_020101B0 unk_00;
    UnkStruct_020101B0 unk_10;
    UnkStruct_020101B0 unk_20;
    enum DSScreen screen;
    int unk_34;
    int unk_38;
    int unk_3C;
    int unk_40;
    int unk_44;
    HardwareWindowSettings *unk_48;
} UnkStruct_02010EA4;

typedef struct UnkStruct_02010FC0 {
    short unk_00[2][192];
    short unk_300[2][192];
    int unk_600;
} UnkStruct_02010FC0;

typedef struct UnkStruct_0201184C_sub1 {
    UnkStruct_020101B0 unk_00;
    UnkStruct_020101B0 unk_10;
    UnkStruct_020101B0 unk_20;
} UnkStruct_0201184C_sub1;

typedef struct UnkStruct_02011C7C {
    int unk_00;
    int unk_04;
    int unk_08;
} UnkStruct_02011C7C;

typedef struct UnkStruct_02011F2C {
    int unk_00;
    int unk_04;
    int unk_08;
} UnkStruct_02011F2C;

typedef struct UnkStruct_02012174 {
    u8 unk_00[192];
    u8 unk_C0[192];
    int unk_180;
} UnkStruct_02012174;

typedef struct UnkStruct_02010588 {
    UnkStruct_02010FC0 *unk_00;
    int unk_04;
    enum DSScreen screen;
} UnkStruct_02010588;

typedef struct UnkStruct_0201076C {
    UnkStruct_02012174 unk_00[2];
    u8 unk_308;
    u8 screen;
} UnkStruct_0201076C;

typedef struct UnkStruct_02010D94 {
    UnkStruct_02010EA4 unk_00;
    UnkStruct_02010EA4 unk_4C;
} UnkStruct_02010D94;

typedef struct UnkStruct_0201109C {
    UnkStruct_02010588 unk_00;
    int unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
    int unk_24;
    enum HeapID heapID;
    int unk_2C;
    HardwareWindowSettings *unk_30;
    ScreenFadeHBlanks *unk_34;
} UnkStruct_0201109C;

typedef struct UnkStruct_02011360 {
    UnkStruct_02010588 unk_00;
    int unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
    HardwareWindowSettings *unk_24;
    ScreenFadeHBlanks *unk_28;
    enum HeapID heapID;
} UnkStruct_02011360;

typedef struct UnkStruct_02011568 {
    UnkStruct_02010588 unk_00;
    int unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
    int unk_24;
    HardwareWindowSettings *unk_28;
    ScreenFadeHBlanks *unk_2C;
    enum HeapID heapID;
} UnkStruct_02011568;

typedef struct UnkStruct_0201184C {
    UnkStruct_02010588 unk_00;
    UnkStruct_0201184C_sub1 *unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
    HardwareWindowSettings *unk_24;
    ScreenFadeHBlanks *unk_28;
    enum HeapID heapID;
} UnkStruct_0201184C;

typedef struct UnkStruct_02011AFC {
    UnkStruct_02010588 unk_00;
    UnkStruct_02011C7C unk_0C;
    int unk_18;
    int unk_1C;
    int unk_20;
    int unk_24;
    int unk_28;
    enum HeapID heapID;
    HardwareWindowSettings *unk_30;
    ScreenFadeHBlanks *unk_34;
} UnkStruct_02011AFC;

typedef struct UnkStruct_02011E04 {
    UnkStruct_02010588 unk_00;
    UnkStruct_02011F2C unk_0C;
    int unk_18;
    int unk_1C;
    int unk_20;
    int unk_24;
    int unk_28;
    enum HeapID heapID;
    HardwareWindowSettings *unk_30;
    ScreenFadeHBlanks *unk_34;
} UnkStruct_02011E04;

#endif // DP_NOTWIN_SCREEN_FADE_WORK_H
