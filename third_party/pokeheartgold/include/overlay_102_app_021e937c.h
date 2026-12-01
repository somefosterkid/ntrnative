#ifndef POKEHEARTGOLD_OVERLAY_102_APP_021E937C_H
#define POKEHEARTGOLD_OVERLAY_102_APP_021E937C_H

// Ov102App_021E937C: the Easy Chat view (Heap_Alloc 0x234 in ov102_021E909C). Its HGSS layout differs from
// the platinum UnkStruct_ov20_021D2128 copies past 0x24; pads where no code reads a field yet.

#include "bg_window.h"
#include "g2d_renderer.h"
#include "gf_gfx_loader.h"
#include "obj_char_transfer_types.h"
#include "unk_02013534.h"
#include "unk_struct_02013910.h"

struct SysTask;
struct EasyChatSentenceView;
struct EasyChatCategoriesContext;
struct SpriteList;
struct EasyChatApp;
struct EasyChatWordList;
struct Ov102App_021EB1E0;

typedef struct Ov102App_021E937CRec_214 {
    struct TextOBJ *unk_0;
    UnkStruct_02021AC8 unk_4;
} Ov102App_021E937CRec_214; // 0x10

typedef struct Ov102App_021E937C {
    struct SysTask *unk_0;
    struct SysTask *unk_4;
    struct SysTask *unk_8[4];
    struct EasyChatApp *unk_18; // ov102_021E909C arg0
    struct EasyChatWordList *unk_1C;
    BgConfig *unk_20;
    struct SpriteList *unk_24;
    G2dRenderer unk_28;
    NNSG2dImageProxy unk_150[2];
    NNSG2dImagePaletteProxy unk_198[2];
    NNSG2dCellDataBank *unk_1C0[2];
    NNSG2dAnimBankData *unk_1C8[2];
    void *unk_1D0[2];
    void *unk_1D8[2];
    struct EasyChatSentenceView *unk_1E0; // ov102_021EA314
    struct Ov102App_021EB1E0 *unk_1E4; // ov102_021EB1A4
    struct EasyChatCategoriesContext *unk_1E8; // ov102_021EB694
    struct UnkStruct_ov20_021D4210_t *unk_1EC; // ov102_021EBC34
    struct Ov102App_021EC20C *unk_1F0; // ov102_021EC20C
    u8 unk_1F4;
    u8 unk_1F5[3];
    void *unk_1F8;
    UnkStruct_02013534 *unk_1FC;
    UnkStruct_02013910 *unk_200;
    Window unk_204;
    Ov102App_021E937CRec_214 unk_214[2];
} Ov102App_021E937C;

// Task data of the Easy Chat view commands (Heap_Alloc 0x18 in ov102_021E940C).
struct EasyChatApp;
struct EasyChatWordList;
typedef struct UnkStruct_ov102_021E978C {
    Ov102App_021E937C *unk_0; // the view
    struct EasyChatApp *unk_4;
    struct EasyChatWordList *unk_8;
    u32 unk_C; // command
    int unk_10; // view task slot
    int unk_14; // state
} UnkStruct_ov102_021E978C;

// The sub-screen part of the Easy Chat view (Heap_Alloc 0x30 in ov102_021EC20C).
typedef struct Ov102App_021EC20C {
    Ov102App_021E937C *unk_0; // the view
    struct EasyChatApp *unk_4;
    struct EasyChatWordList *unk_8;
    BgConfig *unk_C; // ov102_021EA268
    struct SpriteList *unk_10; // ov102_021EA26C
    s32 unk_14;
    s32 unk_18;
    u8 unk_1C[0x10];
    s32 unk_2C;
} Ov102App_021EC20C;

Ov102App_021E937C *ov102_021E909C(struct EasyChatApp *arg0, struct EasyChatWordList *arg1);
BgConfig *ov102_021EA268(Ov102App_021E937C *param0);
struct SpriteList *ov102_021EA26C(Ov102App_021E937C *param0);
Ov102App_021EC20C *ov102_021EC20C(Ov102App_021E937C *arg0, struct EasyChatApp *arg1, struct EasyChatWordList *arg2);
void ov102_021EC240(Ov102App_021EC20C *ptr);
void ov102_021EC248(Ov102App_021EC20C *arg0, NARC *narc);
void ov102_021EC290(Ov102App_021EC20C *unused0, BOOL unused1);
void ov102_021EC294(Ov102App_021EC20C *unused0, int unused1, int unused2);
void ov102_021E9144(Ov102App_021E937C *arg0);
void ov102_021E94A4(UnkStruct_ov102_021E978C *arg0);

// The DS layout (ILP32): the checks run only under mwcc.
#ifdef __MWERKS__
typedef char Ov102App_021E937C_150_check[(offsetof(Ov102App_021E937C, unk_150) == 0x150) ? 1 : -1];
typedef char Ov102App_021E937C_size_check[(sizeof(Ov102App_021E937C) == 0x234) ? 1 : -1];
typedef char Ov102App_021E937C_1E0_check[(offsetof(Ov102App_021E937C, unk_1E0) == 0x1E0) ? 1 : -1];
typedef char Ov102App_021E937C_1F4_check[(offsetof(Ov102App_021E937C, unk_1F4) == 0x1F4) ? 1 : -1];
typedef char Ov102App_021E937C_204_check[(offsetof(Ov102App_021E937C, unk_204) == 0x204) ? 1 : -1];
typedef char UnkStruct_ov102_021E978C_size_check[(sizeof(UnkStruct_ov102_021E978C) == 0x18) ? 1 : -1];
typedef char Ov102App_021EC20C_size_check[(sizeof(Ov102App_021EC20C) == 0x30) ? 1 : -1];
#endif

#endif // POKEHEARTGOLD_OVERLAY_102_APP_021E937C_H
