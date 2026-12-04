#include "global.h"
#include "touchscreen.h"
#include "bg_window.h"
#include "system.h"
#include "sys_task.h"
#include "sprite.h"
#include "unk_0200A090.h"
#include "yes_no_prompt.h"
#include "g2d_renderer.h"
#include "overlay_74_gbamigrator.h"
#include "sprite_resources_header.h"

struct BgConfig;

struct GBABoxPokemon;

struct GBAPokemonSubstruct0;

struct GBAPokemonSubstruct1;

struct GBAPokemonSubstruct2;

struct GBAPokemonSubstruct3;

struct Options;

struct SaveData;

struct SpriteResourcesHeader;

struct String;

struct StringTemplate;

struct SysTask;

struct SysTaskManager;

struct System;


struct Window;

struct YesNoPrompt;

enum DSScreen {
    DS_SCREEN_MAIN = 0,
    DS_SCREEN_SUB,
    DS_SCREEN_MAX,
};

typedef u16 charcode_t;

enum BgLayer {
    BG_LAYER_MAIN_0 = 0,
    BG_LAYER_MAIN_1,
    BG_LAYER_MAIN_2,
    BG_LAYER_MAIN_3,
    BG_LAYER_SUB_0,
    BG_LAYER_SUB_1,
    BG_LAYER_SUB_2,
    BG_LAYER_SUB_3,

    BG_LAYER_MAX,
};


void FreeBgTilemapBuffer(BgConfig *bgConfig, u8 bgLayer);

typedef struct SaveData SaveData;

typedef struct Options Options;

typedef struct String String;

enum Font {
    FONT_SYSTEM = 0,
    FONT_MESSAGE,
    FONT_SUBSCREEN,
    FONT_UNOWN,

    FONT_MAX,
};

void FontID_Release(enum Font font);

typedef u32 TextColor;


BOOL SpriteList_Delete(SpriteList *collection);

void Sprite_Delete(Sprite *gfxElem);





typedef struct SysTaskManager SysTaskManager;


enum TaskState {
    TASK_STATE_ACTIVE = 0,
    TASK_STATE_INACTIVE,
};

void ObjCharTransfer_Destroy(void);

void OamManager_Free(void);


typedef struct StringTemplate StringTemplate;

void GfGfx_SwapDisplay(void);

void ObjPlttTransfer_Destroy(void);

typedef void (*Callback)(void *);

typedef void (*UnkCallback)(void);

enum ButtonMode {
    BUTTON_MODE_NORMAL = 0,
    BUTTON_MODE_START_IS_X = 1,
    BUTTON_MODE_SWAP_XY = 2,
    BUTTON_MODE_L_IS_A = 3,
};


void Main_SetVBlankIntrCB(Callback cb, void *data);

void SpriteTransfer_DeleteCharTransferTask(SpriteResource *resource);

void SpriteTransfer_DeletePlttTransferTask(SpriteResource *resource);



void ov74_02232DA4(Window *window);

void ov74_02232E3C(GBAMigrator *migrator);

void ov74_02232E3C(GBAMigrator *migrator) {
    int i;

    Main_SetVBlankIntrCB(0L, 0L);

    for (i = 0; i < (5 * 6); i++) {
        if (migrator->unk_20C[i].monIconSprite != 0L) {
            Sprite_Delete(migrator->unk_20C[i].monIconSprite);
        }

        if (migrator->unk_20C[i].heldItemSprite != 0L) {
            Sprite_Delete(migrator->unk_20C[i].heldItemSprite);
        }
    }

    for (i = 0; i < 6; i++) {
        if (migrator->selectedMonData[i].selectionSprite) {
            Sprite_Delete(migrator->selectedMonData[i].selectionSprite);
        }
    }

    if (migrator->unk_3FC[0]) {
        Sprite_Delete(migrator->unk_3FC[0]);
    }

    if (migrator->unk_41C[0]) {
        Sprite_Delete(migrator->unk_41C[0]);
    }

    if (migrator->unk_40C[0]) {
        Sprite_Delete(migrator->unk_40C[0]);
    }

    ov74_02232DA4(&migrator->unk_478);
    ov74_02232DA4(&migrator->unk_488);
    ov74_02232DA4(&migrator->unk_498);

    FontID_Release(FONT_SUBSCREEN);
    SpriteTransfer_DeleteCharTransferTask(migrator->unk_1D0[0]);
    SpriteTransfer_DeletePlttTransferTask(migrator->unk_1D0[1]);

    for (i = 0; i < 6; i++) {
        Destroy2DGfxResObjMan(migrator->unk_1B8[i]);
    }

    SpriteList_Delete(migrator->unk_28);
    migrator->unk_28 = 0L;

    OamManager_Free();
    ObjCharTransfer_Destroy();
    ObjPlttTransfer_Destroy();

    YesNoPrompt_Destroy(migrator->yesNoTouchMenu);
    gSystem.screensFlipped = DS_SCREEN_MAIN;
    GfGfx_SwapDisplay();

    FreeBgTilemapBuffer(migrator->bgConfig, BG_LAYER_MAIN_0);
    FreeBgTilemapBuffer(migrator->bgConfig, BG_LAYER_MAIN_1);
    FreeBgTilemapBuffer(migrator->bgConfig, BG_LAYER_MAIN_2);
    FreeBgTilemapBuffer(migrator->bgConfig, BG_LAYER_MAIN_3);
}
