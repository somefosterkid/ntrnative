/* D/P ov55_021D868C (friend roster list page, no Platinum/HGSS twin): the app struct its functions use (DS layout, hand-derived) */
#ifndef DP_NOTWIN_OV55_021D868C_H
#define DP_NOTWIN_OV55_021D868C_H

#include "bg_window.h"
#include "list_menu.h"
#include "menu.h"
#include "message.h"
#include "overlay_manager.h"
#include "savedata.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_list.h"

struct NamingScreenArgs;
struct PokemonSprite;
struct PokemonSpriteManager;
struct StringTemplate;

typedef struct UnkStruct_ov55_021D868C {
    struct NamingScreenArgs *namingArgs;
    BgConfig *bgConfig;
    SaveData *saveData;
    struct StringTemplate *strTemplate;
    MessageLoader *msgLoader;
    StringList *menuItems;
    u8 friendSlots[32];
    String *friendNames[32];
    String *strBuf;
    String *unk_BC;
    String *unk_C0;
    String *unk_C4[4];
    String *unk_D4;
    String *unk_D8;
    struct PokemonSpriteManager *monSpriteMan;
    struct PokemonSprite *monSprite;
    u32 printerId;
    Menu *menu;
    SpriteList *spriteList;
    G2dRenderer renderer;
    SpriteResourceCollection *spriteResourceCollections[4];
    SpriteResource *spriteResources[2][4];
    SpriteResourcesHeader resourceHeaders[2];
    Sprite *sprites[10];
    Window listWindows[8];
    Window msgWindow;
    Window unk_348[4];
    Window menuWindow;
    Window unk_398;
    ListMenu *listMenu;
    void *trainerPalettes;
    s32 state;
    u8 unk_3B4[0x14];
    u8 cursor;
    u8 unk_3C9;
    u8 unk_3CA;
    u8 unk_3CB;
    u8 unk_3CC;
    u8 unk_3CD[3];
    ApplicationManager *appMan;
    u8 unk_3D4[0x44];
    u16 listPos;
} UnkStruct_ov55_021D868C;

/* ov55_021DA298: the TU's pooled rodata (local initializers of ov55_021D86D4 / ov55_021D8044); 0x14..0x1B is ov55_021DA2AC */
typedef struct UnkStruct_ov55_021DA298_Rect {
    u8 x;
    u8 y;
    u8 width;
    u8 height;
} UnkStruct_ov55_021DA298_Rect;

typedef struct UnkStruct_ov55_021DA298_Tiles {
    u16 tiles[4];
} UnkStruct_ov55_021DA298_Tiles;

typedef struct UnkStruct_ov55_021DA298 {
    UnkStruct_ov55_021DA298_Rect cursorRect;
    UnkStruct_ov55_021DA298_Rect iconRect;
    UnkStruct_ov55_021DA298_Rect menuRect;
    UnkStruct_ov55_021DA298_Tiles friendTiles;
    u8 unk_14[8];
    UnkStruct_ov55_021DA298_Tiles emptyTiles;
} UnkStruct_ov55_021DA298;

extern const UnkStruct_ov55_021DA298 ov55_021DA298;

#endif
