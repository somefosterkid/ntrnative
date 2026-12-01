#include "global.h"

#include "overlay_14_unk_struct_ov14_boxapp.h"
#include "overlay_14_unk_struct_ov14_boxsys.h"

typedef struct Box2ItemMoveWork {
    u16 putPos;
    u16 setPos;
    u32 mvMode;
    u32 nowX;
    u32 nowY;
    u32 mx;
    u32 my;
    u32 mvX : 1;
    u32 mvY : 1;
    u32 cnt : 30;
} Box2ItemMoveWork;

void ov14_021F396C(UnkStruct_ov14_boxsys *sys, u32 pos, u32 mode);
void ov14_021F39A0(UnkStruct_ov14_boxsys *sys, u32 pos, u32 mode);
void ov14_021F3B5C(UnkStruct_ov14_boxsys *sys);
void ov14_021F395C(UnkStruct_ov14_boxsys *sys, s16 x, s16 y);

BOOL ov14_021E7B04(UnkStruct_ov14_boxapp *app, BOOL hand);

BOOL ov14_021E7B04(UnkStruct_ov14_boxapp *app, BOOL hand) {
    Box2ItemMoveWork *work = app->sys->unk_C;
    if (work->cnt == 8) {
        if (hand == 1) {
            ov14_021F396C(app->sys, work->putPos, work->mvMode);
        } else {
            ov14_021F39A0(app->sys, work->putPos, work->mvMode);
        }
        ov14_021F3B5C(app->sys);
        return 0;
    }
    if (work->mvX == 0) {
        work->nowX = work->nowX + work->mx;
    } else {
        work->nowX -= work->mx;
    }
    if (work->mvY == 0) {
        work->nowY = work->nowY + work->my;
    } else {
        work->nowY -= work->my;
    }
    ov14_021F395C(app->sys, (s16)(work->nowX >> 8), (s16)(work->nowY >> 8));
    ov14_021F3B5C(app->sys);
    work->cnt++;
    return 1;
}
