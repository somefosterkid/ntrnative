#include "global.h"
#include "overlay_96_unk_struct_ov96_021e9a78.h"
#include "sprite.h"
#include "unk_02009D48.h"
#include "overlay_96_ov96_sprite_mgr.h"

Sprite **ov96_021E61D8(void *, s32, UnkStruct_ov96_021E9A78 *, SpriteList *);

#if defined(SDK_PORT)
#define OV96_SPRITE_LIST(mgr) ((mgr)->spriteList)
#else
#define OV96_SPRITE_LIST(mgr) ov96_021EB5E8(mgr)
#endif

Sprite **ov96_021E6290(void *arg0, s32 arg1, UnkStruct_ov96_021E9A78 *arg2, Ov96SpriteMgr *arg3);

Sprite **ov96_021E6290(void *arg0, s32 arg1, UnkStruct_ov96_021E9A78 *arg2, Ov96SpriteMgr *arg3) {
    return ov96_021E61D8(arg0, arg1, arg2, OV96_SPRITE_LIST(arg3));
}
