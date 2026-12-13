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

void TVEpisode_Clear(TVEpisode *episode);

void TVEpisode_SetGender(TVEpisode *episode, int gender);

void TVEpisode_SetLanguage(TVEpisode *episode, int language);

void TVEpisode_SetGameVersion(TVEpisode *episode, int gameVersion);

void TVEpisode_SetTrainerName(TVEpisode *episode, const u16 *name);

void TVEpisode_SetDetails(TVEpisode *episode, TVSegmentInstance *segmentInstance);

void TVEpisode_IncrementTimesPlayed(TVEpisode *episode);

int TVEpisode_GetGender(const TVEpisode *episode);

int TVEpisode_GetLanguage(const TVEpisode *episode);

const charcode_t *TVEpisode_GetTrainerName(const TVEpisode *episode);

void *TVEpisode_GetSegment(TVEpisode *episode);

int TVEpisode_GetSegmentID(const TVEpisode *episode);

TVEpisode *CreateTVEpisodeFromWifiEpisode(FieldSystem *fieldSystem, TVWifiEpisode *wifiEpisode);

TVEpisode *CreateTVEpisodeFromSegmentInstance(FieldSystem *fieldSystem, TVSegmentInstance *instance);

TVEpisode *CreateEmptyTVEpisode(FieldSystem *fieldSystem, int segmentID);

TVEpisode *TVEpisode_New(FieldSystem *fieldSystem, int programType, int segmentID);

void TVEpisode_Free(TVEpisode *episode)
{
    Heap_Free(episode);
}
