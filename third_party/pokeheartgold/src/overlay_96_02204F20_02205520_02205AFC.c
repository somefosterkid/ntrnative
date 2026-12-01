#include "global.h"

#include "overlay_96_ov96hurdle_work.h"

void ov96_02205AFC(Ov96HurdleWork *work, Ov96HurdleRace *pkt);

void ov96_02205AFC(Ov96HurdleWork *work, Ov96HurdleRace *pkt) {
    int i;
    u8 a = 0;
    u8 b = 0;
    u8 c = 0;
    for (i = 0; i < 5; i++) {
        pkt->cnt[i] = work->ring.slots[i].value;
    }
    for (i = 0; i < 4; i++) {
        Ov96HurdleRunner *r = &work->runners[i];
        pkt->pos[i] = (r->unk_AA << 28) | ((r->unk_AC << 18) | ((r->pos.x / FX32_ONE) | ((r->pos.y / FX32_ONE) << 9)));
        pkt->cnt[i] |= r->unk_B1 << 5;
        pkt->cnt[i] |= (r->unk_B0 - 1) << 7;
        pkt->cnt[i] |= r->unk_A6 << 9;
        pkt->cnt[i] |= r->unk_A7 << 11;
        b |= r->unk_AB << i;
        a |= r->unk_9D << (i * 2);
        c |= work->unk_6BC[i] << i;
    }
    pkt->flagsB = 0;
    pkt->flagsB |= work->unk_51E;
    pkt->flagsB |= work->unk_51C << 9;
    pkt->flagsB |= work->unk_519 << 18;
    pkt->flagsB |= c << 19;
    pkt->flagsA = 0;
    pkt->flagsA |= work->unk_522;
    pkt->flagsA |= work->unk_520 << 9;
    pkt->flagsA |= work->unk_51B << 18;
    pkt->flagsA |= b << 19;
    pkt->flagsA |= a << 23;
    pkt->flagsA |= work->unk_50E << 31;
    pkt->unk_22 = work->unk_50C;
}
