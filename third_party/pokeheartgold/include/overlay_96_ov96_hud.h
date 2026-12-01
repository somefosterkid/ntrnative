#ifndef POKEHEARTGOLD_OVERLAY_96_OV96_HUD_H
#define POKEHEARTGOLD_OVERLAY_96_OV96_HUD_H

#include "bg_window.h"
#include "gf_gfx_loader.h"
#include "heap.h"
#include "message_format.h"
#include "msgdata.h"
#include "overlay_96_ov96_sprite_mgr.h"

struct Ov96Hud;
struct PokeathlonCourseData;

// Ov96HudSub: the part of Ov96Hud at +0x68 that the ov96_021F46BC..ov96_021F4FD8 helpers take on their own.
typedef struct Ov96HudSub {
    s32 active;                              // 0x00
    s32 shown;                               // 0x04
    u8 seen[12];                             // 0x08
    void (*onUpdate)(struct Ov96Hud *);      // 0x14
    u16 cycle;                               // 0x18
    u16 timer;                               // 0x1A
    s32 mode;                                // 0x1C
    u32 charLoc[2];                          // 0x20
    u32 plttLoc[2];                          // 0x28
    struct {
        void *charData;
        void *plttData;
    } icons[12];                             // 0x30
    struct Ov96Obj *objs[2];                 // 0x90
    NNSG2dScreenData *scrn[7];               // 0x98
    struct Ov96Obj *unk_B4;                  // 0xB4
    struct Ov96Obj *seqObj;                  // 0xB8
    struct Ov96Obj *unk_BC[2];               // 0xBC
    struct Ov96Obj *unk_C4;                  // 0xC4
    struct Ov96Obj *playerObjs[4];               // 0xC8
    struct Ov96Obj *rankObjs[4];               // 0xD8
    u8 progress;                             // 0xE8
    u8 shownProgress;                        // 0xE9
    u8 scroll;                               // 0xEA
    u8 unk_EB;
} Ov96HudSub; // 0xEC

// Ov96Hud: the per-course HUD object, ov96_021F3BF0 (work->unk_774), 0x174 bytes.
typedef struct Ov96Hud {
    enum HeapID heapId;                      // 0x00
    struct PokeathlonCourseData *data;       // 0x04
    BgConfig *bgConfig;                      // 0x08
    Window windows[5];                       // 0x0C
    MsgData *msgData;                        // 0x5C
    MessageFormat *msgFmt;                   // 0x60
    s32 curSeq;                              // 0x64
    Ov96HudSub sub;                          // 0x68
    void *scrnBuf[7];                        // 0x154
    u8 order[4];                             // 0x170
} Ov96Hud;

#endif // POKEHEARTGOLD_OVERLAY_96_OV96_HUD_H
