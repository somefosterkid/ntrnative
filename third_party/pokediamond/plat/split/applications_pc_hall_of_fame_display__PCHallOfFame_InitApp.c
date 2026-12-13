#include "pch/global_pch.h"
#define BgConfig_New BgConfig_Alloc
#define MessageLoader_Init NewMsgDataFromNarc
#define Pokemon_New AllocMonZeroed
#define SetVBlankCallback Main_SetVBlankIntrCB
#define StringTemplate_Default MessageFormat_New
#define String_Init String_New
#include "applications/pc_hall_of_fame/display.h"

#include <nitro.h>
#include <string.h>

#include "constants/string.h"
#include "generated/genders.h"

#include "struct_defs/pc_hall_of_fame_screen_def.h"

#include "applications/pc_hall_of_fame/manager.h"

#include "bg_window.h"
#include "character_sprite.h"
#include "enums.h"
#include "font.h"
#include "graphics.h"
#include "gx_layers.h"
#include "hall_of_fame_entries.h"
#include "heap.h"
#include "message.h"
#include "pokemon.h"
#include "render_oam.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound_chatot.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "text.h"

#include "res/text/bank/pc_hall_of_fame.h"

typedef struct PCHallOfFameApp {
    PCHallOfFameMan *pcHallOfFameMan;
    const PCHallOfFameScreen *pcHallOfFameScreen;
    int state;
    int transition;
    BgConfig *bgConfig;
    Window windows[2];
    SpriteList *spriteList;
    G2dRenderer g2dRenderer;
    Sprite *sprites[MAX_PARTY_SIZE];
    void *cellBank;
    void *animBank;
    MessageLoader *msgLoaderHallOfFame;
    MessageLoader *msgLoaderSpeciesNames;
    MessageLoader *msgLoaderMoveNames;
    StringTemplate *strTemplate;
    String *unk_1F4;
    String *unk_1F8;
    Pokemon *mon;
    u8 unk_200[3200];
} PCHallOfFameApp;

void ov70_021D790C(void *param0);
BOOL PCHallOfFame_Open(PCHallOfFameApp *pcHallOfFameApp, int *state);
BOOL PCHallOfFame_Close(PCHallOfFameApp *pcHallOfFameApp, int *state);
BOOL PCHallOfFame_HighlightCurrentPokemon(PCHallOfFameApp *pcHallOfFameApp, int *state);
BOOL PCHallOfFame_DrawNewEntry(PCHallOfFameApp *pcHallOfFameApp, int *state);
BOOL PCHallOfFame_LoadCurrentTextState(PCHallOfFameApp *pcHallOfFameApp, int *state);
void ov87_021D139C(PCHallOfFameApp *pcHallOfFameApp);
void ov87_021D14B8(PCHallOfFameApp *pcHallOfFameApp);
u32 ov87_021D14D4(PCHallOfFameApp *pcHallOfFameApp, u32 param1);
void PCHallOfFame_RemoveWindows(PCHallOfFameApp *pcHallOfFameApp);
void PCHallOfFame_PrintAllText(PCHallOfFameApp *pcHallOfFameApp);
void PCHallOfFame_ClearScreen(PCHallOfFameApp *pcHallOfFameApp);
void PCHallOfFame_PrintEntryTitleText(PCHallOfFameApp *pcHallOfFameApp);
void PCHallOfFame_PrintCurrentTextState(PCHallOfFameApp *pcHallOfFameApp);
void ov70_021D7F70(PCHallOfFameApp *pcHallOfFameApp);
void ov87_021D186C(PCHallOfFameApp *pcHallOfFameApp);
void ov70_021D7FF8(PCHallOfFameApp *pcHallOfFameApp, NNSG2dCellDataBank *cellBank, NNSG2dAnimBankData *animBank);
void PCHallOfFame_DrawAllPokemon(PCHallOfFameApp *pcHallOfFameApp);
void PCHallOfFame_SetAllDrawFlagsFalse(PCHallOfFameApp *pcHallOfFameApp);

extern BOOL (*PCHallOfFame_Transitions[5])(PCHallOfFameApp *, int *);

PCHallOfFameApp *PCHallOfFame_InitApp(PCHallOfFameMan *pcHallOfFameMan, const PCHallOfFameScreen *pcHallOfFameScreen);

void PCHallOfFame_FreeApp(PCHallOfFameApp *pcHallOfFameApp);

void ov70_021D790C(void *param0);

BOOL PCHallOfFame_DoTransition(PCHallOfFameApp *pcHallOfFameApp, int transition);

BOOL PCHallOfFame_IsTransitionDone(PCHallOfFameApp *pcHallOfFameApp);

BOOL PCHallOfFame_Open(PCHallOfFameApp *pcHallOfFameApp, int *state);

BOOL PCHallOfFame_Close(PCHallOfFameApp *pcHallOfFameApp, int *state);

BOOL PCHallOfFame_HighlightCurrentPokemon(PCHallOfFameApp *pcHallOfFameApp, int *state);

BOOL PCHallOfFame_DrawNewEntry(PCHallOfFameApp *pcHallOfFameApp, int *state);

BOOL PCHallOfFame_LoadCurrentTextState(PCHallOfFameApp *pcHallOfFameApp, int *state);

void ov87_021D139C(PCHallOfFameApp *pcHallOfFameApp);
void ov70_021D790C(void *param0);

void ov70_021D7F70(PCHallOfFameApp *pcHallOfFameApp);

/* Platinum: static const spriteCoordinates local to ov70_021D7FF8; the table stays in overlay_70.s (ov70_021D82AC) */
extern const struct {
    int x;
    int y;
} PCHallOfFame_SpriteCoordinates[MAX_PARTY_SIZE];

void ov70_021D7FF8(PCHallOfFameApp *pcHallOfFameApp, NNSG2dCellDataBank *cellBank, NNSG2dAnimBankData *animBank);

/* Platinum: static const tileRegion local to PCHallOfFame_DrawAllPokemon; stays in overlay_70.s (ov70_021D822C) */
extern const TileRegion PCHallOfFame_TileRegion;

void PCHallOfFame_DrawAllPokemon(PCHallOfFameApp *pcHallOfFameApp);

/* D/P: heap 61, msgdata NARC 26, text banks 313 (hall of fame) / 362 (species names) / 588 (move names) */
PCHallOfFameApp *PCHallOfFame_InitApp(PCHallOfFameMan *pcHallOfFameMan, const PCHallOfFameScreen *pcHallOfFameScreen)
{
    PCHallOfFameApp *pcHallOfFameApp = Heap_Alloc(61, sizeof(PCHallOfFameApp));

    if (pcHallOfFameApp) {
        pcHallOfFameApp->pcHallOfFameMan = pcHallOfFameMan;
        pcHallOfFameApp->pcHallOfFameScreen = pcHallOfFameScreen;
        pcHallOfFameApp->bgConfig = BgConfig_New(61);

        NNS_G2dInitOamManagerModule();
        RenderOam_Init(0, 128, 0, 32, 0, 128, 0, 32, 61);

        pcHallOfFameApp->spriteList = SpriteList_InitRendering(64, &pcHallOfFameApp->g2dRenderer, 61);
        pcHallOfFameApp->msgLoaderHallOfFame = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, 26, 313, 61);
        pcHallOfFameApp->msgLoaderSpeciesNames = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, 26, 362, 61);
        pcHallOfFameApp->msgLoaderMoveNames = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, 26, 588, 61);
        pcHallOfFameApp->strTemplate = StringTemplate_Default(61);
        pcHallOfFameApp->unk_1F4 = String_Init(256, 61);
        pcHallOfFameApp->unk_1F8 = String_Init(256, 61);
        pcHallOfFameApp->mon = Pokemon_New(61);

        SetVBlankCallback(ov70_021D790C, pcHallOfFameApp);
    }

    return pcHallOfFameApp;
}

BOOL PCHallOfFame_HighlightCurrentPokemon(PCHallOfFameApp *pcHallOfFameApp, int *state);
