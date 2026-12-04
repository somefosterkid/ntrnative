#include "global.h"

typedef struct LocalMapObject LocalMapObject;
int sub_02061070(LocalMapObject *mapObj);
u32 MapObject_GetFlagsBitsMask(const LocalMapObject *mapObj, u32 flag);

void sub_0205FE0C(LocalMapObject *mapObj);

int sub_02061108(LocalMapObject *mapObj);
void MapObject_SetStartMovement(LocalMapObject *mapObj);
void MapObject_ClearFlagsBits(LocalMapObject *mapObj, u32 flag);
void sub_0205FEDC(LocalMapObject *mapObj);
void sub_0205FF6C(LocalMapObject *mapObj);
void sub_02060020(LocalMapObject *mapObj);
void sub_0206008C(LocalMapObject *mapObj);
void sub_02060114(LocalMapObject *mapObj);
void sub_0205FE24(LocalMapObject *mapObj);
void sub_0205FE48(LocalMapObject *mapObj);
void sub_0205FE6C(LocalMapObject *mapObj);
void sub_0205FEA4(LocalMapObject *mapObj);

struct ObjectEventGfxRenderDetailsEntry;
u16 sub_0205F504(const LocalMapObject *mapObj);
u16 sub_0205F514(const LocalMapObject *mapObj);
BOOL sub_0205F73C(const LocalMapObject *mapObj);
typedef struct ObjectEventGfxRenderDetailsEntry ObjectEventGfxRenderDetailsEntry;
const ObjectEventGfxRenderDetailsEntry *ov01_021F9318(const LocalMapObject *param0);
void sub_020601A4(LocalMapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_020601BC(LocalMapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_0206039C(LocalMapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_020603DC(LocalMapObject *mapObj, s32 currTileBehavior, s32 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_02060698(LocalMapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_02060700(LocalMapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_020607D8(LocalMapObject *mapObj, u8 currTileBehavior, u32 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_02060AB8(LocalMapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_02060274(LocalMapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_02060328(LocalMapObject *mapObj, s32 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_020603F8(LocalMapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_020606CC(LocalMapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_02060704(LocalMapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_02060708(LocalMapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_02060770(LocalMapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_02060AF0(LocalMapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_020603D0(LocalMapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);

void sub_0205FE0C(LocalMapObject *mapObj) {
    if (MapObject_GetFlagsBitsMask(mapObj, (1 << 12))) {
        sub_02061070(mapObj);
    }
}

void sub_0205FE24(LocalMapObject *mapObj) {
    if (MapObject_GetFlagsBitsMask(mapObj, (1 << 11)) && sub_02061108(mapObj) == 1) {
        MapObject_SetStartMovement(mapObj);
    }
}

void sub_0205FE48(LocalMapObject *mapObj) {
    if (MapObject_GetFlagsBitsMask(mapObj, (1 << 2))) {
        sub_0205FEDC(mapObj);
    }

    MapObject_ClearFlagsBits(mapObj, (1 << 2) | (1 << 16));
}

void sub_0205FE6C(LocalMapObject *mapObj) {
    if (MapObject_GetFlagsBitsMask(mapObj, (1 << 16))) {
        sub_02060020(mapObj);
    } else if (MapObject_GetFlagsBitsMask(mapObj, (1 << 2))) {
        sub_0205FF6C(mapObj);
    }

    MapObject_ClearFlagsBits(mapObj, (1 << 2) | (1 << 16));
}

void sub_0205FEA4(LocalMapObject *mapObj) {
    if (MapObject_GetFlagsBitsMask(mapObj, (1 << 17))) {
        sub_02060114(mapObj);
    } else if (MapObject_GetFlagsBitsMask(mapObj, (1 << 3))) {
        sub_0206008C(mapObj);
    }

    MapObject_ClearFlagsBits(mapObj, (1 << 3) | (1 << 17));
}

void sub_0205FEDC(LocalMapObject *mapObj) {
    sub_02061108(mapObj);

    if (sub_0205F73C(mapObj) == 1) {
        u8 currTileBehavior = sub_0205F504(mapObj);
        u8 prevTileBehavior = sub_0205F514(mapObj);
        const ObjectEventGfxRenderDetailsEntry *v2 = ov01_021F9318(mapObj);

        sub_02060AB8(mapObj, currTileBehavior, prevTileBehavior, v2);
        sub_020601BC(mapObj, currTileBehavior, prevTileBehavior, v2);
        sub_0206039C(mapObj, currTileBehavior, prevTileBehavior, v2);
        sub_020603DC(mapObj, currTileBehavior, prevTileBehavior, v2);
        sub_020601A4(mapObj, currTileBehavior, prevTileBehavior, v2);
        sub_02060698(mapObj, currTileBehavior, prevTileBehavior, v2);
        sub_02060700(mapObj, currTileBehavior, prevTileBehavior, v2);
        sub_020607D8(mapObj, currTileBehavior, prevTileBehavior, v2);
    }
}

void sub_0205FF6C(LocalMapObject *mapObj) {
    sub_02061108(mapObj);

    if (sub_0205F73C(mapObj) == 1) {
        u8 currTileBehavior = sub_0205F504(mapObj);
        u8 prevTileBehavior = sub_0205F514(mapObj);
        const ObjectEventGfxRenderDetailsEntry *v2 = ov01_021F9318(mapObj);

        sub_02060AB8(mapObj, currTileBehavior, prevTileBehavior, v2);
        sub_02060274(mapObj, currTileBehavior, prevTileBehavior, v2);
        sub_02060328(mapObj, currTileBehavior, prevTileBehavior, v2);
        sub_0206039C(mapObj, currTileBehavior, prevTileBehavior, v2);
        sub_020603F8(mapObj, currTileBehavior, prevTileBehavior, v2);
        sub_020606CC(mapObj, currTileBehavior, prevTileBehavior, v2);
        sub_02060704(mapObj, currTileBehavior, prevTileBehavior, v2);
        sub_02060708(mapObj, currTileBehavior, prevTileBehavior, v2);
        sub_02060770(mapObj, currTileBehavior, prevTileBehavior, v2);
        sub_020607D8(mapObj, currTileBehavior, prevTileBehavior, v2);

        sub_02060AF0(mapObj, currTileBehavior, prevTileBehavior, v2);
    }
}

void sub_02060020(LocalMapObject *mapObj) {
    sub_02061108(mapObj);

    if (sub_0205F73C(mapObj) == 1) {
        u8 currTileBehavior = sub_0205F504(mapObj);
        u8 prevTileBehavior = sub_0205F514(mapObj);
        const ObjectEventGfxRenderDetailsEntry *v2 = ov01_021F9318(mapObj);

        sub_02060AB8(mapObj, currTileBehavior, prevTileBehavior, v2);
        sub_020603F8(mapObj, currTileBehavior, prevTileBehavior, v2);
        sub_020607D8(mapObj, currTileBehavior, prevTileBehavior, v2);
        sub_020603D0(mapObj, currTileBehavior, prevTileBehavior, v2);
        sub_02060AF0(mapObj, currTileBehavior, prevTileBehavior, v2);
    }
}
