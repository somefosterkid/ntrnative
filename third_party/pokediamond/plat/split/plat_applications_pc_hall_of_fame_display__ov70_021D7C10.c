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

BOOL PCHallOfFame_DoTransition(PCHallOfFameApp *pcHallOfFameApp, int transition);

BOOL PCHallOfFame_IsTransitionDone(PCHallOfFameApp *pcHallOfFameApp);

BOOL PCHallOfFame_Open(PCHallOfFameApp *pcHallOfFameApp, int *state);

BOOL PCHallOfFame_Close(PCHallOfFameApp *pcHallOfFameApp, int *state);

BOOL PCHallOfFame_HighlightCurrentPokemon(PCHallOfFameApp *pcHallOfFameApp, int *state);

BOOL PCHallOfFame_DrawNewEntry(PCHallOfFameApp *pcHallOfFameApp, int *state);

BOOL PCHallOfFame_LoadCurrentTextState(PCHallOfFameApp *pcHallOfFameApp, int *state);

void ov87_021D139C(PCHallOfFameApp *pcHallOfFameApp);

void ov87_021D14B8(PCHallOfFameApp *pcHallOfFameApp)
{
    Bg_FreeTilemapBuffer(pcHallOfFameApp->bgConfig, BG_LAYER_MAIN_1);
    Bg_FreeTilemapBuffer(pcHallOfFameApp->bgConfig, BG_LAYER_MAIN_2);
    PCHallOfFame_RemoveWindows(pcHallOfFameApp);
}

u32 ov87_021D14D4(PCHallOfFameApp *pcHallOfFameApp, u32 param1)
{
    Window_Add(pcHallOfFameApp->bgConfig, &(pcHallOfFameApp->windows[0]), BG_LAYER_MAIN_1, 1, 1, 30, 2, 0, param1);

    param1 += (30 * 2);

    Window_Add(pcHallOfFameApp->bgConfig, &(pcHallOfFameApp->windows[1]), BG_LAYER_MAIN_1, 1, 19, 30, 4, 0, param1);

    param1 += (30 * 4);

    Window_PutToTilemap(&(pcHallOfFameApp->windows[0]));
    Window_PutToTilemap(&(pcHallOfFameApp->windows[1]));

    return param1;
}

void PCHallOfFame_RemoveWindows(PCHallOfFameApp *pcHallOfFameApp)
{
    int i;

    for (i = 0; i < 2; i++) {
        Window_Remove(&(pcHallOfFameApp->windows[i]));
    }
}

void PCHallOfFame_PrintAllText(PCHallOfFameApp *pcHallOfFameApp)
{
    PCHallOfFame_PrintEntryTitleText(pcHallOfFameApp);
    PCHallOfFame_PrintCurrentTextState(pcHallOfFameApp);
}

void PCHallOfFame_ClearScreen(PCHallOfFameApp *pcHallOfFameApp)
{
    Window_FillTilemap(&(pcHallOfFameApp->windows[0]), 15);
    Window_FillTilemap(&(pcHallOfFameApp->windows[1]), 15);
    Window_LoadTiles(&(pcHallOfFameApp->windows[0]));
    Window_LoadTiles(&(pcHallOfFameApp->windows[1]));
}

void PCHallOfFame_PrintEntryTitleText(PCHallOfFameApp *pcHallOfFameApp)
{
    const PCHallOfFameScreen *pcHallOfFameScreen = pcHallOfFameApp->pcHallOfFameScreen;
    Window *v1 = &(pcHallOfFameApp->windows[0]);

    StringTemplate_SetNumber(pcHallOfFameApp->strTemplate, 0, pcHallOfFameScreen->entryNum, 4, PADDING_MODE_NONE, CHARSET_MODE_EN);
    StringTemplate_SetNumber(pcHallOfFameApp->strTemplate, 1, pcHallOfFameScreen->date.year + 2000, 4, PADDING_MODE_NONE, CHARSET_MODE_EN);
    StringTemplate_SetMonthName(pcHallOfFameApp->strTemplate, 2, pcHallOfFameScreen->date.month);
    StringTemplate_SetNumber(pcHallOfFameApp->strTemplate, 3, pcHallOfFameScreen->date.day, 2, PADDING_MODE_NONE, CHARSET_MODE_EN);
    MessageLoader_GetString(pcHallOfFameApp->msgLoaderHallOfFame, PCHallOfFame_Text_Title, pcHallOfFameApp->unk_1F4);
    StringTemplate_Format(pcHallOfFameApp->strTemplate, pcHallOfFameApp->unk_1F8, pcHallOfFameApp->unk_1F4);
    Window_FillTilemap(v1, 15);
    Text_AddPrinterWithParams(v1, FONT_SYSTEM, pcHallOfFameApp->unk_1F8, 0, 0, TEXT_SPEED_NO_TRANSFER, NULL);
    Window_LoadTiles(v1);
}

void PCHallOfFame_PrintCurrentTextState(PCHallOfFameApp *pcHallOfFameApp)
{
    const PCHallOfFameScreen *pcHallOfFameScreen = pcHallOfFameApp->pcHallOfFameScreen;
    const PCHallOfFamePokemon *pcHallOfFameMon = &(pcHallOfFameScreen->pokemon[pcHallOfFameScreen->pokemonIndex]);
    Window *window = &(pcHallOfFameApp->windows[1]);

    Window_FillTilemap(window, 15);

    switch (pcHallOfFameScreen->textState) {
    case PC_HALL_OF_FAME_TEXT_GENERAL:
        Text_AddPrinterWithParams(window, FONT_SYSTEM, pcHallOfFameMon->nickname, 0, 0, TEXT_SPEED_NO_TRANSFER, NULL);
        MessageLoader_GetString(pcHallOfFameApp->msgLoaderHallOfFame, PCHallOfFame_Text_Slash, pcHallOfFameApp->unk_1F4);
        Text_AddPrinterWithParams(window, FONT_SYSTEM, pcHallOfFameApp->unk_1F4, 72, 0, TEXT_SPEED_NO_TRANSFER, NULL);
        MessageLoader_GetString(pcHallOfFameApp->msgLoaderSpeciesNames, pcHallOfFameMon->species, pcHallOfFameApp->unk_1F4);
        Text_AddPrinterWithParams(window, FONT_SYSTEM, pcHallOfFameApp->unk_1F4, 94, 0, TEXT_SPEED_NO_TRANSFER, NULL);

        switch (Pokemon_GetGenderOf(pcHallOfFameMon->species, pcHallOfFameMon->personality)) {
        case GENDER_MALE:
            MessageLoader_GetString(pcHallOfFameApp->msgLoaderHallOfFame, PCHallOfFame_Text_MaleSign, pcHallOfFameApp->unk_1F4);
            break;
        case GENDER_FEMALE:
            MessageLoader_GetString(pcHallOfFameApp->msgLoaderHallOfFame, PCHallOfFame_Text_FemaleSign, pcHallOfFameApp->unk_1F4);
            break;
        default:
            String_Clear(pcHallOfFameApp->unk_1F4);
            break;
        }

        Text_AddPrinterWithParams(window, FONT_SYSTEM, pcHallOfFameApp->unk_1F4, 174, 0, TEXT_SPEED_NO_TRANSFER, NULL);
        MessageLoader_GetString(pcHallOfFameApp->msgLoaderHallOfFame, PCHallOfFame_Text_Level, pcHallOfFameApp->unk_1F4);
        StringTemplate_SetNumber(pcHallOfFameApp->strTemplate, 0, pcHallOfFameMon->level, 4, PADDING_MODE_SPACES, CHARSET_MODE_EN);
        StringTemplate_Format(pcHallOfFameApp->strTemplate, pcHallOfFameApp->unk_1F8, pcHallOfFameApp->unk_1F4);
        Text_AddPrinterWithParams(window, FONT_SYSTEM, pcHallOfFameApp->unk_1F8, 194, 0, TEXT_SPEED_NO_TRANSFER, NULL);
        MessageLoader_GetString(pcHallOfFameApp->msgLoaderHallOfFame, PCHallOfFame_Text_OT, pcHallOfFameApp->unk_1F4);
        Text_AddPrinterWithParams(window, FONT_SYSTEM, pcHallOfFameApp->unk_1F4, 0, 16, TEXT_SPEED_NO_TRANSFER, NULL);
        Text_AddPrinterWithParams(window, FONT_SYSTEM, pcHallOfFameMon->OTName, Font_CalcStringWidth(FONT_SYSTEM, pcHallOfFameApp->unk_1F4, 0), 16, TEXT_SPEED_NO_TRANSFER, NULL);
        break;
    case PC_HALL_OF_FAME_TEXT_MOVES: {
        int i;

        for (i = 0; i < LEARNED_MOVES_MAX; i++) {
            if (pcHallOfFameMon->moves[i]) {
                MessageLoader_GetString(pcHallOfFameApp->msgLoaderMoveNames, pcHallOfFameMon->moves[i], pcHallOfFameApp->unk_1F4);
                Text_AddPrinterWithParams(window, FONT_SYSTEM, pcHallOfFameApp->unk_1F4, (i & 1) * 96, (i / 2) * 16, TEXT_SPEED_NO_TRANSFER, NULL);
            } else {
                break;
            }
        }
    } break;
    }

    Window_LoadTiles(window);
}

void ov87_021D1818(PCHallOfFameApp *pcHallOfFameApp);

void ov87_021D186C(PCHallOfFameApp *pcHallOfFameApp);

void ov87_021D18A0(PCHallOfFameApp *pcHallOfFameApp, NNSG2dCellDataBank *cellBank, NNSG2dAnimBankData *animBank);

void PCHallOfFame_DrawAllPokemon(PCHallOfFameApp *pcHallOfFameApp);

void PCHallOfFame_SetAllDrawFlagsFalse(PCHallOfFameApp *pcHallOfFameApp);
