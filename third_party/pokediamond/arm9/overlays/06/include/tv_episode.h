#ifndef POKEDIAMOND_OVERLAY_06_TV_EPISODE_H
#define POKEDIAMOND_OVERLAY_06_TV_EPISODE_H

#include "global.h"

#include "field_system.h"

typedef struct TVSegmentInstance TVSegmentInstance;
typedef struct TVWifiEpisode TVWifiEpisode;

typedef struct TVEpisode {
    u8 segmentID;
    u8 gameVersion;
    u8 language;
    u8 gender;
    u16 name[8];
    TVSegmentInstance *details;
} TVEpisode;

/* Platinum overlay006/tv_episode.c helpers (TVEpisode_Clear .. TVEpisode_SetDetails are in the shared Platinum piece) */
void TVEpisode_Clear(TVEpisode *episode);
void TVEpisode_SetGender(TVEpisode *episode, int gender);
void TVEpisode_SetLanguage(TVEpisode *episode, int language);
void TVEpisode_SetGameVersion(TVEpisode *episode, int gameVersion);
void TVEpisode_SetTrainerName(TVEpisode *episode, const u16 *name);
void TVEpisode_SetDetails(TVEpisode *episode, TVSegmentInstance *segmentInstance);

TVEpisode *ov06_02248B70(FieldSystem *fieldSystem, TVWifiEpisode *wifiEpisode);
TVEpisode *ov06_02248BC0(FieldSystem *fieldSystem, TVSegmentInstance *instance);
TVEpisode *ov06_02248C18(FieldSystem *fieldSystem, int segmentID);
TVEpisode *TVEpisode_New(FieldSystem *fieldSystem, int programType, int segmentID);

#endif // POKEDIAMOND_OVERLAY_06_TV_EPISODE_H
