#include "field_bgm.h"

#include <nitro.h>
#include <string.h>

#include "constants/fieldmap.h"
#include "generated/trainer_classes.h"

#include "field/field_system.h"

#include "field_overworld_state.h"
#include "location.h"
#include "map_header.h"
#include "player_avatar.h"
#include "pokeradar.h"
#include "rtc.h"
#include "sound.h"
#include "sound_playback.h"
#include "system_flags.h"
#include "trainer_data.h"
#include "vars_flags.h"

// clang-format off
// Class, Eyes meet theme
extern const u16 sTrainerEncounterBGMs[79][2];
// clang-format on

static u16 FieldBGM_GetAltMusicForCyclingRoad(FieldSystem *fieldSystem, enum MapHeaderID mapHeaderID);
void FieldBGM_GetFadeOutAndWaitFrames(FieldSystem *fieldSystem, int mode, int *fadeOutFrames, int *waitFrames);

u16 FieldSystem_GetOverriddenMusicId(FieldSystem *fieldSystem, enum MapHeaderID mapHeaderID)
{
    PlayerAvatar *playerAvatar = fieldSystem->playerAvatar;
    int playerState = PlayerAvatar_GetPlayerState(playerAvatar);

    if (playerState == PLAYER_AVATAR_SURFING) {
        return SEQ_NAMINORI_sseq;
    }

    if (GetRadarChainActive(fieldSystem->chain) == TRUE) {
        return SEQ_KUSAGASA_sseq;
    }

    u16 bgmID = FieldBGM_GetForMapHeader(fieldSystem, mapHeaderID);

    if (FieldBGM_GetOverride(fieldSystem) != SEQ_NONE) {
        bgmID = FieldBGM_GetOverride(fieldSystem);
    }

    return bgmID;
}
