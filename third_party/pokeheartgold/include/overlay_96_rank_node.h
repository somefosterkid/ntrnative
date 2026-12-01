#ifndef POKEHEARTGOLD_OVERLAY_96_RANK_NODE_H
#define POKEHEARTGOLD_OVERLAY_96_RANK_NODE_H

// One lane of the ov96 race standings sort (ov96_021FB400): 13 on the stack
// (head + 4 players x 3 lanes), kept as a doubly linked list ordered by
// ov96_021FB514 (finished lanes) / ov96_021FB56C (running lanes).
typedef struct Ov96RankNode {
    struct Ov96RankNode *prev;
    struct Ov96RankNode *next;
    u16 progress;    // record u16 [lane] (+0x00)
    u16 idx;         // player * 3 + lane
    u16 finishFrame; // record u16 [5 + lane] (+0x0A)
    u16 finished;    // record u16 [8 + lane] (+0x10)
    s32 tied;
} Ov96RankNode;

// sizeof(Ov96RankNode) == 0x14 on the DS

s32 ov96_021FB514(Ov96RankNode *node, Ov96RankNode *cur);
s32 ov96_021FB56C(Ov96RankNode *node, Ov96RankNode *cur);

#endif // POKEHEARTGOLD_OVERLAY_96_RANK_NODE_H
