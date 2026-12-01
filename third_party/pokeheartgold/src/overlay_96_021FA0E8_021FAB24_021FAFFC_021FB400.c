#include "global.h"

#include "pokeathlon/pokeathlon.h"

#include "error_handling.h"
#include "overlay_96_rank_node.h"

void ov96_021FB5C8(u8 *arg0, u32 arg1, u32 arg2);

void ov96_021FB400(PokeathlonCourseData *arg0);

// Ranks the 12 lanes (4 players x 3) of the race into the 4-bit table at
// summary record +0x1C (DataCopyArea +0x28), sent to the clients by cmd 0x1b.
void ov96_021FB400(PokeathlonCourseData *arg0) {
    Ov96RankNode nodes[13];
    u8 *sp14;
    s32 sp10;
    s32 spC;
    u8 *sp8;
    s32 sp4;
    u8 *sp0;
    u32 temp_r7;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 var_r0;
    s32 var_r1;
    s32 var_r6;
    u8 *temp_r0;
    s32 var_r6_2;
    u8 var_r7;
    u8 var_r4;
    Ov96RankNode *var_r5_2;
    Ov96RankNode *temp_r4;

    temp_r0 = PokeathlonCourse_GetDataCopyArea(arg0);
    sp8 = temp_r0;
    sp14 = ov96_021E8A20(temp_r0 + 0x28);
    sp10 = 0;
    nodes[0].prev = NULL;
    nodes[0].next = &nodes[1];
    nodes[0].progress = 0;
    nodes[0].idx = 0;
    nodes[0].finishFrame = 0;
    nodes[0].finished = 0;
    nodes[0].tied = 0;
    sp8 = temp_r0 + 0x50;
    sp4 = 0;
    do {
        Ov96RankNode *var_r5;
        sp0 = ov96_021E8A20(sp8);
        spC = 0;
loop_2:
        temp_r7 = spC + sp4;
        temp_r4 = &nodes[temp_r7 + 1];
        temp_r4->progress = *(u16 *)sp0;
        temp_r4->finishFrame = *(u16 *)(sp0 + 0xA);
        temp_r4->idx = temp_r7;
        temp_r4->finished = *(u16 *)(sp0 + 0x10);
        temp_r4->tied = 0;
        var_r5 = nodes;
        var_r6 = 0;
        temp_r4->next = NULL;
        if ((s32)temp_r7 > 0) {
loop_3:
            var_r5 = var_r5->next;
            if (temp_r4->finished != 0) {
                var_r0 = ov96_021FB514(temp_r4, var_r5);
            } else {
                var_r0 = ov96_021FB56C(temp_r4, var_r5);
            }
            if (var_r0 == 0) {
                var_r6 += 1;
                if (var_r6 < (s32)temp_r7) {
                    goto loop_3;
                }
            }
        }
        if (var_r6 == temp_r7) {
            var_r5->next = temp_r4;
            temp_r4->prev = var_r5;
        }
        sp0 += 2;
        temp_r0_3 = spC + 1;
        spC = temp_r0_3;
        if (temp_r0_3 < 3) {
            goto loop_2;
        }
        sp8 += 0x28;
        sp4 += 3;
        temp_r0_2 = sp10 + 1;
        sp10 = temp_r0_2;
    } while (temp_r0_2 < 4);
    var_r7 = 0;
    var_r5_2 = nodes;
    var_r4 = 1;
    for (var_r1 = 0; var_r1 < 6; var_r1++) {
        sp14[var_r1 + 0x1C] = 0;
    }
    var_r6_2 = 0;
    do {
        var_r5_2 = var_r5_2->next;
        if (var_r5_2 == NULL) {
            GF_AssertFail();
        }
        if (var_r5_2->tied == 0) {
            var_r7 += var_r4;
            var_r4 = 1;
        } else {
            var_r4 += 1;
        }
        ov96_021FB5C8(sp14, (u8)var_r5_2->idx, var_r7);
        var_r6_2 += 1;
    } while (var_r6_2 < 0xC);
}
