#ifndef POKEHEARTGOLD_OVERLAY_96_OV96_RD_BANNER_H
#define POKEHEARTGOLD_OVERLAY_96_OV96_RD_BANNER_H

// per-frame banner/runner record block read by ov96_02216C38 / ov96_0221768C (ov96_021E8A20(course + 0xF0)):
// 4 six-byte records, then the flags word at 0x1c and the u32 at 0x20.
typedef struct Ov96RdBannerRec {
    u8 x;
    u8 y;
    u8 lift : 6;
    u8 kind : 2;
    u8 stat;
    u8 anim : 4;
    u8 target : 2;
    u8 base : 2;
    u8 dir : 3;
    u8 sub : 2;
    u8 mode : 2;
    u8 pad5_7 : 1;
} Ov96RdBannerRec;

typedef struct Ov96RdBanner {
    Ov96RdBannerRec rec[4];
    u8 pad_18[4];
    u32 flags; // bit 7: sound edge; bits 8+: 2 bits per sprite id
    u32 unk_20;
} Ov96RdBanner;

#endif // POKEHEARTGOLD_OVERLAY_96_OV96_RD_BANNER_H
