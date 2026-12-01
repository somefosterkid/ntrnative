#ifndef POKEHEARTGOLD_OVERLAY_96_OBSTACLE_SHAPE_H
#define POKEHEARTGOLD_OVERLAY_96_OBSTACLE_SHAPE_H

#include "global.h"

#include "unk_02020E80.h"

// 0x64-byte hit shape written by ov96_021FF1E0 from a packed obstacle word (Ov96RowerWork.unk45C[]).
// kind 3 only fills pt[0]; the other kinds fill the four corners (pt[0..3]) and four edges (pt[4+2*i], pt[5+2*i]).
typedef struct Ov96ObstacleShape {
    s32 kind;
    Vec2D pt[12];
} Ov96ObstacleShape;

#endif // POKEHEARTGOLD_OVERLAY_96_OBSTACLE_SHAPE_H
