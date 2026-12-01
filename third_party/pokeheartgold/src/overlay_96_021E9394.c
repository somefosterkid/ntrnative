#include "global.h"

#include "error_handling.h"
#include "overlay_96_text_list.h"

void ov96_021E9394(void *arg0);

#if defined(SDK_PORT) || defined(NONMATCHING)
void ov96_021E9394(void *arg0) {
    Ov96TextList *list = arg0;
    s32 i;

    list->capacity = 0;
    list->unk_04 = 0;
    list->count = 0;
    list->unk_0C[0] = 0;
    list->unk_0C[1] = 0;
    for (i = 0; i < 12; i++) {
        list->sorted[i] = NULL;
    }
}
#else
void ov96_021E9394(void *arg0) {
    s32 v1;
    void *v0;

    v0 = arg0;
    v1 = 0;
    *(s32 *)v0 = 0;
    *(s32 *)((u8 *)v0 + 4) = 0;
    *(s32 *)((u8 *)v0 + 8) = 0;
    *(s32 *)((u8 *)v0 + 0xC) = 0;
    *(s32 *)((u8 *)v0 + 0x10) = 0;
    do {
        v1 += 1;
        *(s32 *)((u8 *)v0 + 0x144) = 0;
        v0 += 4;
    } while (v1 < 0xC);
}

#endif

#if defined(SDK_PORT) || defined(NONMATCHING)
typedef struct Ov96GfxSortNode {
    struct Ov96GfxSortNode *prev;
    struct Ov96GfxSortNode *next;
    Ov96TextEntry *entry;
} Ov96GfxSortNode;

void ov96_021E93B4(Ov96TextList *arg0, s32 arg1);

static BOOL ov96_021E93B4_Before(Ov96GfxSortNode *cur, Ov96GfxSortNode *n, s32 mode) {
    if (mode == 1) {
        return cur->entry->value < n->entry->value;
    }
    return cur->entry->value > n->entry->value;
}

void ov96_021E93B4(Ov96TextList *arg0, s32 arg1) {
    s32 mode;
    Ov96GfxSortNode nodes[13];
    Ov96GfxSortNode *n;
    Ov96GfxSortNode *p;
    s32 i, j, k;
    s32 rank, prevKey, tie;

    nodes[0].prev = &nodes[1];
    nodes[0].next = &nodes[1];
    nodes[0].entry = NULL;
    switch (arg1) {
    case 0:
    case 1:
        mode = 1;
        break;
    case 2:
        mode = 2;
        break;
    default:
        GF_AssertFail();
        break;
    }
    arg0->unk_0C[0] = mode;
    for (i = 0; i < arg0->capacity; i++) {
        p = &nodes[0];
        n = &nodes[i + 1];
        n->entry = &arg0->entries[i];
        n->next = NULL;
        n->prev = NULL;
        for (j = 0; j < i; j++) {
            p = p->next;
            if (ov96_021E93B4_Before(p, n, mode)) {
                p->prev->next = n;
                n->prev = p->prev;
                n->next = p;
                p->prev = n;
                break;
            } else if (p->entry->value == n->entry->value && p->entry->unk_00 > n->entry->unk_00) {
                p->prev->next = n;
                n->prev = p->prev;
                n->next = p;
                p->prev = n;
            }
        }
        if (j == i) {
            p->next = n;
            n->prev = p;
        }
    }
    prevKey = -1;
    tie = 0;
    p = &nodes[0];
    rank = -1;
    for (k = 0; k < arg0->capacity; k++) {
        p = p->next;
        arg0->sorted[k] = p->entry;
        if (prevKey != p->entry->value) {
            prevKey = p->entry->value;
            if (tie) {
                rank = k;
                tie = 0;
            } else {
                rank++;
            }
        } else {
            tie = 1;
        }
        *((u8 *)arg0->sorted[k] + 9) = rank; // Ov96GfxEntry::rank (+9)
    }
}
#endif
