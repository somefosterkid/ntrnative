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
#include "dpcall/GfGfxLoader_LoadScrnData.h"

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

void ov87_021D11AC(void *param0);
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
void ov87_021D1818(PCHallOfFameApp *pcHallOfFameApp);
void ov87_021D186C(PCHallOfFameApp *pcHallOfFameApp);
void ov87_021D18A0(PCHallOfFameApp *pcHallOfFameApp, NNSG2dCellDataBank *cellBank, NNSG2dAnimBankData *animBank);
void PCHallOfFame_DrawAllPokemon(PCHallOfFameApp *pcHallOfFameApp);
void PCHallOfFame_SetAllDrawFlagsFalse(PCHallOfFameApp *pcHallOfFameApp);

extern BOOL (*PCHallOfFame_Transitions[5])(PCHallOfFameApp *, int *);

PCHallOfFameApp *PCHallOfFame_InitApp(PCHallOfFameMan *pcHallOfFameMan, const PCHallOfFameScreen *pcHallOfFameScreen);

void PCHallOfFame_FreeApp(PCHallOfFameApp *pcHallOfFameApp);

void ov87_021D11AC(void *param0);

BOOL PCHallOfFame_DoTransition(PCHallOfFameApp *pcHallOfFameApp, int transition)
{
    pcHallOfFameApp->transition = transition;
    pcHallOfFameApp->state = 0;
    return PCHallOfFame_Transitions[transition](pcHallOfFameApp, &(pcHallOfFameApp->state)) == FALSE;
}

BOOL PCHallOfFame_IsTransitionDone(PCHallOfFameApp *pcHallOfFameApp)
{
    return PCHallOfFame_Transitions[pcHallOfFameApp->transition](pcHallOfFameApp, &(pcHallOfFameApp->state));
}

BOOL PCHallOfFame_Open(PCHallOfFameApp *pcHallOfFameApp, int *state)
{
    switch (*state) {
    case 0:
        ov87_021D139C(pcHallOfFameApp);
        ov87_021D1818(pcHallOfFameApp);
        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 6, 1, HEAP_ID_PC_HALL_OF_FAME);
        (*state)++;
        break;
    case 1:
        if (IsScreenFadeDone()) {
            return TRUE;
        }

        break;
    }

    return FALSE;
}

BOOL PCHallOfFame_Close(PCHallOfFameApp *pcHallOfFameApp, int *state)
{
    switch (*state) {
    case 0:
        Sound_PlayEffect(SEQ_SE_DP_PC_LOGOFF_sseq);
        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 6, 1, HEAP_ID_PC_HALL_OF_FAME);
        (*state)++;
        break;
    case 1:
        if (IsScreenFadeDone()) {
            ov87_021D186C(pcHallOfFameApp);
            ov87_021D14B8(pcHallOfFameApp);
            return TRUE;
        }
        break;
    }

    return FALSE;
}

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

void ov87_021D1818(PCHallOfFameApp *pcHallOfFameApp);

void ov87_021D186C(PCHallOfFameApp *pcHallOfFameApp);

void ov87_021D18A0(PCHallOfFameApp *pcHallOfFameApp, NNSG2dCellDataBank *cellBank, NNSG2dAnimBankData *animBank);

void PCHallOfFame_DrawAllPokemon(PCHallOfFameApp *pcHallOfFameApp);

void PCHallOfFame_SetAllDrawFlagsFalse(PCHallOfFameApp *pcHallOfFameApp);
