#include "global.h"

// PC form: on the DS this function is still asm (asm/overlay_96_021FC630_021FC768.s, same 0x648 allocation); the C form
// sizes the block with sizeof(Ov96RowerWork), which holds pointers.
#if defined(SDK_PORT)
#include "pokeathlon/pokeathlon.h"

#include "constants/heap.h"

#include "filesystem.h"
#include "font.h"
#include "gf_gfx_planes.h"
#include "heap.h"
#include "math_util.h"
#include "oam_manager.h"
#include "obj_char_transfer.h"
#include "sprite.h"
#include "system.h"
#include "unk_0200B150.h"
#include "unk_0200FA24.h"
#include "unk_0203A3B0.h"
#include "overlay_96_ov96_mon_icon_work.h"
#include "overlay_96_ov96_rower_ai.h"
#include "overlay_96_ov96_rower_work.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "overlay_96_sprite_res_man.h"
#include "overlay_96_unk_struct_ov96_021e9a78.h"

extern const Ov96SpriteMgrParam ov96_0221C5E4;

typedef struct Ov96MonSpec {
    u16 species;
    u16 form;
} Ov96MonSpec;

BOOL ov96_021FC768(PokeathlonCourseData *data, int unused);

UnkStruct_ov96_021E9A78 *ov96_021E9A78(enum HeapID heapId, u32 flags, u32 param2);
PokeathlonMonPerf *ov96_021E60C0(PokeathlonCourseData *data, s32 arg1, s32 arg2);
s32 ov96_021E6104(void);
s32 ov96_021E6108(void *arg0);
s32 ov96_021E6138(PokeathlonMonPerf *arg0);
void ov96_021E6168(PokeathlonCourseData *data, s32 index, s32 arg2, Ov96SpriteResDesc *out);
Sprite **ov96_021E6290(PokeathlonCourseData *arg0, s32 arg1, UnkStruct_ov96_021E9A78 *arg2, void *arg3);
void ov96_021E92B0(ObjCharTransferTemplate *param_1, s32 param_2, enum HeapID param_3, GXOBJVRamModeChar param_4, GXOBJVRamModeChar param_5);
void ov96_021FCEE0(void);
void ov96_021FCF00(BgConfig *bgConfig);
void ov96_021FD060(Ov96RowerWork *arg0);
void ov96_021FD0E4(Ov96SpriteMgr *param_1);
void ov96_021FD128(Ov96RowerWork *param_1, Ov96SpriteMgr *param_2);
void ov96_021FDA30(Ov96RowerWork *work, Ov96RowerPacket *pkt);
void ov96_021FEFE8(PokeathlonCourseData *arg0, s32 (*arg1)[5], s32 arg2, u8 arg3, Ov96Rower *arg4);
void ov96_021FFD4C(Ov96RowerWork *arg0);
Ov96MonIconWork *ov96_021FFF3C(enum HeapID heapID, BgConfig *bgConfig, PokeathlonCourseData *course);
void ov96_022000E4(Ov96MonIconWork *param_1, void *param_2, u32 param_3, u32 param_4);
void ov96_02200180(Ov96MonIconWork *arg0, void *arg1, UnkStruct_ov96_021E9A78 *arg2);
void ov96_022002F8(Ov96MonIconWork *work, Ov96MonSpec *mons);
void ov96_022003E8(Ov96MonIconWork *arg0, Ov96MonPicSpec *arg1);
void ov96_02200454(Ov96MonIconWork *work, u32 idx, u32 slot);
void ov96_02200A64(Ov96MonIconWork *work, int time);
void ov96_02200B04(Ov96MonIconWork *arg0, s32 arg1);
Ov96RowerAi *ov96_02200E3C(enum HeapID param_1, s8 param_2);
void ov96_02200E78(Ov96RowerAi *param_1, s32 param_2, Ov96Rower *param_3);
void ov96_02200E80(Ov96RowerAi *arg0, s32 *arg1);

BOOL ov96_021FC768(PokeathlonCourseData *data, int unused) {
    Ov96RowerWork *work = PokeathlonCourse_GetHeapAllocPtr4(data);
    s32 i;
    s32 j;

    switch (PokeathlonCourse_GetField1ED(data)) {
    case 0: {
        ObjCharTransferTemplate tmpl;

        Heap_Create(HEAP_ID_POKEATHLON, HEAP_ID_144, 0x68000);
        Main_SetVBlankIntrCB(NULL, NULL);
        Main_SetHBlankIntrCB(NULL, NULL);
        GfGfx_DisableEngineAPlanes();
        GfGfx_DisableEngineBPlanes();
        reg_GX_DISPCNT = reg_GX_DISPCNT & 0xFFFFE0FF;
        reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & 0xFFFFE0FF;
        ov96_021FCEE0();
        work = PokeathlonCourse_AllocPtr4FromHeap(data, sizeof(Ov96RowerWork));
        MI_CpuFill8(work, 0, sizeof(Ov96RowerWork));
        work->bgConfig = BgConfig_Alloc(HEAP_ID_144);
        PokeathlonCourse_SetField3A4(data, work->unk3E4, work->unk45C, sizeof(work->unk3E4));
        ov96_021E6670(data, 8);
        tmpl.maxTasks = 0x97;
        tmpl.sizeMain = 0x40000;
        tmpl.sizeSub = 0x40000 >> 4;
        tmpl.heapID = HEAP_ID_144;
        ov96_021E92B0(&tmpl, 0x16, HEAP_ID_144, 0x300010, 0x10);
        NNS_G2dInitOamManagerModule();
        OamManager_Create(0, 0x7E, 0, 0x20, 0, 0x7E, 0, 0x20, HEAP_ID_144);
        work->heapID = HEAP_ID_144;
        FontID_Alloc(FONT_UNK_4, HEAP_ID_144);
        ov96_021FCF00(work->bgConfig);
        ov96_021FFD4C(work);
        gSystem.screensFlipped = 1;
        GfGfx_SwapDisplay();
        PokeathlonCourse_IncrementField1ED(data);
        break;
    }
    case 1: {
        u8 count;

        work->unk3E0 = ov96_021FFF3C(work->heapID, work->bgConfig, data);
        count = PokeathlonCourse_GetParticipantCount(data);
        work->unk3DC = ov96_02200E3C(work->heapID, 4 - count);
        work->unk3C4 = ov96_021E9A78(work->heapID, 0x2BF, 1);
        PokeathlonCourse_IncrementField1ED(data);
        break;
    }
    case 2: {
        Ov96SpriteMgrParam mgrParam = ov96_0221C5E4;
        Sprite **spr;

        work->unk18 = ov96_021EB180(work->heapID, &mgrParam);
        ov96_021EB5C8(work->unk18, 0, 0, 0, 0x200000);
        work->unk3C8 = ov96_021EA854(work->heapID, 12, 4, work->unk3C4, ov96_021EB5E8(work->unk18));
        ov96_021EB29C(work->unk18, 0, 0x65);
        ov96_021EB29C(work->unk18, 1, 0x66);
        ov96_021EB29C(work->unk18, 2, 0x67);
        ov96_021EB29C(work->unk18, 3, 0x68);
        ov96_022000E4(work->unk3E0, work->unk18, 0, 0);
        ov96_021FD0E4(work->unk18);
        ov96_021EB3A4(work->unk18);
        spr = ov96_021E6290(data, 0, work->unk3C4, work->unk18);
        Sprite_SetDrawPriority(*spr, 1);
        ov96_021FD128(work, work->unk18);
        ov96_02200180(work->unk3E0, work->unk18, work->unk3C4);
        PokeathlonCourse_IncrementField1ED(data);
        break;
    }
    case 3: {
        Ov96SpriteResLoadParams params;
        Ov96SpriteResDesc descs[12];
        Ov96MonSpec mons[12];

        for (i = 0; i < 12; i++) {
            ov96_021E6168(data, i / 3, i % 3, &descs[i]);
            params.unk_14[i] = ov96_021E6108(ov96_021E60C0(data, i / 3, i % 3));
            mons[i].species = descs[i].species;
            mons[i].form = descs[i].unk_2;
        }
        ov96_022002F8(work->unk3E0, mons);
        ov96_022003E8(work->unk3E0, (Ov96MonPicSpec *)&descs[(u8)ov96_021E5F24(data) * 3]);
        ov96_02200454(work->unk3E0, 0, 1);
        ov96_02200454(work->unk3E0, 1, 2);
        params.runToEnd = FALSE;
        params.unk_4 = 2;
        params.unk_8 = 0;
        params.vramType = 1;
        params.screen = 1;
        ov96_021EA8A8(work->unk3C8, 12, descs, &params, 0, 0);
        ov96_02200B04(work->unk3E0, ov96_021E5F24(data));
        PokeathlonCourse_IncrementField1ED(data);
        break;
    }
    case 4: {
        s32 tbl[3][2];
        s32 stats[8][5];
        u16 pos[2];
        s32 x;
        s32 y;
        s32 player;
        Ov96SpriteSetElem *elem;

        if (!ov96_021EAA00(work->unk3C8)) {
            return FALSE;
        }
        player = ov96_021E5F24(data);
        PokeathlonCourse_SetVBlankIntrCB(work->bgConfig);
        PokeathlonCourse_SetField1F4(data, 1);
        ReadWholeNarcMemberByIdPair(tbl, 0xAA, 12);
        for (i = 0; i < 12; i++) {
            s32 k = ov96_021E6138(ov96_021E60C0(data, i / 3, i % 3)) - 1;

            elem = ov96_021EAA04(work->unk3C8, (u8)i);
            if (i % 3 == 0) {
                ov96_021EAB38(elem, 1);
            }
            ov96_021EAF70(elem, tbl[k][0], tbl[k][1]);
            elem = ov96_021EAA04(work->unk3C8, (u8)i);
            work->rowers[i / 3].unk00[i % 3] = elem;
            y = (i / 3 + 1) * 0x1B + 0x28;
            work->rowers[i / 3].unk88[0] = 4;
            ov96_021EAC0C(elem, 4);
            ov96_021EAF94(elem, 0x50, y);
            ov96_021EAF6C(elem, ov96_021E6104());
            work->rowers[i / 3].pos.x = 0;
            work->rowers[i / 3].pos.y = y << 12;
            if (i / 3 == player && i % 3 == 0) {
                ov96_021EB0A4(elem, 0x50, y, &x, &j);
                pos[0] = x;
                pos[1] = j;
            }
        }
        for (i = 0; i < 4; i++) {
            ov96_021FFB7C(&work->rowers[i], (u8)(work->rowers[i].pos.y / 4096), i == ov96_021E5F24(data));
        }
        ReadWholeNarcMemberByIdPair(stats, 0xAA, 2);
        work->unk640 = 0xA8C;
        ov96_02200A64(work->unk3E0, work->unk640);
        for (i = 0; i < 4; i++) {
            work->unk3B0[i] = 0;
            for (j = 0; j < 3; j++) {
                ov96_021FEFE8(data, stats, (u8)i, (u8)j, &work->rowers[i]);
            }
            if (!ov96_021E5F24(data)) {
                ov96_02200E78(work->unk3DC, (u8)i, &work->rowers[i]);
            }
            work->rowers[i].unkD0 = i;
        }
        if (!ov96_021E5F24(data)) {
            ov96_021FDA30(work, ov96_021E8A20(PokeathlonCourse_GetDataCopyArea(data) + 0x28));
        }
        ov96_021E634C(data, 0, work->unk3C4, work->unk18, 1, 1, pos);
        ov96_021FD060(work);
        GfGfx_EngineATogglePlanes(0x10, 1);
        GfGfx_EngineBTogglePlanes(0x10, 1);
        sub_0203A994(1);
        PokeathlonCourse_IncrementField1ED(data);
        break;
    }
    case 5:
        if (!ov96_021E5F24(data)) {
            ReadWholeNarcMemberByIdPair(work->unk3E4, 0xE5, (u8)(LCRandom() % 10));
            ov96_02200E80(work->unk3DC, work->unk3E4);
        }
        PokeathlonCourse_IncrementField1ED(data);
        break;
    case 6:
        if (GF_heap_c_dummy_return_true(HEAP_ID_POKEATHLON) == 0) {
            GF_AssertFail();
        }
        return TRUE;
    }
    return FALSE;
}
#endif
