#include "global.h"

// PC form: on the DS this function is still asm (asm/overlay_96_022044A0_022047EC.s, 0x6C0-byte work area); the C form
// sizes the work area with sizeof(Ov96HurdleWork), which holds pointers.
#if defined(SDK_PORT)
#include "pokeathlon/pokeathlon.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "filesystem_files_def.h"
#include "font.h"
#include "gf_gfx_planes.h"
#include "heap.h"
#include "obj_char_transfer.h"
#include "oam_manager.h"
#include "sprite.h"
#include "system.h"
#include "unk_0200FA24.h"
#include "math_util.h"
#include "unk_0200B150.h"
#include "unk_0203A3B0.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "overlay_96_ov96hurdle_work.h"
#include "overlay_96_sprite_res_man.h"
#include "overlay_96_unk_struct_ov96_021e9a78.h"

typedef struct Ov96StatTable {
    s32 rows[5][5];
} Ov96StatTable;

void ov96_02204F20(void);
void ov96_02204F40(BgConfig *bgConfig);
void ov96_02207740(Ov96HurdleWork *work);
struct Ov96HurdleHud *ov96_02207CCC(enum HeapID heapID, BgConfig *bgConfig, PokeathlonCourseData *course);
struct Ov96HurdleCpu *ov96_02208AA8(enum HeapID heapId, s8 count);
void ov96_02208AE8(struct Ov96HurdleCpu *cpu, s32 idx, Ov96HurdleRunner *runner);
UnkStruct_ov96_021E9A78 *ov96_021E9A78(enum HeapID heapId, u32 flags, u32 param2);
void ov96_021E92B0(ObjCharTransferTemplate *param_1, s32 param_2, enum HeapID param_3, GXOBJVRamModeChar param_4, GXOBJVRamModeChar param_5);
void ov96_02207E7C(struct Ov96HurdleHud *hud, Ov96SpriteMgr *mgr);
void ov96_022050B4(Ov96SpriteMgr *mgr);
void ov96_022050F8(Ov96HurdleWork *work, Ov96SpriteMgr *mgr);
void ov96_02207F18(struct Ov96HurdleHud *hud, Ov96SpriteMgr *mgr, UnkStruct_ov96_021E9A78 *res);
Sprite **ov96_021E6290(void *data, s32 arg1, UnkStruct_ov96_021E9A78 *arg2, Ov96SpriteMgr *arg3);
void ov96_021E6168(PokeathlonCourseData *data, s32 index, s32 arg2, Ov96SpriteResDesc *out);
PokeathlonMonPerf *ov96_021E60C0(PokeathlonCourseData *arg0, s32 arg1, s32 arg2);
s32 ov96_021E6108(void *arg0);
s32 ov96_021E6138(PokeathlonMonPerf *arg0);
s32 ov96_021E6104(void);
void ov96_022080F4(struct Ov96HurdleHud *hud, Ov96HurdlePoint *pts);
void ov96_02208250(struct Ov96HurdleHud *hud, Ov96SpriteResDesc *descs);
void ov96_022082BC(struct Ov96HurdleHud *hud, u32 param_2, u32 param_3);
void ov96_02208784(struct Ov96HurdleHud *hud, s32 param_2);
void ov96_02208740(struct Ov96HurdleHud *hud, s32 arg1);
void ov96_022077F4(Ov96HurdleWork *work);
void ov96_02206E88(PokeathlonCourseData *data, Ov96StatTable *table, int participant, u8 mon, Ov96HurdleRunner *out);
void ov96_02205AFC(Ov96HurdleWork *work, Ov96HurdleRace *pkt);
void *ov96_021E8A20(void *ptr);
void ov96_02205048(Ov96HurdleWork *work);
BOOL ov96_021E5F24(PokeathlonCourseData *data);
void ov96_021EAC0C(Ov96SpriteSetElem *elem, s32 state);
extern Ov96SpriteMgrParam ov96_0221CAD4;
BOOL ov96_022047EC(PokeathlonCourseData *data);

BOOL ov96_022047EC(PokeathlonCourseData *data) {
    Ov96HurdleWork *work = PokeathlonCourse_GetHeapAllocPtr4(data);

    switch (PokeathlonCourse_GetField1ED(data)) {
    case 0: {
        ObjCharTransferTemplate objTemplate;

        Heap_Create(HEAP_ID_POKEATHLON, HEAP_ID_139, 0x68000);
        Main_SetVBlankIntrCB(NULL, NULL);
        Main_SetHBlankIntrCB(NULL, NULL);
        GfGfx_DisableEngineAPlanes();
        GfGfx_DisableEngineBPlanes();
        reg_GX_DISPCNT = reg_GX_DISPCNT & 0xFFFFE0FF;
        reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & 0xFFFFE0FF;
        ov96_02204F20();
        work = PokeathlonCourse_AllocPtr4FromHeap(data, sizeof(Ov96HurdleWork));
        MI_CpuFill8(work, 0, sizeof(Ov96HurdleWork));
        work->bgConfig = BgConfig_Alloc(HEAP_ID_139);
        PokeathlonCourse_SetField3A4(data, (u8 *)&work->unk_374, (u8 *)&work->unk_378, 4);
        ov96_021E6670(data, 8);
        objTemplate.maxTasks = 0xCA;
        objTemplate.sizeMain = 0x40000;
        objTemplate.sizeSub = 0x4000;
        objTemplate.heapID = HEAP_ID_139;
        ov96_021E92B0(&objTemplate, 0x16, HEAP_ID_139, GX_OBJVRAMMODE_CHAR_1D_128K, GX_OBJVRAMMODE_CHAR_1D_32K);
        NNS_G2dInitOamManagerModule();
        OamManager_Create(0, 0x7E, 0, 0x20, 0, 0x7E, 0, 0x20, HEAP_ID_139);
        work->heapId = HEAP_ID_139;
        FontID_Alloc(FONT_UNK_4, HEAP_ID_139);
        ov96_02204F40(work->bgConfig);
        ov96_02207740(work);
        gSystem.screensFlipped = 1;
        GfGfx_SwapDisplay();
        PokeathlonCourse_IncrementField1ED(data);
        break;
    }
    case 1:
        work->hud = ov96_02207CCC(work->heapId, work->bgConfig, data);
        work->cpu = ov96_02208AA8(work->heapId, 4 - PokeathlonCourse_GetParticipantCount(data));
        work->unk_344 = ov96_021E9A78(work->heapId, 0x2BF, 1);
        PokeathlonCourse_IncrementField1ED(data);
        break;
    case 2: {
        Ov96SpriteMgrParam mgrParam = ov96_0221CAD4;

        work->unk_20 = ov96_021EB180(work->heapId, &mgrParam);
        ov96_021EB5C8(work->unk_20, 0, 0, 0, 0xAF << 14);
        work->unk_348 = ov96_021EA854(work->heapId, 12, 2, work->unk_344, work->unk_20->spriteList);
        ov96_021EB29C(work->unk_20, 0, 0x65);
        ov96_021EB29C(work->unk_20, 1, 0x66);
        ov96_021EB29C(work->unk_20, 2, 0x67);
        ov96_021EB29C(work->unk_20, 3, 0x68);
        ov96_02207E7C(work->hud, work->unk_20);
        ov96_022050B4(work->unk_20);
        ov96_021EB3A4(work->unk_20);
        Sprite_SetDrawPriority(*ov96_021E6290(data, 0, work->unk_344, work->unk_20), 1);
        ov96_022050F8(work, work->unk_20);
        ov96_02207F18(work->hud, work->unk_20, work->unk_344);
        PokeathlonCourse_IncrementField1ED(data);
        break;
    }
    case 3: {
        Ov96SpriteResDesc descs[12];
        Ov96HurdlePoint points[12];
        Ov96SpriteResLoadParams params;
        s32 i;

        for (i = 0; i < 12; i++) {
            ov96_021E6168(data, i / 3, i % 3, &descs[i]);
            params.unk_14[i] = ov96_021E6108(ov96_021E60C0(data, i / 3, i % 3));
            points[i].x = descs[i].species;
            points[i].y = descs[i].unk_2;
        }
        ov96_022080F4(work->hud, points);
        ov96_02208250(work->hud, &descs[(u8)ov96_021E5F24(data) * 3]);
        ov96_022082BC(work->hud, 0, 1);
        ov96_022082BC(work->hud, 1, 2);
        params.runToEnd = FALSE;
        params.unk_4 = 2;
        params.unk_8 = 0;
        params.vramType = 1;
        params.screen = NNS_G2D_VRAM_TYPE_2DMAIN;
        ov96_021EA8A8(work->unk_348, 12, descs, &params, 0, 0);
        ov96_02208784(work->hud, ov96_021E5F24(data));
        PokeathlonCourse_IncrementField1ED(data);
        break;
    }
    case 4: {
        s32 table[18];
        Ov96StatTable stats;
        Ov96HurdlePoint pos;
        s32 selfIdx;
        s32 i;
        s32 k;
        s32 j;

        if (!ov96_021EAA00(work->unk_348)) {
            break;
        }
        selfIdx = ov96_021E5F24(data);
        PokeathlonCourse_SetVBlankIntrCB(work->bgConfig);
        PokeathlonCourse_SetField1F4(data, 1);
        ReadWholeNarcMemberByIdPair(table, NARC_a_1_7_0, 14);
        for (i = 0; i < 12; i++) {
            Ov96SpriteSetElem *elem = ov96_021EAA04(work->unk_348, (u8)i);
            Ov96HurdleRunner *runner;
            s32 col = i % 3;
            s32 row = i / 3;
            s32 rowOffs;
            s32 sprX;
            s32 idx;

            if (col == 0) {
                ov96_021EAB38(elem, 1);
            }
            idx = ov96_021E6138(ov96_021E60C0(data, row, col));
            ov96_021EAF70(elem, table[idx * 2 - 2], table[idx * 2 - 1]);
            elem = ov96_021EAA04(work->unk_348, (u8)i);
            runner = &work->runners[row];
            runner->unk_00[col] = elem;
            runner->unk_B0 = 1;
            rowOffs = row * 32;
            sprX = rowOffs + 0x80;
            ov96_021EAC0C(elem, 1);
            ov96_021EAF94(elem, sprX, 0x60);
            ov96_021EAF6C(elem, ov96_021E6104());
            runner->pos.x = (rowOffs + 0xD0) << 12;
            runner->pos.y = 0x1A << 16;
            ov96_021EABDC(elem, 0xBB8);
            if (row == selfIdx && col == 0) {
                s32 spriteY;
                s32 spriteX;

                ov96_021EB0A4(elem, sprX, 0x60, &spriteX, &spriteY);
                pos.x = 0x80;
                pos.y = spriteY;
            }
        }
        ReadWholeNarcMemberByIdPair(&stats, NARC_a_1_7_0, 4);
        work->unk_50C = 0x708;
        ov96_02208740(work->hud, work->unk_50C);
        ov96_022077F4(work);
        for (k = 0; k < 4; k++) {
            work->unk_334[k] = 0;
            for (j = 0; j < 3; j++) {
                ov96_02206E88(data, &stats, (u8)k, (u8)j, &work->runners[k]);
            }
            if (!ov96_021E5F24(data)) {
                ov96_02208AE8(work->cpu, (u8)k, &work->runners[k]);
            }
            work->runners[k].unk_98 = k;
        }
        if (!ov96_021E5F24(data)) {
            ov96_02205AFC(work, ov96_021E8A20(PokeathlonCourse_GetDataCopyArea(data) + 0x28));
        }
        ov96_021E634C(data, 0, work->unk_344, work->unk_20, 1, 1, &pos.x);
        ov96_02205048(work);
        GfGfx_EngineATogglePlanes(0x10, 1);
        GfGfx_EngineBTogglePlanes(0x10, 1);
        ScheduleSetBgPosText(work->bgConfig, 0, BG_POS_OP_SET_X, work->runners[selfIdx].pos.x / 0x1000 - 0x80);
        ScheduleSetBgPosText(work->bgConfig, 0, BG_POS_OP_SET_Y, work->runners[selfIdx].pos.y / 0x1000 - 0x60);
        sub_0203A994(1);
        PokeathlonCourse_IncrementField1ED(data);
        break;
    }
    case 5:
        if (!ov96_021E5F24(data)) {
            work->unk_374 = LCRandom() % 20;
        }
        PokeathlonCourse_IncrementField1ED(data);
        break;
    case 6:
        return TRUE;
    }
    return FALSE;
}
#endif
