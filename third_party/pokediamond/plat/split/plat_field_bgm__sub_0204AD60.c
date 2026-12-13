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

void FieldBGM_GetFadeOutAndWaitFrames(FieldSystem *fieldSystem, int mode, int *fadeOutFrames, int *waitFrames);

u16 FieldBGM_GetEyesMeetForTrainer(enum TrainerID trainerID);

void FieldBGM_TryFadeIn(FieldSystem *fieldSystem, enum MapHeaderID mapHeaderID)
{
    if (Sound_IsBGMFixed() == 1) {
        return;
    }

    if (Sound_GetCurrentBGM() != FieldBGM_GetForMapHeader(fieldSystem, mapHeaderID)) {
        Sound_FadeOutBGM(0, 40);
    }
}

void FieldBGM_PlayForMapHeader(FieldSystem *fieldSystem, enum MapHeaderID mapHeaderID)
{
    if (Sound_IsBGMFixed() == 1) {
        return;
    }

    Sound_SetScene(SOUND_SCENE_NONE);

    u16 bgmID = FieldBGM_GetForMapHeader(fieldSystem, mapHeaderID);

    Sound_SetFieldBGM(bgmID);
    Sound_SetSceneAndPlayBGM(SOUND_SCENE_FIELD, bgmID, 1);
}

void FieldBGM_PlayEffectiveForMapHeader(FieldSystem *fieldSystem, enum MapHeaderID mapHeaderID)
{
    u16 bgmID = FieldBGM_GetEffective(fieldSystem, mapHeaderID);

    Sound_SetFieldBGM(FieldBGM_GetForMapHeader(fieldSystem, mapHeaderID));
    Sound_SetSceneAndPlayBGM(SOUND_SCENE_FIELD, bgmID, 1);
}
