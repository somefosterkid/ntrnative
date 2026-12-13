#include "pch/global_pch.h"
#define Graphics_GetAnimBank GfGfxLoader_GetAnimBank
#define Graphics_GetCellBank GfGfxLoader_GetCellBank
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

void ov70_021D7F70(PCHallOfFameApp *pcHallOfFameApp)
{
    NNSG2dCellDataBank *cellBank;
    NNSG2dAnimBankData *animBank;
    int unused;

    /* D/P: cell/anim files 41/42 of NARC 27, heap 61 (Platinum 77/78, HEAP_ID_PC_HALL_OF_FAME) */
    pcHallOfFameApp->cellBank = Graphics_GetCellBank(27, 41, FALSE, &cellBank, 61);
    pcHallOfFameApp->animBank = Graphics_GetAnimBank(27, 42, FALSE, &animBank, 61);

    MI_CpuClearFast(pcHallOfFameApp->unk_200, sizeof(pcHallOfFameApp->unk_200));

    ov70_021D7FF8(pcHallOfFameApp, cellBank, animBank);
    PCHallOfFame_DrawAllPokemon(pcHallOfFameApp);
}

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
PCHallOfFameApp *PCHallOfFame_InitApp(PCHallOfFameMan *pcHallOfFameMan, const PCHallOfFameScreen *pcHallOfFameScreen);

BOOL PCHallOfFame_HighlightCurrentPokemon(PCHallOfFameApp *pcHallOfFameApp, int *state);
