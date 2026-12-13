#include "overlay006/tv_episode.h"

#include <nitro.h>

#include "constants/tv_broadcast.h"

#include "struct_decls/tv_broadcast.h"

#include "field/field_system.h"
#include "savedata/save_table.h"

#include "charcode_util.h"
#include "heap.h"
#include "save_player.h"
#include "trainer_info.h"
#include "unk_0202E2CC.h"

void TVEpisode_Clear(TVEpisode *episode)
{
    MI_CpuClear8(episode, sizeof(TVEpisode));
}

void TVEpisode_SetGender(TVEpisode *episode, int gender)
{
    episode->gender = gender;
}

void TVEpisode_SetLanguage(TVEpisode *episode, int language)
{
    episode->language = language;
}

void TVEpisode_SetGameVersion(TVEpisode *episode, int gameVersion)
{
    episode->gameVersion = gameVersion;
}

void TVEpisode_SetTrainerName(TVEpisode *episode, const u16 *name)
{
    CharCode_CopyNumChars(episode->name, name, TRAINER_NAME_LEN + 1);
}

void TVEpisode_SetDetails(TVEpisode *episode, TVSegmentInstance *segmentInstance)
{
    episode->segmentID = sub_0202E55C(segmentInstance);
    episode->details = segmentInstance;
}

void TVEpisode_IncrementTimesPlayed(TVEpisode *episode)
{
    if (episode->details != NULL) {
        sub_0202E560(episode->details);
    }
}

int TVEpisode_GetGender(const TVEpisode *episode)
{
    return episode->gender;
}

int TVEpisode_GetLanguage(const TVEpisode *episode)
{
    return episode->language;
}

const charcode_t *TVEpisode_GetTrainerName(const TVEpisode *episode)
{
    return episode->name;
}

void *TVEpisode_GetSegment(TVEpisode *episode)
{
    return sub_0202E574(episode->details);
}

int TVEpisode_GetSegmentID(const TVEpisode *episode)
{
    return episode->segmentID;
}

TVEpisode *CreateTVEpisodeFromWifiEpisode(FieldSystem *fieldSystem, TVWifiEpisode *wifiEpisode);

TVEpisode *CreateTVEpisodeFromSegmentInstance(FieldSystem *fieldSystem, TVSegmentInstance *instance);

TVEpisode *CreateEmptyTVEpisode(FieldSystem *fieldSystem, int segmentID);

TVEpisode *TVEpisode_New(FieldSystem *fieldSystem, int programType, int segmentID);

void TVEpisode_Free(TVEpisode *episode);
