#include "tv_episode.h"

#include "global.h"

#include "heap.h"
#include "player_data.h"
#include "safari_zone.h"
#include "unk_02022504.h"

/* Platinum sub_0202E4C8 .. sub_0202E7C0 (TV broadcast save accessors, still asm in D/P) */
extern const u16 *sub_0202B534(TVWifiEpisode *wifiEpisode);
extern int sub_0202B538(TVWifiEpisode *wifiEpisode);
extern int sub_0202B53C(TVWifiEpisode *wifiEpisode);
extern TVSegmentInstance *sub_0202B540(TVWifiEpisode *wifiEpisode);
extern TVSegmentInstance *sub_0202B544(TVSegmentInstance *instance);
extern TVSegmentInstance *sub_0202B7C8(SafariZone *broadcast, int programType, int segmentID);
extern TVWifiEpisode *sub_0202B7F4(SafariZone *broadcast, int programType, int segmentID);
extern BOOL sub_0202B820(int segmentID);

#define TV_PROGRAM_TYPE_SINNOH_NOW 4

TVEpisode *ov06_02248B70(FieldSystem *fieldSystem, TVWifiEpisode *wifiEpisode) {
    TVEpisode *episode = Heap_Alloc(HEAP_ID_FIELD1, sizeof(TVEpisode));

    TVEpisode_Clear(episode);
    TVEpisode_SetTrainerName(episode, sub_0202B534(wifiEpisode));
    TVEpisode_SetLanguage(episode, sub_0202B538(wifiEpisode));
    TVEpisode_SetGameVersion(episode, sub_0202B53C(wifiEpisode));
    TVEpisode_SetDetails(episode, sub_0202B540(wifiEpisode));

    return episode;
}

TVEpisode *ov06_02248BC0(FieldSystem *fieldSystem, TVSegmentInstance *instance) {
    PlayerProfile *profile = Save_PlayerData_GetProfile(fieldSystem->saveData);
    TVEpisode *episode = Heap_Alloc(HEAP_ID_FIELD1, sizeof(TVEpisode));

    TVEpisode_Clear(episode);
    TVEpisode_SetTrainerName(episode, PlayerProfile_GetNamePtr(profile));
    TVEpisode_SetGender(episode, PlayerProfile_GetTrainerGender(profile));
    TVEpisode_SetLanguage(episode, GAME_LANGUAGE);
    TVEpisode_SetGameVersion(episode, GAME_VERSION);
    TVEpisode_SetDetails(episode, sub_0202B544(instance));

    return episode;
}

TVEpisode *ov06_02248C18(FieldSystem *fieldSystem, int segmentID) {
    PlayerProfile *profile = Save_PlayerData_GetProfile(fieldSystem->saveData);
    TVEpisode *episode = Heap_Alloc(HEAP_ID_FIELD1, sizeof(TVEpisode));

    TVEpisode_Clear(episode);
    episode->segmentID = segmentID;
    TVEpisode_SetTrainerName(episode, PlayerProfile_GetNamePtr(profile));
    TVEpisode_SetGender(episode, PlayerProfile_GetTrainerGender(profile));
    TVEpisode_SetLanguage(episode, GAME_LANGUAGE);
    TVEpisode_SetGameVersion(episode, GAME_VERSION);
    episode->details = NULL;

    return episode;
}

TVEpisode *TVEpisode_New(FieldSystem *fieldSystem, int programType, int segmentID) {
    SafariZone *broadcast = Save_SafariZone_Get(fieldSystem->saveData);

    if (programType == TV_PROGRAM_TYPE_SINNOH_NOW) {
        return ov06_02248C18(fieldSystem, segmentID);
    }

    if (sub_0202B820(segmentID) == 0) {
        TVWifiEpisode *wifiEpisode = sub_0202B7F4(broadcast, programType, segmentID);
        return ov06_02248B70(fieldSystem, wifiEpisode);
    } else {
        TVSegmentInstance *instance = sub_0202B7C8(broadcast, programType, segmentID);
        return ov06_02248BC0(fieldSystem, instance);
    }
}
