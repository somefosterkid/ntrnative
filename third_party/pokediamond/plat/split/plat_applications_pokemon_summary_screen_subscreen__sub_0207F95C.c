#include "applications/pokemon_summary_screen/subscreen.h"

#include <nitro.h>
#include <string.h>

#include "applications/pokemon_summary_screen/main.h"
#include "applications/pokemon_summary_screen/sprites.h"

#include "bg_window.h"
#include "sound_playback.h"
#include "system.h"
#include "touch_screen.h"

#define MAX_BUTTON_ANIM_FRAMES 3
#define BUTTON_TILE_COUNT      5

typedef struct SummarySubscreenButton {
    u8 page;
    u8 paletteNum;
    u8 x;
    u8 y;
} SummarySubscreenButton;

static int CheckSubscreenRectanglePress(PokemonSummaryScreen *summaryScreen);

extern const SummarySubscreenButton sSubscreenButtons_Normal[9];

extern const SummarySubscreenButton sSubscreenButtons_NoContestInfo[6];

extern const SummarySubscreenButton sSubscreenButtons_UnusedMovesOnly[3];

extern const SummarySubscreenButton *sSubscreenButtonTypes[];

extern const TouchScreenRect sSubscreenRectangles_Normal[9];

extern const TouchScreenRect sSubscreenRectangles_NoContestInfo[6];

extern const TouchScreenRect sSubscreenRectangles_UnusedMovesOnly[3];

extern const TouchScreenRect *sSubscreenRectangles[];

void PokemonSummaryScreen_SetSubscreenType(PokemonSummaryScreen *summaryScreen)
{
    switch (summaryScreen->data->mode) {
    case SUMMARY_MODE_NORMAL:
    case SUMMARY_MODE_LOCK_MOVES:
        if (summaryScreen->data->showContest != FALSE) {
            summaryScreen->subscreenType = SUMMARY_SUBSCREEN_TYPE_NORMAL;
        } else {
            summaryScreen->subscreenType = SUMMARY_SUBSCREEN_TYPE_NO_CONTEST_INFO;
            Bg_ScheduleScroll(summaryScreen->bgConfig, BG_LAYER_SUB_0, BG_OFFSET_UPDATE_SET_X, 4);
        }
        break;
    case SUMMARY_MODE_SELECT_MOVE:
    case SUMMARY_MODE_FEED_POFFIN:
    default:
        summaryScreen->subscreenType = SUMMARY_SUBSCREEN_TYPE_NO_BUTTONS;
    }

    PokemonSummaryScreen_UpdateSubscreenButtonGfx(summaryScreen);
}

void UpdateSubscreenButtonTilemap(PokemonSummaryScreen *summaryScreen, const SummarySubscreenButton *button, u8 animID);

void PokemonSummaryScreen_UpdateSubscreenButtonGfx(PokemonSummaryScreen *summaryScreen);

u8 PokemonSummaryScreen_CheckSubscreenButtonPress(PokemonSummaryScreen *summaryScreen);

int CheckSubscreenRectanglePress(PokemonSummaryScreen *summaryScreen);

int CheckSubscreenRectangleHeld(PokemonSummaryScreen *summaryScreen);

u8 PokemonSummaryScreen_DrawSubscreenButtonAnim(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_CalcSubscreenButtonTapAnimPos(PokemonSummaryScreen *summaryScreen, s16 *outX, s16 *outY);

u8 PokemonSummaryScreen_GetSubscreenButtonPage(PokemonSummaryScreen *summaryScreen, u8 button);
