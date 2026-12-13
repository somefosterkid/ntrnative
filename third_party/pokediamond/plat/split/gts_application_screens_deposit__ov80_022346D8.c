#include <dwc.h>
#include <nitro.h>
#include <string.h>
#include "constants/species.h"
#include "generated/gender_ratios.h"
#include "generated/species_data_params.h"
#include "gts_application/application.h"
#include "gts_application/gts.h"
#include "gts_application/screens/select_pokemon.h"
#include "gts_application/screens/wfc_init.h"
#include "bg_window.h"
#include "charcode_util.h"
#include "font.h"
#include "game_options.h"
#include "graphics.h"
#include "heap.h"
#include "list_menu.h"
#include "menu.h"
#include "message.h"
#include "message_util.h"
#include "narc.h"
#include "network_icon.h"
#include "pokedex.h"
#include "pokemon.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "system.h"
#include "text.h"
#include "trainer_info.h"
#include "wifi_history_save_data.h"
#include "res/text/bank/country_names.h"
#include "res/text/bank/gts.h"

void GTS_InitTabScrollState(GTSCharpadScrollState *state)
{
    for (int i = 0; i < 10; i++) {
        state->cursorPos[i] = 0;
        state->scrollPos[i] = 0;
    }

    state->unread_00 = 0;
    state->unread_02 = 0;
}
