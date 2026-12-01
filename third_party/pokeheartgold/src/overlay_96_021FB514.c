#include "global.h"

#include "overlay_96_rank_node.h"

static inline void Ov96RankNode_InsertBefore(Ov96RankNode *node, Ov96RankNode *cur) {
    cur->prev->next = node;
    node->prev = cur->prev;
    node->next = cur;
    cur->prev = node;
}

s32 ov96_021FB514(Ov96RankNode *node, Ov96RankNode *cur) {
    u16 v0;
    u16 v1;

    if (cur->finished != 0) {
        v1 = node->finishFrame;
        v0 = cur->finishFrame;
        if (v0 > v1) {
            Ov96RankNode_InsertBefore(node, cur);
            return 1;
        }
        if (v0 == v1) {
            if (cur->idx > node->idx) {
                Ov96RankNode_InsertBefore(node, cur);
                cur->tied = 1;
                return 1;
            }
            node->tied = 1;
            goto error;
        }
        goto error;
    }
    Ov96RankNode_InsertBefore(node, cur);
    return 1;
error:
    return 0;
}

s32 ov96_021FB56C(Ov96RankNode *node, Ov96RankNode *cur) {
    u16 v0;
    u16 v1;
    u16 v2;
    u16 v3;

    v2 = node->progress;
    v0 = cur->progress;
    if (v0 < v2) {
        Ov96RankNode_InsertBefore(node, cur);
        return 1;
    }
    if (v0 == v2) {
        v3 = node->finishFrame;
        v1 = cur->finishFrame;
        if (v1 > v3) {
            Ov96RankNode_InsertBefore(node, cur);
            return 1;
        }
        if (v1 == v3) {
            if (cur->idx > node->idx) {
                Ov96RankNode_InsertBefore(node, cur);
                cur->tied = 1;
                return 1;
            }
            node->tied = 1;
            goto error;
        }
        goto error;
    }
error:
    return 0;
}
