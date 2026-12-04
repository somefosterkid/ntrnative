#include "global.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
#include "overlay_41_sprite_resource_collection.h"
#include "library/spl_particle.h"
#include "library/spl_resource.h"
#include "library/spl_emitter.h"
#include "library/spl_texture.h"
#include "library/spl_manager.h"
#include "msgdata.h"
#include "struct_defs/resdat_narc_structs.h"

struct OverlayManager;

struct Camera;

struct CameraPositionHistory;

struct CharTransferAllocation;

struct MessageBank;

struct MessageBankEntry;





struct SPLEmitter;


struct SPLParticle;




struct SaveBlockInfo;

struct SaveDataBody;

struct SaveDataState;

struct SavePageInfo;

struct SpriteResourcesHeader;

struct SpriteResourcesHeaderList;

struct String;

struct StringTemplateArg;

struct StringTemplateArgHeader;

struct UnkStruct_ov117_02261280_t;

enum SaveBlockID {
    SAVE_BLOCK_ID_NORMAL = 0,
    SAVE_BLOCK_ID_BOXES,

    SAVE_BLOCK_ID_MAX
};

typedef struct SaveBlockInfo {
    u8 saveBlockID;
    u8 sectorStartPos;
    u8 sectorsInUse;
    u32 offset;
    u32 size;
} SaveBlockInfo;

typedef struct SavePageInfo {
    int pageID;
    u32 size;
    u32 location;
    u16 checksum;
    u16 blockID;
} SavePageInfo;

typedef struct SaveDataBody {
    u8 data[(0x1000) * 32];
} SaveDataBody;

typedef struct SaveDataState {
    BOOL fullSaveMode;
    int startBlock;
    int currentBlock;
    int endBlock;
    s32 lockID;
    int mainSequence;
    u32 globalCounterBackup;
    u32 blockCounterBackup[SAVE_BLOCK_ID_MAX];
    volatile BOOL locked;
} SaveDataState;

typedef struct SpriteResourcesHeaderList {
    SpriteResourcesHeader *headers;
    int length;
} SpriteResourcesHeaderList;

BOOL ov90_02258B98(const UnkStruct_ov114_0225C76C *param0);

void ov90_02258C8C(UnkStruct_ov114_0225CAD4 *param0);

void ov90_02258CB0(UnkStruct_ov114_0225CAD4 *param0);

BOOL ov90_02258CE0(const UnkStruct_ov114_0225CAD4 *param0);

typedef struct CharTransferAllocation {
    u32 size;
    u32 offset;
    u16 vramType;
    u16 atEnd;
} CharTransferAllocation;

void ov93_02262250(UnkStruct_ov117_02261280_t *param0);

void ov93_02262310(UnkStruct_ov117_02261280_t *param0);

BOOL ov93_02262374(UnkStruct_ov117_02261280_t *param0, UnkStruct_ov117_02266274 *param1);

BOOL ov93_022627A4(UnkStruct_ov117_02261280_t *param0);

typedef struct CameraPositionHistory {
    int historySize;
    int currentHistoryIndex;
    int nextHistoryIndex;
    int delay;
    BOOL delayReached;
    BOOL delayX;
    BOOL delayY;
    BOOL delayZ;
    VecFx32 *positions;
} CameraPositionHistory;

typedef struct MessageBankEntry {
    u32 offset;
    u32 length;
} MessageBankEntry;

typedef struct MessageBank {
    u16 count;
    u16 seed;

    MessageBankEntry entries[];
} MessageBank;

typedef struct StringTemplateArgHeader {
    u8 unused_00;
    u8 unused_01;
    u8 unused_02;
    u8 unused_03;
} StringTemplateArgHeader;

typedef struct StringTemplateArg {
    StringTemplateArgHeader header;
    String *string;
} StringTemplateArg;

enum FadeType {
    FADE_TYPE_BRIGHTNESS_OUT = 0,
    FADE_TYPE_BRIGHTNESS_IN = 1,
    FADE_TYPE_DOWNWARD_OUT = 2,
    FADE_TYPE_DOWNWARD_IN = 3,
    FADE_TYPE_UPWARD_OUT = 4,
    FADE_TYPE_UNK_5 = 5,
    FADE_TYPE_UNK_6 = 6,
    FADE_TYPE_UNK_7 = 7,
    FADE_TYPE_UNK_8 = 8,
    FADE_TYPE_UNK_9 = 9,
    FADE_TYPE_UNK_10 = 10,
    FADE_TYPE_UNK_11 = 11,
    FADE_TYPE_UNK_12 = 12,
    FADE_TYPE_UNK_13 = 13,
    FADE_TYPE_UNK_14 = 14,
    FADE_TYPE_UNK_15 = 15,
    FADE_TYPE_CIRCLE_OUT = 16,
    FADE_TYPE_CIRCLE_IN = 17,
    FADE_TYPE_TOP_HALF_CIRCLE_OUT = 18,
    FADE_TYPE_TOP_HALF_CIRCLE_IN = 19,
    FADE_TYPE_UNK_20 = 20,
    FADE_TYPE_UNK_21 = 21,
    FADE_TYPE_UNK_22 = 22,
    FADE_TYPE_UNK_23 = 23,
    FADE_TYPE_UNK_24 = 24,
    FADE_TYPE_UNK_25 = 25,
    FADE_TYPE_UNK_26 = 26,
    FADE_TYPE_UNK_27 = 27,
    FADE_TYPE_UNK_28 = 28,
    FADE_TYPE_UNK_29 = 29,
    FADE_TYPE_UNK_30 = 30,
    FADE_TYPE_UNK_31 = 31,
    FADE_TYPE_UNK_32 = 32,
    FADE_TYPE_UNK_33 = 33,
    FADE_TYPE_UNK_34 = 34,
    FADE_TYPE_UNK_35 = 35,
    FADE_TYPE_UNK_36 = 36,
    FADE_TYPE_UNK_37 = 37,
    FADE_TYPE_UNK_38 = 38,
    FADE_TYPE_UNK_39 = 39,
    FADE_TYPE_CLAMP_OUT = 40,
    FADE_TYPE_CLAMP_IN = 41,
    FADE_TYPE_MAX = 42,
};

enum FadeMode {
    FADE_BOTH_SCREENS = 0,
    FADE_MAIN_THEN_SUB,
    FADE_SUB_THEN_MAIN,
    FADE_MAIN_ONLY,
    FADE_SUB_ONLY,
};

void BeginNormalPaletteFade(enum FadeMode mode, enum FadeType typeMain, enum FadeType typeSub, u16 color, int steps, int framesPerStep, enum HeapID heapID);

BOOL IsPaletteFadeFinished(void);

void sub_0200FB70(void);

void sub_0200FC20(u16 color);

void sub_02037AC0(u8 syncNo);

BOOL sub_02037B38(u8 syncState);

int ov93_0225E300(UnkStruct_ov117_02261280_t *param0);

void ov93_0225E370(UnkStruct_ov117_02261280_t *param0);

int ov93_0225E10C(UnkStruct_ov117_02261280_t *param0);

BOOL ov93_0225E4B0(UnkStruct_ov117_02261280_t *param0);

BOOL ov93_0225E764(UnkStruct_ov117_02261280_t *param0);

void ov93_0225D4B8(UnkStruct_ov117_02261280_t *param0);

void ov93_0225D5AC(UnkStruct_ov117_02261280_t *param0, int param1);

void ov93_0225E7AC(Camera *camera);

int ov93_0225CA8C(OverlayManager *appMan, int *param1);

int ov93_0225CA8C(OverlayManager *appMan, int *param1) {
    UnkStruct_ov117_02261280_t *v0 = OverlayManager_GetData(appMan);

    if (v0->unk_00->unk_3D == 1) {
        switch (v0->unk_00->unk_3E) {
        case 0:
            if (IsPaletteFadeFinished() == 1) {
                sub_0200FB70();
            }

            sub_0200FC20(((0) << 10) | ((0) << 5) | (0));
            GX_SetVisibleWnd(GX_WNDMASK_NONE);
            v0->unk_00->unk_3E++;
            break;

        default:
        case 1:
            if (ov90_02258B98(&v0->unk_00->unk_00) == 1) {
                return 1;
            }
            break;
        }

        return 0;
    }

    switch (*param1) {
    case 0:
        if (IsPaletteFadeFinished() == 1) {
            (*param1)++;
        }
        break;
    case 1:
        sub_02037AC0(211);
        (*param1)++;
        break;
    case 2:
        if (sub_02037B38(211) == 1) {
            (*param1)++;
        }
        break;
    case 3:
        if (ov93_022627A4(v0) == 1) {
            (*param1)++;
        }
        break;
    case 4:
        if (v0->unk_08 >= v0->unk_00->unk_30) {
            ov93_0225E10C(v0);
            (*param1)++;
        }
        break;
    case 5:
        if (v0->unk_2FC0 == 1) {
            ov93_02262250(v0);
            BeginNormalPaletteFade(FADE_BOTH_SCREENS, FADE_TYPE_UNK_26, FADE_TYPE_UNK_26, (((0) << 10) | ((0) << 5) | (0)), 6, 1, HEAP_ID_117);
            (*param1)++;
        }

        ov93_0225E764(v0);

        switch (v0->unk_20) {
        case 1:
            GX_SetVisibleWnd(GX_WNDMASK_W1);
            G2_SetWnd1Position(4, 192 - 32 + 8, 8 * 9 + 4, 192 - 8);
            G2_SetWnd1InsidePlane(GX_WND_PLANEMASK_OBJ, 0);
            G2_SetWndOutsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, 1);
            ov93_02262310(v0);
            v0->unk_20 = 2;
        case 2:
            if (ov93_02262374(v0, &v0->unk_174C) == 1) {
                v0->unk_174C.unk_1C = 1;
                v0->unk_20 = 0;
            }
            break;
        case 3:
            ov90_02258C8C(v0->unk_1C);
            v0->unk_20 = 4;
            break;
        case 4:
            if (ov90_02258CE0(v0->unk_1C) == 1) {
                v0->unk_2FB8 = 1;
                v0->unk_1468.unk_F1 = 0;
                v0->unk_20 = 5;
                ov93_0225D4B8(v0);
                ov93_0225D5AC(v0, 1);
            }
            break;
        case 6:
            ov90_02258CB0(v0->unk_1C);
            v0->unk_20 = 7;
            break;
        case 7:
            if (ov90_02258CE0(v0->unk_1C) == 1) {
                v0->unk_20 = 8;
            }
            break;
        }

        ov93_0225E4B0(v0);
        ov93_0225E370(v0);

        if (v0->unk_2FBC == 1) {
            break;
        }

        if (ov93_0225E300(v0) == 1) {
            v0->unk_2FC4 = 13;
        }

        if (v0->unk_2FB4 == (3 * 30)) {
            (void)0;
        }

        if ((v0->unk_2FB8 == 1) && (v0->unk_2FB4 <= (43 * 30 + 12))) {
            v0->unk_2FB4++;
        }
        break;
    case 6:
        if (IsPaletteFadeFinished() == 1) {
            return 1;
        }
        break;
    }

    ov93_0225E7AC(v0->camera1);
    v0->unk_384C++;

    return 0;
}
