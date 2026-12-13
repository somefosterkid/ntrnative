/* o12: D/P layout of the structs ov12_02233A8C uses (asm offsets) */
#ifndef DP_NOTWIN_OV12_02233A8C_H
#define DP_NOTWIN_OV12_02233A8C_H

#include "bg_window.h"
#include "message.h"
#include "palette.h"
#include "pokemon_sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_template.h"
#include "struct_decls/struct_02012744_decl.h"
#include "battle_anim/battle_anim_system.h"

typedef struct UnkStruct_ov12_02233A8C_1 {
    u8 unk_00[8];
} UnkStruct_ov12_02233A8C_1;

typedef struct UnkStruct_ov12_02233A8C_2 {
    struct Pokemon *unk_00[4];
    u8 unk_10[0xD0 - 0x10];
    UnkStruct_ov12_02233A8C_1 unk_D0[3];
    u8 unk_E8[0x11E - 0xE8];
    u8 unk_11E;
    u8 unk_11F[0x123 - 0x11F];
    u8 unk_123;
} UnkStruct_ov12_02233A8C_2;

typedef struct UnkStruct_ov12_02233A8C {
    UnkStruct_ov12_02233A8C_2 *unk_00;
    PokemonSpriteManager *unk_04;
    u8 unk_08[0x18 - 0x08];
    SpriteSystem *unk_18;
    SpriteManager *unk_1C;
    BattleAnimSystem *unk_20;
    BgConfig *unk_24;
    Window unk_28;
    MessageLoader *unk_38;
    MessageLoader *unk_3C;
    MessageLoader *unk_40;
    MessageLoader *unk_44;
    StringTemplate *unk_48;
    String *unk_4C;
    PaletteData *unk_50;
    UnkStruct_02012744 *unk_54;
    u8 unk_58[0xA8 - 0x58];
    ManagedSprite *unk_A8[3];
    void *unk_B4[3];
    ManagedSprite *unk_C0;
    u8 unk_C4[0x138 - 0xC4];
    ManagedSprite *unk_138[4];
} UnkStruct_ov12_02233A8C;

#endif /* DP_NOTWIN_OV12_02233A8C_H */
