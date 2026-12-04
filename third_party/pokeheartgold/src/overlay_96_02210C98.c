#include "global.h"

// PC form: the DS keeps asm/overlay_96_02210858_0221090C_02210C98.s; this typed C sizes the blocks with sizeof.
#if defined(SDK_PORT)
#include "constants/heap.h"

#include "pokeathlon/pokeathlon.h"

#include "filesystem.h"
#include "font.h"
#include "gf_gfx_planes.h"
#include "heap.h"
#include "obj_char_transfer.h"
#include "screen_fade.h"
#include "sprite.h"
#include "system.h"
#include "unk_0200B150.h"
#include "unk_0200FA24.h"
#include "unk_0203A3B0.h"
#include "overlay_96_app_02210C98.h"
#include "overlay_96_ov96_course_hud.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "overlay_96_sprite_res_man.h"

typedef struct Ov96App_02210C98_PosTbl {
    s32 a;
    s32 b;
} Ov96App_02210C98_PosTbl;

extern const u16 ov96_0221D1F8[8];
extern VecFx32 ov96_0221D3A8[4];
extern VecFx32 ov96_0221D3D8[4];
extern VecFx32 ov96_0221D4B4[8];
extern const u16 ov96_0221D408[4][3][2];
extern const Ov96SpriteMgrParam ov96_0221D238;
extern const VecFx32 ov96_0221D208;
extern const VecFx32 ov96_0221D220;
extern const VecFx32 ov96_0221D250;

void ov96_022117CC(void);
void ov96_021E92B0(ObjCharTransferTemplate *tmpl, s32 arg1, enum HeapID heapID, GXOBJVRamModeChar modeMain, GXOBJVRamModeChar modeSub);
void ov96_022118C4(BgConfig *bgConfig);
void ov96_0221362C(Ov96App_02210C98 *work);
void ov96_022140F4(PokeathlonCourseData *data);
void ov96_02214044(Ov96App_02210C98 *work, u8 idx, s32 arg2);
void ov96_022141F8(Ov96App_02210C98 *work);
Ov96App_02210C98_Cpu *ov96_02214A24(enum HeapID heapId, s8 numCpu);
UnkStruct_ov96_021E9A78 *ov96_021E9A78(enum HeapID heapId, u32 flags, u32 param2);
void ov96_021E64B8(PokeathlonCourseData *data);
Sprite **ov96_021E61D8(PokeathlonCourseData *data, s32 y, UnkStruct_ov96_021E9A78 *res, SpriteList *list);
void ov96_021E6168(PokeathlonCourseData *data, s32 index, s32 arg2, Ov96SpriteResDesc *out);
PokeathlonMonPerf *ov96_021E60C0(PokeathlonCourseData *data, s32 q, s32 r);
s32 ov96_021E6104(void);
s32 ov96_021E6108(void *perf);
s32 ov96_021E6138(PokeathlonMonPerf *perf);
Sprite *ov96_021E64F8(PokeathlonCourseData *data, Ov96SpriteSetElem *elem, UnkStruct_ov96_021E9A78 *res, SpriteList *list, s32 arg4);
void ov96_021EAF94(Ov96SpriteSetElem *elem, s32 x, s32 y);
void ov96_0221359C(PokeathlonCourseData *data, s32 *tbl, s32 q, s32 j, Ov96App_02210C98_Unit *unit);
void ov96_02213444(Ov96App_02210C98_Mover *mover);
void ov96_02211DE4(Ov96App_02210C98 *work, Ov96App_02210C98_Packet *arg1);
void ov96_02211A24(Ov96App_02210C98 *work);
void ov96_02214A6C(Ov96App_02210C98_Cpu *cpu, int idx, Ov96App_02210C98_Unit *unit);
void ov96_02214B74(Ov96App_02210C98_Cpu *cpu, Ov96App_02210C98_Mover *movers);
void ov96_02214A9C(Ov96App_02210C98_Cpu *cpu);

BOOL ov96_02210C98(PokeathlonCourseData *data, int unused);

BOOL ov96_02210C98(PokeathlonCourseData *data, int unused) {
    Ov96App_02210C98 *work = PokeathlonCourse_GetHeapAllocPtr4(data);
    s32 i;
    s32 j;

    switch (PokeathlonCourse_GetField1ED(data)) {
    case 0: {
        ObjCharTransferTemplate tmpl;
        u8 k;

        Heap_Create(HEAP_ID_POKEATHLON, HEAP_ID_147, 0x50000);
        Main_SetVBlankIntrCB(NULL, NULL);
        Main_SetHBlankIntrCB(NULL, NULL);
        GfGfx_DisableEngineAPlanes();
        GfGfx_DisableEngineBPlanes();
        reg_GX_DISPCNT = reg_GX_DISPCNT & 0xFFFFE0FF;
        reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & 0xFFFFE0FF;
        ov96_022117CC();
        work = PokeathlonCourse_AllocPtr4FromHeap(data, sizeof(Ov96App_02210C98));
        MI_CpuFill8(work, 0, sizeof(Ov96App_02210C98));
        work->unk_81C = Heap_Alloc(HEAP_ID_147, 0x28);
        MI_CpuFill8(work->unk_81C, 0, 0x28);
        work->unk_4 = BgConfig_Alloc(HEAP_ID_147);
        ov96_021E6670(data, 8);
        tmpl.maxTasks = 0x85;
        tmpl.sizeMain = 0x40000;
        tmpl.sizeSub = 0x4000;
        tmpl.heapID = HEAP_ID_147;
        ov96_021E92B0(&tmpl, 0x10, HEAP_ID_147, GX_OBJVRAMMODE_CHAR_1D_256K, GX_OBJVRAMMODE_CHAR_1D_32K);
        NNS_G2dInitOamManagerModule();
        OamManager_Create(0, 0x7E, 0, 0x20, 1, 0x7E, 0, 0x20, HEAP_ID_147);
        work->unk_58 = HEAP_ID_147;
        FontID_Alloc(4, HEAP_ID_147);
        ov96_022118C4(work->unk_4);
        ov96_0221362C(work);
        ov96_022140F4(data);
        for (k = 0; k < 4; k++) {
            ov96_02214044(work, k, 0);
        }
        ov96_022141F8(work);
        gSystem.screensFlipped = 1;
        GfGfx_SwapDisplay();
        PokeathlonCourse_IncrementField1ED(data);
        break;
    }
    case 1:
        work->unk_750 = ov96_0221464C(work->unk_58, work->unk_4, data);
        work->unk_74C = ov96_02214A24(work->unk_58, 4 - PokeathlonCourse_GetParticipantCount(data));
        work->unk_744 = ov96_021E9A78(work->unk_58, 0xAAF, 1);
        ov96_021E64B8(data);
        PokeathlonCourse_IncrementField1ED(data);
        break;
    case 2: {
        Ov96SpriteMgr *mgr;
        Ov96SpriteMgrParam param = ov96_0221D238;
        Ov96App_02210C98_Mover *mover;

        mgr = ov96_021EB180(work->unk_58, &param);
        work->unk_0 = mgr;
        G2dRenderer_SetSubSurfaceCoords(&mgr->renderer, 0, 0x200000);
        G2dRenderer_SetMainSurfaceCoords(&mgr->renderer, 0, 0);
        work->unk_748 = ov96_021EA854(work->unk_58, 0xC, 8, work->unk_744, mgr->spriteList);
        ov96_021EB29C(mgr, 0, 0x65);
        ov96_021EB29C(mgr, 1, 0x66);
        ov96_021EB2BC(mgr, NARC_a_2_3_4, 0x12, 0x65, 1);
        ov96_021EB2F4(mgr, NARC_a_2_3_4, 0xF, 0x65, 1, 2);
        ov96_021EB334(mgr, NARC_a_2_3_4, 0x11, 0x65);
        ov96_021EB36C(mgr, NARC_a_2_3_4, 0x10, 0x65);
        ov96_021EB2BC(mgr, NARC_a_2_3_4, 0xE, 0x66, 2);
        ov96_021EB2F4(mgr, NARC_a_2_3_4, 0xB, 0x66, 2, 1);
        ov96_021EB334(mgr, NARC_a_2_3_4, 0xD, 0x66);
        ov96_021EB36C(mgr, NARC_a_2_3_4, 0xC, 0x66);
        ov96_021EB3A4(mgr);
        for (i = 0; i < 12; i++) {
            Ov96App_02210C98_Unit *unit = &work->unk_5C[i / 3][i % 3];

            unit->unk_4[0] = ov96_021EB3E4(mgr, 1, 1, 0x65, 2);
            ov96_021EB630(unit->unk_4[0], 5);
            for (j = 1; j < 4; j++) {
                unit->unk_4[j] = ov96_021EB3E4(mgr, 1, 1, 0x65, 7);
                ov96_021EB630(unit->unk_4[j], 0x2F);
            }
        }
        for (i = 0; i < 2; i++) {
            VecFx32 pos;

            mover = &work->unk_62C[i];
            mover->unk_0[0] = ov96_021EB3E4(mgr, 1, 1, 0x65, 3);
            mover->unk_0[1] = ov96_021EB3E4(mgr, 1, 1, 0x65, 8);
            ov96_021EB564(mover->unk_0[0], 0xA);
            ov96_021EB564(mover->unk_0[1], 0xD);
            ov96_021EB630(mover->unk_0[0], 0x2E);
            ov96_021EB630(mover->unk_0[1], 0x2D);
            ov96_02213444(mover);
            mover->unk_39 = 0;
            pos.x = 0x80000;
            pos.y = 0x68000;
            pos.z = 0;
            ov96_021EB588(mover->unk_0[0], &pos);
            ov96_021EB588(mover->unk_0[1], &pos);
            mover->unk_8 = pos;
            mover->unk_42 = 7;
            if (i == 0) {
                ov96_021EB52C(mover->unk_0[0], 1, 1);
                mover->unk_38 = 1;
            }
        }
        for (i = 0; i < 4; i++) {
            work->unk_6C4[i] = ov96_021EB3E4(mgr, 1, 1, 0x65, 5);
            ov96_021EB52C(work->unk_6C4[i], 1, 1);
            ov96_021EB564(work->unk_6C4[i], 1);
            ov96_021EB588(work->unk_6C4[i], &ov96_0221D3D8[i]);
            Sprite_SetRotationAndAffineType(work->unk_6C4[i]->sprite, ov96_0221D1F8[4 + i], 1);
            ov96_021EB630(work->unk_6C4[i], 3);
            for (j = 0; j < 2; j++) {
                struct Ov96Obj *obj = ov96_021EB3E4(mgr, 1, 1, 0x65, 6);

                ov96_021EB52C(obj, 1, 1);
                ov96_021EB564(obj, j + 2 * (i + 1));
                ov96_021EB588(obj, &ov96_0221D4B4[i * 2 + j]);
                ov96_021EB630(obj, 0x67);
            }
            work->unk_6D4[i] = ov96_021EB3E4(mgr, 1, 1, 0x65, 0xB);
            ov96_021EB588(work->unk_6D4[i], &ov96_0221D3A8[i]);
            ov96_021EB630(work->unk_6D4[i], 2);
            work->unk_6E4[i] = ov96_021EB3E4(mgr, 1, 1, 0x65, 0xC);
            ov96_021EB588(work->unk_6E4[i], &ov96_0221D3D8[i]);
            ov96_021EB630(work->unk_6E4[i], 0x66);
        }
        Sprite_SetDrawPriority(*ov96_021E61D8(data, 0, work->unk_744, mgr->spriteList), 1);
        ov96_02214718(mgr, work->unk_750, work->unk_744);
        PokeathlonCourse_IncrementField1ED(data);
        break;
    }
    case 3: {
        Ov96SpriteResDesc descs[12];
        Ov96SpriteResLoadParams params;

        for (i = 0; i < 12; i++) {
            ov96_021E6168(data, i / 3, i % 3, &descs[i]);
            params.unk_14[i] = ov96_021E6108(ov96_021E60C0(data, i / 3, i % 3));
        }
        params.runToEnd = 1;
        params.unk_4 = 0;
        params.unk_8 = 1;
        params.vramType = 0;
        params.screen = 1;
        ov96_021EA8A8(work->unk_748, 12, descs, &params, 0, 0);
        PokeathlonCourse_IncrementField1ED(data);
        break;
    }
    case 4: {
        Ov96App_02210C98_PosTbl tbl[3];
        s32 tbl2[0xBC / 4];
        u16 pos[3][2];
        VecFx32 v250;
        VecFx32 v208;
        VecFx32 n;
        s32 localPlayer;
        s32 q;
        s32 r;

        if (!ov96_021EAA00(work->unk_748)) {
            break;
        }
        localPlayer = ov96_021E5F24(data);
        PokeathlonCourse_SetVBlankIntrCB(work->unk_4);
        PokeathlonCourse_SetField1F4(data, 1);
        ReadWholeNarcMemberByIdPair(tbl, NARC_a_1_7_0, 11);
        for (i = 0; i < 12; i++) {
            Ov96SpriteSetElem *elem = ov96_021EAA04(work->unk_748, (u8)i);
            Ov96App_02210C98_Unit *unit;
            s32 sx;
            s32 sy;
            s32 kind;
            s32 u0;
            s32 u1;

            q = i / 3;
            r = i % 3;
            ov96_021EAB38(elem, 1);
            kind = ov96_021E6138(ov96_021E60C0(data, q, r));
            elem->unk_2C[0] = tbl[kind - 1].a;
            elem->unk_2C[1] = tbl[kind - 1].b;
            unit = &work->unk_5C[q][r];
            unit->unk_0 = elem;
            unit->unk_20 = elem->unk_2C[1];
            unit->unk_78 = 0;
            u0 = ov96_0221D408[q][r][0];
            u1 = ov96_0221D408[q][r][1];
            unit->unk_5C = 2;
            ov96_021EAC0C(elem, 2);
            ov96_021EAF94(elem, u0, u1);
            elem->unk_1C[0] = ov96_021E6104();
            ov96_021EB0A4(elem, u0, u1, &sx, &sy);
            unit->unk_14.x = sx << 12;
            unit->unk_14.y = sy << 12;
            unit->unk_30.x = sx << 12;
            unit->unk_30.y = sy << 12;
            unit->unk_24.x = sx << 12;
            unit->unk_24.y = sy << 12;
            if (q == ov96_021E5F24(data)) {
                ov96_021EABA8(elem, 8);
            } else {
                ov96_021EABA8(elem, 0x10);
            }
            ov96_021EABDC(elem, 0x14);
            if (q == localPlayer) {
                pos[r][0] = sx;
                pos[r][1] = sy;
                ov96_021E64F8(data, elem, work->unk_744, work->unk_0->spriteList, 1);
            }
        }
        ov96_021E62AC(data, 0, work->unk_744, work->unk_0->spriteList, 1, 3, pos[0]);
        if (ov96_021E5F24(data) == 0) {
            ReadWholeNarcMemberByIdPair(tbl2, NARC_a_1_7_0, 8);
            for (q = 0; q < 4; q++) {
                work->unk_734[q] = 12;
                for (j = 0; j < 3; j++) {
                    ov96_0221359C(data, tbl2, (u8)q, (u8)j, &work->unk_5C[q][j]);
                    ov96_02214A6C(work->unk_74C, (u8)(j + q * 3), &work->unk_5C[q][j]);
                }
            }
            ov96_02214B74(work->unk_74C, work->unk_62C);
            ov96_02214A9C(work->unk_74C);
            n = ov96_0221D220;
            VEC_Normalize(&n, &n);
            v250 = ov96_0221D250;
            work->unk_754[0] = v250;
            work->unk_754[1] = v250;
            work->unk_754[1].x = -work->unk_754[1].x;
            v208 = ov96_0221D208;
            work->unk_754[2] = v208;
            work->unk_754[3] = v208;
            work->unk_754[3].y = -work->unk_754[3].y;
            work->unk_754[4] = n;
            work->unk_754[5] = n;
            work->unk_754[5].x = -work->unk_754[5].x;
            work->unk_754[6] = n;
            work->unk_754[6].y = -work->unk_754[6].y;
            work->unk_754[7] = n;
            work->unk_754[7].x = -work->unk_754[7].x;
            work->unk_754[7].y = -work->unk_754[7].y;
        }
        if (ov96_021E5F24(data) == 0) {
            ov96_02211DE4(work, ov96_021E8A20((u8 *)PokeathlonCourse_GetDataCopyArea(data) + 0x28));
        }
        ov96_02211A24(work);
        ov96_022147FC(work->unk_750);
        GfGfx_EngineATogglePlanes(GX_PLANEMASK_OBJ, 1);
        GfGfx_EngineBTogglePlanes(GX_PLANEMASK_OBJ, 1);
        work->unk_738 = 0xA8C;
        ov96_0221490C(work->unk_750, work->unk_738);
        sub_0203A994(2);
        BeginNormalPaletteFade(2, 3, 3, 0, 6, 1, work->unk_58);
        PokeathlonCourse_IncrementField1ED(data);
        break;
    }
    case 5:
        if (IsPaletteFadeFinished()) {
            return TRUE;
        }
        break;
    }
    return FALSE;
}
#endif
