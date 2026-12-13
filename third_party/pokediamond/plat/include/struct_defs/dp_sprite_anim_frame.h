#ifndef POKEPLATINUM_STRUCT_DP_SPRITE_ANIM_FRAME_H
#define POKEPLATINUM_STRUCT_DP_SPRITE_ANIM_FRAME_H

/* D/P pokeanm frame: Platinum's SpriteAnimFrame without the x/y offsets (2 bytes) */
typedef struct DPSpriteAnimFrame {
    s8 spriteFrame;
    u8 frameDelay;
} DPSpriteAnimFrame;

#endif // POKEPLATINUM_STRUCT_DP_SPRITE_ANIM_FRAME_H
