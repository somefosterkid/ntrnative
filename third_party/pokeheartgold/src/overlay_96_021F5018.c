#include "global.h"

// PC form: on the DS this function is still asm (asm/overlay_96_021F3E60_021F4E9C_021F5018.s, same 0x1004 allocation);
// the C form sizes the block with sizeof(UnkStruct_ov96_021F5018), which holds pointers.
#if defined(SDK_PORT)
#include "pokeathlon/pokeathlon.h"

#include "constants/heap.h"

#include "filesystem.h"
#include "font.h"
#include "gf_gfx_planes.h"
#include "heap.h"
#include "obj_char_transfer.h"
#include "oam_manager.h"
#include "sprite.h"
#include "sprite_system.h"
#include "system.h"
#include "unk_0200B150.h"
#include "unk_0203A3B0.h"
#include "vram_transfer_manager.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "overlay_96_sprite_res_man.h"
#include "overlay_96_unk_struct_ov96_021_f5018.h"
#include "overlay_96_unk_struct_ov96_021e9a78.h"
#include "overlay_96_unk_struct_ov96_021_f74a4.h"

typedef struct Ov96_021F5018_StatTbl {
    s32 unk_00;
    s32 unk_04;
} Ov96_021F5018_StatTbl;

extern const Ov96SpriteMgrParam ov96_0221C0B8;

BOOL ov96_021F5018(PokeathlonCourseData *data, int unused);

void ov96_021E92B0(ObjCharTransferTemplate *tmpl, s32 arg1, enum HeapID heapID, GXOBJVRamModeChar mainMode, GXOBJVRamModeChar subMode);
void ov96_021F5630(void);
void ov96_021F584C(BgConfig *bgConfig);
void ov96_021F6138(UnkStruct_ov96_021F5018 *work);
UnkStruct_ov96_021F74A4 *ov96_021F74A4(enum HeapID heapID);
void *ov96_021F7684(enum HeapID heapID, u8 arg1, s32 mode, u8 *copyArea, PokeathlonCourseData *data);
void ov96_021F6C18(Ov96SpriteMgr *mgr);
void ov96_021F6C5C(UnkStruct_ov96_021F5018 *work, Ov96SpriteMgr *mgr);
void ov96_021E6168(PokeathlonCourseData *data, s32 index, s32 arg2, Ov96SpriteResDesc *out);
PokeathlonMonPerf *ov96_021E60C0(PokeathlonCourseData *data, s32 arg1, s32 arg2);
s32 ov96_021E6108(PokeathlonMonPerf *perf);
s32 ov96_021E6104(void);
s32 ov96_021E6138(PokeathlonMonPerf *perf);
UnkStruct_ov96_021E9A78 *ov96_021E9A78(enum HeapID heapID, u32 flags, u32 param2);
Sprite **ov96_021E6290(PokeathlonCourseData *data, s32 arg1, UnkStruct_ov96_021E9A78 *resSrc, Ov96SpriteMgr *mgr);
void ov96_021F5980(UnkStruct_ov96_021F5018 *work);
void ov96_021F7050(UnkStruct_ov96_021F5018 *work);
void ov96_021F6DA4(UnkStruct_ov96_021F5018 *work, u8 arg1);
#if defined(SDK_PORT) || defined(NONMATCHING) // as defined in src/overlay_96_021F7050_021F715C_021F715C.c (tools/pokehg_abi.py)
void ov96_021F715C(PokeathlonCourseData *data, void *narcBuf, s32 index, UnkStruct_ov96_021F5018_Ball *ball);
#else
void ov96_021F715C(PokeathlonCourseData *data, void *narcBuf, u8 index, UnkStruct_ov96_021F5018_Ball *ball);
#endif
void ov96_021F6F3C(UnkStruct_ov96_021F5018 *work, s32 arg1);
void ov96_021F6F80(PokeathlonCourseData *data, UnkStruct_ov96_021F5018 *work);
void ov96_021F6E38(UnkStruct_ov96_021F5018 *work);

BOOL ov96_021F5018(PokeathlonCourseData *data, int unused) {
    UnkStruct_ov96_021F5018 *work;
    int i;

    work = PokeathlonCourse_GetHeapAllocPtr4(data);
    switch (PokeathlonCourse_GetField1ED(data)) {
    case 0: {
        ObjCharTransferTemplate tmpl;

        Heap_Create(HEAP_ID_POKEATHLON, HEAP_ID_143, 0x50000);
        Main_SetVBlankIntrCB(NULL, NULL);
        Main_SetHBlankIntrCB(NULL, NULL);
        GfGfx_DisableEngineAPlanes();
        GfGfx_DisableEngineBPlanes();
        reg_GX_DISPCNT = reg_GX_DISPCNT & 0xFFFFE0FF;
        reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & 0xFFFFE0FF;
        ov96_021F5630();
        work = PokeathlonCourse_AllocPtr4FromHeap(data, sizeof(UnkStruct_ov96_021F5018));
        MI_CpuFill8(work, 0, sizeof(UnkStruct_ov96_021F5018));
        work->bgConfig = BgConfig_Alloc(HEAP_ID_143);
        ov96_021E6670(data, 8);
        tmpl.maxTasks = 0xD5;
        tmpl.sizeMain = 0x40000;
        tmpl.sizeSub = 0x4000;
        tmpl.heapID = PokeathlonCourse_GetHeapID(data);
        ov96_021E92B0(&tmpl, 0xF, HEAP_ID_143, GX_OBJVRAMMODE_CHAR_1D_256K, GX_OBJVRAMMODE_CHAR_1D_256K);
        NNS_G2dInitOamManagerModule();
        OamManager_Create(0, 0x7E, 0, 0x20, 0, 0x7E, 0, 0x20, HEAP_ID_143);
        work->heapID = HEAP_ID_143;
        FontID_Alloc(FONT_UNK_4, work->heapID);
        ov96_021F584C(work->bgConfig);
        ov96_021F6138(work);
        gSystem.screensFlipped = 1;
        GfGfx_SwapDisplay();
        GF_CreateVramTransferManager(0xC, work->heapID);
        work->unk_1000 = sub_02020654(0xC, work->heapID);
        PokeathlonCourse_IncrementField1ED(data);
        break;
    }
    case 1: {
        u8 count;
        u32 mode;
        u8 *copyArea;

        work->unk_8C = ov96_021F74A4(work->heapID);
        count = PokeathlonCourse_GetParticipantCount(data);
        mode = PokeathlonCourse_GetMode(data);
        copyArea = PokeathlonCourse_GetDataCopyArea(data);
        work->unk_138 = ov96_021F7684(work->heapID, 4 - count, mode, copyArea, data);
        PokeathlonCourse_IncrementField1ED(data);
        break;
    }
    case 2: {
        Ov96SpriteMgrParam param = ov96_0221C0B8;

        work->unk_60 = ov96_021EB180(work->heapID, &param);
        ov96_021EB5C8(work->unk_60, 0, 3 << 18, 0, 0);
        work->unk_18C = ov96_021EA854(work->heapID, 3, 10, NULL, ov96_021EB5E8(work->unk_60));
        ov96_021EB29C(work->unk_60, 0, 0x65);
        ov96_021F6C18(work->unk_60);
        ov96_021EB3A4(work->unk_60);
        PokeathlonCourse_IncrementField1ED(data);
        break;
    }
    case 3: {
        u8 mode;
        Ov96SpriteResDesc descs[3];
        Ov96SpriteResLoadParams params = { 0 };

        mode = ov96_021E5F24(data);
        for (i = 0; i < 3; i++) {
            ov96_021E6168(data, mode, i, &descs[i]);
            params.unk_14[i] = ov96_021E6108(ov96_021E60C0(data, mode, i));
        }
        params.runToEnd = FALSE;
        params.unk_4 = 1;
        params.unk_8 = 1;
        params.vramType = 3;
        params.screen = 3;
        ov96_021EA8A8(work->unk_18C, 3, descs, &params, 0, 0);
        PokeathlonCourse_IncrementField1ED(data);
        break;
    }
    case 4: {
        Ov96_021F5018_StatTbl tbl[3];
        u16 pos[3][2];
        s32 x;
        s32 outX;
        s32 outY;
        Sprite **spr;

        if (!ov96_021EAA00(work->unk_18C)) {
            break;
        }
        work->unk_188 = ov96_021E9A78(work->heapID, 0x3A1, 1);
        spr = ov96_021E6290(data, 0xC0, work->unk_188, work->unk_60);
        Sprite_SetDrawPriority(*spr, 1);
        PokeathlonCourse_SetVBlankIntrCB(work->bgConfig);
        PokeathlonCourse_SetField1F4(data, 1);
        ReadWholeNarcMemberByIdPair(tbl, NARC_a_1_7_0, 0x10);
        x = 0x40;
        for (i = 0; i < 3; i++) {
            Ov96SpriteSetElem *elem;
            UnkStruct_ov96_021F5018_Ball *ball = &work->unk_90[i];
            s32 idx;

            elem = ov96_021EAA04(work->unk_18C, (u8)i);
            ov96_021EAB38(elem, 1);
            ball->unk_00 = elem;
            idx = ov96_021E6138(ov96_021E60C0(data, 0, i));
            ov96_021EAF70(elem, tbl[idx - 1].unk_00, tbl[idx - 1].unk_04);
            ov96_021EAC0C(elem, 2);
            ov96_021EAF94(elem, x, 0x120);
            ov96_021EAF6C(elem, ov96_021E6104());
            ball->unk_08 = x << 12;
            ball->unk_0C = 0x120 << 16;
            ball->unk_1C = x << 12;
            ov96_021EB0A4(elem, x, 0x120, &outX, &outY);
            pos[i][0] = outX;
            pos[i][1] = outY;
            x += 0x40;
        }
        ov96_021E634C(data, 0, work->unk_188, work->unk_60, 1, 3, pos[0]);
        work->unk_140 = 3;
        ov96_021F5980(work);
        ov96_021F6C5C(work, work->unk_60);
        ov96_021F7050(work);
        ov96_021F6DA4(work, ov96_021E5F24(data));
        PokeathlonCourse_IncrementField1ED(data);
        break;
    }
    case 5: {
        u8 narcBuf[0x3C];
        s32 x;

        GfGfx_EngineATogglePlanes(1, 1);
        GfGfx_EngineATogglePlanes(0x10, 1);
        GfGfx_EngineBTogglePlanes(0x10, 1);
        ReadWholeNarcMemberByIdPair(narcBuf, NARC_a_1_7_0, 6);
        for (i = 0; i < 3; i++) {
            ov96_021F715C(data, narcBuf, i, &work->unk_90[i]);
        }
        ov96_021E5F24(data);
        work->unk_13C = 0x708;
        ov96_021F6F3C(work, (u16)work->unk_13C);
        ov96_021F6F80(data, work);
        for (i = 0; i < 0x80; i++) {
            work->unk_1A0[0][i] = 0;
            work->unk_1A0[1][i] = 0;
            work->unk_1A0[2][i] = 0;
            work->unk_1A0[3][i] = 0;
            work->unk_1A0[4][i] = 0;
            work->unk_1A0[5][i] = 0;
            work->unk_1A0[6][i] = 0;
        }
        x = 0x40;
        for (i = 0; i < 3; i++) {
            work->unk_FAC[i].unk_08 = 0;
            work->unk_FA0[i] = x / 2;
            work->unk_FAC[i].unk_04 = (s32)(((float)x / 64.0 - 2.0) * 4096.0);
            work->unk_90[i].unk_28 = 1;
            x += 0x40;
        }
        sub_0203A994(1);
        PokeathlonCourse_IncrementField1ED(data);
        break;
    }
    case 6:
        ov96_021F6E38(work);
        return TRUE;
    }
    return FALSE;
}
#endif
