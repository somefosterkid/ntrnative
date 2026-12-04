#include "global.h"

typedef struct Ov96SortItem {
    u8 filler_00[0x10];
    s16 score;
} Ov96SortItem;

typedef struct Ov96SortNode {
    struct Ov96SortNode *prev;
    struct Ov96SortNode *next;
    Ov96SortItem *item;
} Ov96SortNode;

u8 ov96_022014A4(Ov96SortItem **items, Ov96SortItem **out);

u8 ov96_022014A4(Ov96SortItem **items, Ov96SortItem **out) {
    u8 count;
    Ov96SortNode nodes[17];
    u8 i;
    u8 j;
    Ov96SortNode *node;
    Ov96SortNode *cur;

    nodes[0].prev = &nodes[1];
    nodes[0].next = &nodes[1];
    count = 0;
    nodes[0].item = NULL;
    for (i = count; i < 16; i++) {
        node = &nodes[i + 1];
        node->item = items[i];
        node->next = NULL;
        node->prev = NULL;
        cur = &nodes[0];
        for (j = 0; j < i; j++) {
            cur = cur->next;
            if (cur->item->score < node->item->score) {
                cur->prev->next = node;
                node->prev = cur->prev;
                node->next = cur;
                cur->prev = node;
                break;
            }
        }
        if (j == i) {
            cur->next = node;
            node->prev = cur;
        }
    }
    j = 0;
    {
        Ov96SortNode *p;
        s16 t;

        t = nodes[0].next->item->score;
        p = &nodes[0];
        for (; j < 16; j++) {
            p = p->next;
            out[j] = p->item;
            if (t == out[j]->score) {
                count++;
            }
        }
    }
    GF_ASSERT(count != 0);
    return count;
}


// PC form: on the DS this function is still asm (asm/overlay_96_02200E80_0220146C.s, same 0x5F4 allocation); the C
// form sizes the block with sizeof(Ov96_02203468Work), which holds pointers, and goes through the typed fields.
#if defined(SDK_PORT)
#include "constants/heap.h"

#include "bg_window.h"
#include "error_handling.h"
#include "filesystem.h"
#include "filesystem_files_def.h"
#include "font.h"
#include "gf_gfx_planes.h"
#include "heap.h"
#include "obj_char_transfer.h"
#include "pokeathlon/pokeathlon.h"
#include "pokemon.h"
#include "screen_fade.h"
#include "sprite.h"
#include "system.h"
#include "unk_02009D48.h"
#include "unk_0200B150.h"
#include "unk_0203A3B0.h"
#include "overlay_96_ov96_02203468work.h"
#include "overlay_96_unk_struct_ov96_022044a0.h"
#include "overlay_96_ov96_pic_panel.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "overlay_96_sprite_res_man.h"

#define OV96_NUM_MONS  12
#define OV96_NUM_SLOTS 9

BOOL ov96_02201558(PokeathlonCourseData *course, int unused);
void ov96_02201C90(void);
void ov96_02201CB0(BgConfig *bgConfig);
void ov96_02201E10(Ov96_02203468Work *work, s32 arg1);
void ov96_02201E70(Ov96SpriteMgr *mgr);
void ov96_02201EF0(Ov96_02203468Work *work, void *mgr, s32 arg2);
void ov96_02202738(Ov96_02203468Work *work, Ov96Packet *pkt);
void ov96_02203310(Ov96_02203468Work *work);
void ov96_0220382C(Ov96_02203468Work *work, PokeathlonCourseData *course);
void ov96_021E92B0(ObjCharTransferTemplate *template, s32 arg1, enum HeapID heapID, GXOBJVRamModeChar modeMain, GXOBJVRamModeChar modeSub);
UnkStruct_ov96_021E9A78 *ov96_021E9A78(enum HeapID heapID, u32 flags, u32 param2);
Sprite **ov96_021E61D8(PokeathlonCourseData *course, s32 y, UnkStruct_ov96_021E9A78 *resSrc, SpriteList *spriteList);
void ov96_021E6168(PokeathlonCourseData *data, s32 index, s32 arg2, Ov96SpriteResDesc *out);
PokeathlonMonPerf *ov96_021E60C0(PokeathlonCourseData *arg0, s32 arg1, s32 arg2);
s32 ov96_021E6108(void *arg0);
void ov96_0220329C(PokeathlonCourseData *course, u8 *stats, s32 participant, s32 mon, Ov96_02203468Work_Item *item);
void ov96_022043AC(UnkStruct_ov96_022044A0 *tbl, u32 index, Ov96_02203468Work_Item *item, Ov96_02203468Work_Ball *ball);
UnkStruct_ov96_022044A0 *ov96_02204364(enum HeapID heapID, s8 count);

extern const Ov96SpriteMgrParam ov96_0221C7B8;
extern const s32 ov96_0221C7D0[3];
extern const s32 ov96_0221C8C8[OV96_NUM_SLOTS];
extern const s32 ov96_0221C8EC[OV96_NUM_SLOTS];
extern const u8 ov96_0221CA1C[OV96_NUM_SLOTS];

BOOL ov96_02201558(PokeathlonCourseData *course, int unused) {
    Ov96_02203468Work *work = PokeathlonCourse_GetHeapAllocPtr4(course);

    switch (PokeathlonCourse_GetField1ED(course)) {
    case 0: {
        ObjCharTransferTemplate template;

        Heap_Create(HEAP_ID_POKEATHLON, HEAP_ID_146, 0x40000);
        Main_SetVBlankIntrCB(NULL, NULL);
        Main_SetHBlankIntrCB(NULL, NULL);
        GfGfx_DisableEngineAPlanes();
        GfGfx_DisableEngineBPlanes();
        reg_GX_DISPCNT = reg_GX_DISPCNT & 0xFFFFE0FF;
        reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & 0xFFFFE0FF;
        ov96_02201C90();
        work = PokeathlonCourse_AllocPtr4FromHeap(course, sizeof(Ov96_02203468Work));
        MI_CpuFill8(work, 0, sizeof(Ov96_02203468Work));
        work->unk_598 = Heap_Alloc(HEAP_ID_146, 0x28);
        MI_CpuFill8(work->unk_598, 0, 0x28);
        work->bgConfig = BgConfig_Alloc(HEAP_ID_146);
        ov96_021E6670(course, 8);
        template.maxTasks = 0x73;
        template.sizeMain = 0x40000;
        template.sizeSub = 0x40000 >> 4;
        template.heapID = PokeathlonCourse_GetHeapID(course);
        ov96_021E92B0(&template, 0x16, HEAP_ID_146, GX_OBJVRAMMODE_CHAR_1D_256K, GX_OBJVRAMMODE_CHAR_1D_256K);
        NNS_G2dInitOamManagerModule();
        OamManager_Create(0, 0x7E, 0, 0x20, 0, 0x7E, 0, 0x20, HEAP_ID_146);
        work->heapID = HEAP_ID_146;
        FontID_Alloc(FONT_UNK_4, HEAP_ID_146);
        ov96_02201CB0(work->bgConfig);
        ov96_02203310(work);
        ov96_0220382C(work, course);
        gSystem.screensFlipped = 0;
        GfGfx_SwapDisplay();
        PokeathlonCourse_IncrementField1ED(course);
        break;
    }
    case 1:
        work->unk_5E0 = ov96_02203A00(work->heapID, work->bgConfig, course);
        work->unk_5DC = ov96_02204364(work->heapID, 4 - PokeathlonCourse_GetParticipantCount(course));
        PokeathlonCourse_IncrementField1ED(course);
        break;
    case 2: {
        Ov96SpriteMgrParam mgrParam = ov96_0221C7B8;
        Ov96SpriteMgr *mgr;

        mgr = ov96_021EB180(work->heapID, &mgrParam);
        work->unk_48 = mgr;
        G2dRenderer_SetSubSurfaceCoords(&mgr->renderer, 0, 0x120000);
        G2dRenderer_SetMainSurfaceCoords(&mgr->renderer, 0, 0);
        ov96_021EB29C(mgr, 0, 0x6A);
        ov96_021EB29C(mgr, 1, 0x65);
        ov96_021EB29C(mgr, 2, 0x69);
        ov96_02201E70(mgr);
        ov96_02203B44(work->unk_5E0, mgr);
        ov96_021EB3A4(mgr);
        work->unk_5D4 = ov96_021E9A78(work->heapID, 0x4E7, 1);
        work->unk_5D8 = ov96_021EA854(work->heapID, 9, 0x20, work->unk_5D4, mgr->spriteList);
        Sprite_SetDrawPriority(*ov96_021E61D8(course, 0, work->unk_5D4, mgr->spriteList), 1);
        ov96_02201EF0(work, mgr, ov96_021E5F24(course));
        PokeathlonCourse_IncrementField1ED(course);
        break;
    }
    case 3: {
        union {
            Ov96SpriteResDesc desc[OV96_NUM_MONS];
            Ov96PicPanelMon mon[OV96_NUM_MONS];
        } descs;
        Ov96SpriteResLoadParams params;
        u8 player = ov96_021E5F24(course);
        s32 i;
        s32 slot = (u8)((player + 1) * 3 % OV96_NUM_MONS);

        for (i = 0; i < OV96_NUM_MONS; i++, slot++) {
            u8 idx = slot % OV96_NUM_MONS;
            s32 mon = idx % 3;
            s32 participant = idx / 3;

            ov96_021E6168(course, participant, mon, &descs.desc[i]);
            params.unk_14[i] = ov96_021E6108(ov96_021E60C0(course, participant, mon));
        }
        ov96_02203B8C(work->unk_5E0, work->unk_48, &descs.mon[9]);
        for (i = 0; i < 3; i++) {
            VecFx32 pos = { 0, 0, 0 };
            Ov96SpriteResDesc *desc = &descs.desc[9 + i];
            s32 h = GetMonPicHeightBySpeciesGenderForm(desc->species, desc->unk_7, 0, (u8)desc->unk_2, desc->unk_C);

            pos.x = (i * 50 + 16) << 12;
            pos.y = ((h + 0x178) << 12) - 0x10000;
            ov96_021EB588(work->items[player * 3 + i].unk_0, &pos);
        }
        params.runToEnd = 0;
        params.unk_4 = 3;
        params.unk_8 = 0;
        params.vramType = 1;
        params.screen = NNS_G2D_VRAM_TYPE_2DMAIN;
        ov96_021EA8A8(work->unk_5D8, 9, descs.desc, &params, 0, 0);
        PokeathlonCourse_IncrementField1ED(course);
        break;
    }
    case 4: {
        u8 stats[0x50];
        s32 i;
        s32 j;
        s32 slot;
        s32 n;

        if (!ov96_021EAA00(work->unk_5D8)) {
            break;
        }
        PokeathlonCourse_SetVBlankIntrCB(work->bgConfig);
        PokeathlonCourse_SetField1F4(course, 1);
        slot = (u8)((ov96_021E5F24(course) + 1) * 3 % OV96_NUM_MONS);
        for (i = 0; i < OV96_NUM_SLOTS; i++, slot++) {
            Ov96SpriteSetElem *elem;
            VecFx32 pos = { 0, 0, 0 };
            s32 x;
            s32 y;

            elem = ov96_021EAA04(work->unk_5D8, i);
            work->unk_94[i] = elem;
            ov96_021EAB38(elem, 1);
            x = ov96_0221C8C8[i];
            y = ov96_0221C8EC[i];
            ov96_021EAC0C(elem, ov96_0221C7D0[i / 3]);
            ov96_021EAF94(elem, x, y);
            if (ov96_021E8BB0(ov96_021EAA20(elem))->isLarge != 0) {
                pos.x = x << 12;
                pos.y = (y - 0x28) << 12;
            } else {
                pos.x = x << 12;
                pos.y = (y - 0x19) << 12;
            }
            ov96_021EB588(work->items[(u8)(slot % OV96_NUM_MONS)].unk_0, &pos);
            ov96_021EB588(work->unk_70[i], &pos);
            ov96_021EABA8(elem, ov96_0221CA1C[i] + 0x20);
        }
        ReadWholeNarcMemberByIdPair(stats, NARC_a_1_7_0, 3);
        work->unk_5E8 = 0x708;
        for (j = 0; j < 4; j++) {
            work->unk_5CC[j] = 12;
            for (i = 0; i < 3; i++) {
                n = j * 3 + i;
                ov96_0220329C(course, stats, j, i, &work->items[n]);
                if (ov96_021E5F24(course) == 0) {
                    ov96_022043AC(work->unk_5DC, n, &work->items[n], &work->balls[n]);
                }
            }
        }
        if (ov96_021E5F24(course) == 0) {
            ov96_02202738(work, ov96_021E8A20(PokeathlonCourse_GetDataCopyArea(course) + 0x28));
        }
        ov96_02203D74(work->unk_5E0, work->unk_48, work->unk_5D4);
        ov96_02201E10(work, ov96_021E5F24(course));
        GfGfx_EngineATogglePlanes(0x10, 1);
        GfGfx_EngineBTogglePlanes(0x10, 1);
        sub_0203A994(1);
        BeginNormalPaletteFade(FADE_SUB_THEN_MAIN, FADE_TYPE_DOWNWARD_IN, FADE_TYPE_DOWNWARD_IN, 0, 6, 1, work->heapID);
        PokeathlonCourse_IncrementField1ED(course);
        break;
    }
    case 5:
        if (IsPaletteFadeFinished()) {
            if (!GF_heap_c_dummy_return_true(HEAP_ID_POKEATHLON)) {
                GF_AssertFail();
            }
            return TRUE;
        }
        break;
    }
    return FALSE;
}
#endif
