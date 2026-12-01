#include "global.h"

// PC form: on the DS this state machine is still asm (asm/overlay_96_021EF610_021F008C.s, same 0x7F4 / 0x28 allocations);
// the C form sizes the block with sizeof(Ov96ArenaWork), which holds pointers, and reaches every field by name.
#if defined(SDK_PORT)
#include "pokeathlon/pokeathlon.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "filesystem.h"
#include "filesystem_files_def.h"
#include "font.h"
#include "gf_gfx_planes.h"
#include "heap.h"
#include "obj_char_transfer.h"
#include "palette.h"
#include "sprite.h"
#include "system.h"
#include "unk_0200B150.h"
#include "unk_0203A3B0.h"
#include "overlay_96_arena_cpu.h"
#include "overlay_96_ov96_arena_work.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "overlay_96_sprite_res_man.h"

extern const Ov96SpriteMgrParam ov96_0221BC70;
extern const u16 ov96_0221BDD4[4][3][2];

BOOL ov96_021F010C(PokeathlonCourseData *data, int unused);
void ov96_021E92B0(ObjCharTransferTemplate *template, u32 count, enum HeapID heapID, GXOBJVRamModeChar modeMain, GXOBJVRamModeChar modeSub);
UnkStruct_ov96_021E9A78 *ov96_021E9A78(enum HeapID heapId, u32 flags, u32 param2);
void ov96_021F0A5C(void);
void ov96_021F0BD4(BgConfig *bgConfig);
void ov96_021F2EC8(Ov96ArenaWork *work);
struct Ov96Hud *ov96_021F3BF0(enum HeapID heapID, BgConfig *bgConfig, PokeathlonCourseData *data);
Ov96ArenaCpu *ov96_021F3390(enum HeapID heapId, u8 count, BOOL flag);
void *ov96_021F30A4(enum HeapID heapID);
void ov96_021F3E58(struct Ov96Hud *arg0);
void ov96_021E64B8(PokeathlonCourseData *data);
void ov96_021F3E60(Ov96SpriteMgr *mgr);
void ov96_021F3EC0(Ov96SpriteMgr *mgr, struct Ov96Hud *arg1);
void ov96_021F3F80(Ov96SpriteMgr *mgr, struct Ov96Hud *arg1);
void ov96_021F30C4(void *arg0, Ov96SpriteMgr *mgr);
Sprite **ov96_021E61D8(PokeathlonCourseData *data, s32 arg1, UnkStruct_ov96_021E9A78 *resSrc, SpriteList *spriteList);
void ov96_021E6168(PokeathlonCourseData *data, s32 index, s32 arg2, Ov96SpriteResDesc *out);
PokeathlonMonPerf *ov96_021E60C0(PokeathlonCourseData *data, s32 arg1, s32 arg2);
s32 ov96_021E6108(PokeathlonMonPerf *perf);
s32 ov96_021E6138(PokeathlonMonPerf *perf);
s32 ov96_021E6104(void);
Sprite *ov96_021E64F8(PokeathlonCourseData *data, Ov96SpriteSetElem *elem, UnkStruct_ov96_021E9A78 *resSrc, SpriteList *spriteList, s32 arg4);
void ov96_021F2B24(PokeathlonCourseData *data, void *arg1, s32 arg2, s32 arg3, Ov96ArenaMon *mon);
void ov96_021F33E0(Ov96ArenaCpu *cpu, s32 idx, s32 arg2, u16 *arg3, VecFx32 *pos, s32 *state, VecFx32 *target, Ov96SpriteSetElem *spr);
void ov96_021F31F0(void *arg0, u8 arg1);
void ov96_021F0D60(Ov96ArenaWork *work);
void ov96_021F424C(struct Ov96Hud *arg0);
void ov96_021F0F04(Ov96ArenaWork *work, u8 *param_2);
void NNS_G2dInitOamManagerModule(void);

BOOL ov96_021F010C(PokeathlonCourseData *data, int unused) {
    Ov96ArenaWork *work = PokeathlonCourse_GetHeapAllocPtr4(data);
    s32 i;

    switch (PokeathlonCourse_GetField1ED(data)) {
    case 0: {
        ObjCharTransferTemplate charTemplate;

        Heap_Create(HEAP_ID_POKEATHLON, HEAP_ID_140, 0x50000);
        Main_SetVBlankIntrCB(NULL, NULL);
        Main_SetHBlankIntrCB(NULL, NULL);
        GfGfx_DisableEngineAPlanes();
        GfGfx_DisableEngineBPlanes();
        reg_GX_DISPCNT = reg_GX_DISPCNT & 0xFFFFE0FF;
        reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & 0xFFFFE0FF;
        ov96_021F0A5C();
        work = PokeathlonCourse_AllocPtr4FromHeap(data, sizeof(Ov96ArenaWork));
        MI_CpuFill8(work, 0, sizeof(Ov96ArenaWork));
        work->unk_7F0 = Heap_Alloc(HEAP_ID_140, OV96_ARENA_SCRATCH_SIZE);
        MI_CpuFill8(work->unk_7F0, 0, OV96_ARENA_SCRATCH_SIZE);
        work->bgConfig = BgConfig_Alloc(HEAP_ID_140);
        ov96_021E6670(data, 8);
        charTemplate.maxTasks = 0x68;
        charTemplate.sizeMain = 0x40000;
        charTemplate.sizeSub = 0x4000;
        charTemplate.heapID = HEAP_ID_140;
        ov96_021E92B0(&charTemplate, 0x16, HEAP_ID_140, (GXOBJVRamModeChar)0x300010, (GXOBJVRamModeChar)0x10);
        NNS_G2dInitOamManagerModule();
        OamManager_Create(0, 0x7E, 0, 0x20, 0, 0x7E, 0, 0x20, HEAP_ID_140);
        work->heapId = HEAP_ID_140;
        FontID_Alloc(FONT_UNK_4, HEAP_ID_140);
        ov96_021F0BD4(work->bgConfig);
        ov96_021F2EC8(work);
        gSystem.screensFlipped = 1;
        GfGfx_SwapDisplay();
        PokeathlonCourse_IncrementField1ED(data);
        return FALSE;
    }
    case 1:
        work->unk_774 = ov96_021F3BF0(work->heapId, work->bgConfig, data);
        work->cpu = ov96_021F3390(work->heapId, 4 - PokeathlonCourse_GetParticipantCount(data), PokeathlonCourse_GetMode(data));
        work->resSrc = ov96_021E9A78(work->heapId, 0xAA7, 1);
        work->unk_72C = ov96_021F30A4(work->heapId);
        work->fx.unk_20 = work->unk_72C;
        ov96_021F3E58(work->unk_774);
        ov96_021E64B8(data);
        PokeathlonCourse_IncrementField1ED(data);
        return FALSE;
    case 2: {
        Ov96SpriteMgrParam mgrParam = ov96_0221BC70;
        struct Ov96Obj *obj;

        work->unk_18 = ov96_021EB180(work->heapId, &mgrParam);
        ov96_021EB5C8(work->unk_18, 0, 0, 0, 0x200000);
        work->spriteSet = ov96_021EA854(work->heapId, 0xC, 5, work->resSrc, work->unk_18->spriteList);
        ov96_021EB29C(work->unk_18, 0, 0x65);
        ov96_021EB29C(work->unk_18, 1, 0x68);
        ov96_021EB29C(work->unk_18, 2, 0x66);
        ov96_021EB29C(work->unk_18, 3, 0x67);
        ov96_021EB29C(work->unk_18, 4, 0x69);
        ov96_021EB2BC(work->unk_18, 0xA7, 3, 0x65, 1);
        ov96_021EB2F4(work->unk_18, 0xA7, 0, 0x65, 1, 1);
        ov96_021EB334(work->unk_18, 0xA7, 2, 0x65);
        ov96_021EB36C(work->unk_18, 0xA7, 1, 0x65);
        ov96_021EB2BC(work->unk_18, 0xA7, 0x1C, 0x68, 1);
        ov96_021EB2F4(work->unk_18, 0xA7, 0x19, 0x68, 1, 1);
        ov96_021EB334(work->unk_18, 0xA7, 0x1B, 0x68);
        ov96_021EB36C(work->unk_18, 0xA7, 0x1A, 0x68);
        ov96_021EB2BC(work->unk_18, 0xA7, 0x20, 0x69, 2);
        ov96_021EB2F4(work->unk_18, 0xA7, 0x1D, 0x69, 2, 5);
        ov96_021EB334(work->unk_18, 0xA7, 0x1F, 0x69);
        ov96_021EB36C(work->unk_18, 0xA7, 0x1E, 0x69);
        ov96_021F3E60(work->unk_18);
        ov96_021EB3A4(work->unk_18);
        for (i = 0; i < 8; i++) {
            ov96_021EB408(work->unk_18, 2, 1, 0x65, 2);
        }
        for (i = 0; i < 12; i++) {
            ov96_021EB408(work->unk_18, 1, 1, 0x68, 4);
            ov96_021EB408(work->unk_18, 1, 1, 0x68, 7);
        }
        ov96_021F30C4(work->unk_72C, work->unk_18);
        for (i = 0; i < 12; i++) {
            Ov96ArenaMon *mon = &work->mon[i / 3][i % 3];

            obj = ov96_021EB4F4(work->unk_18, 0x68, 4);
            mon->sprFront = obj;
            Sprite_SetDrawPriority(ov96_021EB5B8(obj), 2);
            obj = ov96_021EB4F4(work->unk_18, 0x68, 7);
            mon->sprBack = obj;
            Sprite_SetDrawPriority(ov96_021EB5B8(obj), 4);
        }
        work->unk_1C = *ov96_021E61D8(data, 0, work->resSrc, work->unk_18->spriteList);
        Sprite_SetDrawPriority(work->unk_1C, 1);
        ov96_021F3EC0(work->unk_18, work->unk_774);
        ov96_021F3F80(work->unk_18, work->unk_774);
        PokeathlonCourse_IncrementField1ED(data);
        return FALSE;
    }
    case 3: {
        Ov96SpriteResDesc descs[12];
        Ov96SpriteResLoadParams params;

        for (i = 0; i < 12; i++) {
            Ov96ArenaMon *mon = &work->mon[i / 3][i % 3];

            ov96_021E6168(data, i / 3, i % 3, &descs[i]);
            params.unk_14[i] = ov96_021E6108(ov96_021E60C0(data, i / 3, i % 3));
            ov96_021E8BB4(&descs[i], work->heapId, mon->pltt);
            MI_CpuCopy8(mon->pltt, mon->plttGray, sizeof(mon->pltt));
            TintPalette_GrayScale(mon->plttGray, 0x10);
        }
        params.runToEnd = FALSE;
        params.unk_4 = 1;
        params.unk_8 = 0;
        params.vramType = 1;
        params.screen = NNS_G2D_VRAM_TYPE_2DMAIN;
        ov96_021EA8A8(work->spriteSet, 12, descs, &params, 0, 0);
        PokeathlonCourse_IncrementField1ED(data);
        return FALSE;
    }
    case 4: {
        u32 perfTbl[3][2];
        u8 posTbl[0x48];
        u16 startPos[3][2];
        s32 selfPlayer;
        s32 j;

        if (ov96_021EAA00(work->spriteSet) == 0) {
            return FALSE;
        }
        selfPlayer = ov96_021E5F24(data);
        PokeathlonCourse_SetVBlankIntrCB(work->bgConfig);
        PokeathlonCourse_SetField1F4(data, 1);
        ReadWholeNarcMemberByIdPair(perfTbl, NARC_a_1_7_0, 0xB);
        for (i = 0; i < 12; i++) {
            s32 player = i / 3;
            s32 slot = i % 3;
            Ov96ArenaMon *mon = &work->mon[player][slot];
            Ov96SpriteSetElem *elem;
            Ov96SpriteResEntry *entry;
            VecFx32 scale = { 0, 0, 0 };
            s32 size;
            s32 half;
            s32 x;
            s32 y;
            u32 hitX;
            u32 hitY;
            s32 tblIdx;

            elem = ov96_021EAA04(work->spriteSet, (u8)i);
            ov96_021EAB38(elem, 1);
            tblIdx = ov96_021E6138(ov96_021E60C0(data, player, slot));
            ov96_021EAF70(elem, perfTbl[tblIdx - 1][0], perfTbl[tblIdx - 1][1]);
            elem = ov96_021EAA04(work->spriteSet, (u8)i);
            entry = ov96_021EAA20(elem);
            mon->spr = elem;
            mon->state = 1;
            size = ov96_021E90FC(entry);
            if (ov96_021E8BB0(entry)->isLarge != 0) {
                scale.x = 0x20000;
                half = 0x40 - size;
            } else {
                scale.x = 0x10000;
                half = 0x20 - size;
            }
            scale.y = (size + half / 2) << 12;
            hitX = ov96_0221BDD4[player][slot][0];
            hitY = ov96_0221BDD4[player][slot][1];
            mon->unk_40 = 2;
            ov96_021EAC0C(elem, 2);
            ov96_021EAF94(elem, hitX, hitY);
            ov96_021EAF6C(elem, ov96_021E6104());
            ov96_021EB0A4(elem, hitX, hitY, &x, &y);
            mon->unk_0C.x = x << 12;
            mon->unk_0C.y = y << 12;
            mon->pos.x = x << 12;
            mon->pos.y = y << 12;
            mon->unk_1C.x = x << 12;
            mon->unk_1C.y = y << 12;
            if (player == ov96_021E5F24(data)) {
                ov96_021EABA8(elem, 5);
            } else {
                ov96_021EABA8(elem, 6);
            }
            ov96_021EABF4(elem, &scale);
            if (ov96_021E5F24(data) == 0) {
                ov96_021F0F04(work, ov96_021E8A20(PokeathlonCourse_GetDataCopyArea(data) + 0x28));
            }
            if (player == selfPlayer) {
                startPos[slot][0] = x;
                startPos[slot][1] = y;
                Sprite_SetDrawPriority(ov96_021E64F8(data, elem, work->resSrc, work->unk_18->spriteList, 1), 3);
            }
        }
        ov96_021E62AC(data, 0, work->resSrc, work->unk_18->spriteList, 1, 3, startPos[0]);
        ReadWholeNarcMemberByIdPair(posTbl, NARC_a_1_7_0, 1);
        for (i = 0; i < 4; i++) {
            work->unk_720[i] = 12;
            for (j = 0; j < 3; j++) {
                Ov96ArenaMon *mon = &work->mon[i][j];

                ov96_021F2B24(data, posTbl, (u8)i, (u8)j, mon);
                ov96_021F33E0(work->cpu, (u8)(j + i * 3), mon->unk_8A, &mon->unk_8E, &mon->pos, &mon->state, &mon->unk_1C, mon->spr);
            }
        }
        work->unk_730 = 0;
        work->unk_732 = 0;
        work->fx.unk_28 = 12;
        ov96_021F31F0(work->unk_72C, (u8)work->unk_730);
        G2_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_BG0, 12, 4);
        work->unk_74B = 12;
        ov96_021F0D60(work);
        ov96_021F424C(work->unk_774);
        GfGfx_EngineATogglePlanes(0x10, 1);
        GfGfx_EngineBTogglePlanes(0x10, 1);
        sub_0203A994(1);
        PokeathlonCourse_IncrementField1ED(data);
        return FALSE;
    }
    case 5:
        return TRUE;
    default:
        return FALSE;
    }
}
#endif
