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

void FieldBGM_Stop();

void FieldBGM_SetOverride(FieldSystem *fieldSystem, u16 bgmID);

u16 FieldBGM_GetOverride(FieldSystem *fieldSystem);

void FieldBGM_ClearOverride(FieldSystem *fieldSystem);

u16 FieldBGM_GetEffective(FieldSystem *fieldSystem, enum MapHeaderID mapHeaderID);

u16 FieldBGM_GetForMapHeader(FieldSystem *fieldSystem, enum MapHeaderID mapHeaderID);

u16 FieldBGM_GetAltMusicForCyclingRoad(FieldSystem *fieldSystem, enum MapHeaderID mapHeaderID);

BOOL FieldBGM_TryFadeOut(FieldSystem *fieldSystem, u16 bgmID, int mode);

void FieldBGM_GetFadeOutAndWaitFrames(FieldSystem *fieldSystem, int mode, int *fadeOutFrames, int *waitFrames)
{
    switch (mode) {
    case 0:
        *fadeOutFrames = 30;
        *waitFrames = 0;
        break;
    case 1:
        *fadeOutFrames = 60;
        *waitFrames = 0;
        break;
    case 2:
        *fadeOutFrames = 60;
        *waitFrames = 15;
        break;
    case 3:
        *fadeOutFrames = 60;
        *waitFrames = 0;
        break;
    }
}

u16 FieldBGM_GetEyesMeetForTrainer(enum TrainerID trainerID);

void FieldBGM_TryFadeIn(FieldSystem *fieldSystem, enum MapHeaderID mapHeaderID);

void FieldBGM_PlayForMapHeader(FieldSystem *fieldSystem, enum MapHeaderID mapHeaderID);

void FieldBGM_PlayEffectiveForMapHeader(FieldSystem *fieldSystem, enum MapHeaderID mapHeaderID);
