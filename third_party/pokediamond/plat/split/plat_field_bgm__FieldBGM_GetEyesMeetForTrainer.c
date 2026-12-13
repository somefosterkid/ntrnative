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

u16 FieldBGM_GetEyesMeetForTrainer(enum TrainerID trainerID)
{
    u8 class = (u8)Trainer_LoadParam(trainerID, TRDATA_CLASS);
    u16 i, bgmID = 1101;

    for (i = 0; i < 78; i++) {
        if (sTrainerEncounterBGMs[i][0] == class) {
            bgmID = sTrainerEncounterBGMs[i][1];
            break;
        }
    }

    return bgmID;
}
