#include "global.h"

#include "error_handling.h"
#include "overlay_96_ov96_arena_work.h"

// Asm-only on the DS (asm/overlay_96_021F0F04_021F21EC_021F234C.s); this body is for the port.
#if defined(SDK_PORT) || defined(NONMATCHING)
u8 ov96_021F2780(Ov96ArenaNodeStack *stack, s8 node);
u8 ov96_021F27A8(Ov96ArenaNodeStack *stack);
void ov96_021F27B8(VecFx32 *acc, VecFx32 *vec, VecFx32 *dir);
fx32 ov96_021F2814(VecFx32 *acc, VecFx32 *vec);

void ov96_021F234C(Ov96ArenaWork *work) {
    Ov96ArenaMon *m;
    Ov96ArenaLink *row;
    u8 count;
    Ov96ArenaNode *node;
    u8 i;
    u8 j;
    u8 k;
    u8 cur;
    s32 n;
    BOOL fresh;
    Ov96ArenaNode nodes[12];
    VecFx32 accum[12][12];
    VecFx32 deltas[12];
    u8 list[12];
    u8 visited[12];
    Ov96ArenaNodeStack stack;
    VecFx32 dir;
    VecFx32 diff;
    VecFx32 tmp;

    count = 0;
    for (i = 0; i < 12; i++) {
        m = &work->mon[i / 3][i % 3];
        if (m->unk_41 != 0 && m->state == 1) {
            list[count++] = i;
        }
        VEC_Subtract(&m->unk_1C, &m->pos, &deltas[i]);
    }
    if (count == 0) {
        return;
    }
    MIi_CpuClear32(0, accum, sizeof(accum));
    for (k = 0; k < count; k++) {
        cur = list[k];
        stack.count = 0;
        MI_CpuFill8(nodes, 0, sizeof(nodes));
        for (j = 0; j < 12; j++) {
            nodes[j].acc = &accum[k][j];
        }
        MI_CpuFill8(visited, 0, sizeof(visited));
        dir = work->mon[cur / 3][cur % 3].unk_34;
        fresh = TRUE;
        do {
            m = &work->mon[cur / 3][cur % 3];
            visited[cur] = 1;
            if (fresh) {
                nodes[cur].count = 0;
                nodes[cur].idx = 0;
                row = _0221DCA0[cur];
                for (j = 0; j < 12; j++) {
                    if (row[j].linked != 0) {
                        VEC_Subtract(&row[j].other->pos, &m->pos, &diff);
                        if (VEC_DotProduct(&dir, &diff) > 0) {
                            nodes[cur].nbrs[nodes[cur].count] = j;
                            nodes[cur].vecs[nodes[cur].count] = diff;
                            nodes[cur].count++;
                        }
                    }
                }
                VEC_Add(nodes[cur].acc, &dir, nodes[cur].acc);
            }
            node = &nodes[cur];
            fresh = FALSE;
            if (node->idx >= node->count) {
                visited[cur] = 0;
                cur = ov96_021F27A8(&stack);
                if (cur >= 12) {
                    break;
                }
            } else if (visited[node->nbrs[node->idx]]) {
                node->idx++;
            } else {
                if (ov96_021F2780(&stack, cur) == 0xff) {
                    break;
                }
                if (ov96_021F2814(node->acc, &node->vecs[node->idx]) >= FX_SinCosTable_[0x401]) {
                    dir = *node->acc;
                } else {
                    ov96_021F27B8(node->acc, &node->vecs[node->idx], &dir);
                }
                fresh = TRUE;
                cur = node->nbrs[node->idx++];
            }
        } while (cur < 12);
    }
    for (k = 0; k < count; k++) {
        for (i = 0; i < 12; i++) {
            m = &work->mon[i / 3][i % 3];
            VEC_Add(&m->pos, &accum[k][i], &m->pos);
            if (VEC_Mag(&accum[k][i]) != 0 && m->unk_41 == 0) {
                m->unk_1C = m->pos;
            }
        }
        cur = list[k];
        m = &work->mon[cur / 3][cur % 3];
        if (m->unk_8E == 0) {
            for (n = 0; n < 4; n++) {
                if (cur == work->unk_720[n]) {
                    work->unk_720[n] = 12;
                    break;
                }
            }
            GF_ASSERT(m->state == 1);
            m->unk_44 = 1;
            m->unk_45 = 0x3c;
            m->unk_1C = m->pos;
            m->unk_34.x = 0;
            m->unk_34.y = 0;
            m->unk_41 = 0;
        }
    }
    for (i = 0; i < 12; i++) {
        m = &work->mon[i / 3][i % 3];
        VEC_Subtract(&m->unk_1C, &m->pos, &tmp);
        if (VEC_DotProduct(&deltas[i], &tmp) < 0) {
            m->unk_1C = m->pos;
        }
    }
}
#endif
