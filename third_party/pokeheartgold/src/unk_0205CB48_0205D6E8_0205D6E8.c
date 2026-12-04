#include "global.h"
#include "unk_0205CB48.h"

#include "constants/player_avatar.h"

#include "field_types_def.h"
#include "overlay_01_land_data_manager.h"

struct LandDataManager;


enum AvatarBikeState {
    AVATAR_BIKE_STATE_NONE = 0,
    AVATAR_BIKE_STATE_MOVING,
    AVATAR_BIKE_STATE_TURNING,
    AVATAR_BIKE_STATE_BRAKE,
};


enum AvatarBikeState sub_0205D75C(PlayerAvatar *playerAvatar, int dir);

void sub_0205D818(PlayerAvatar *playerAvatar, LocalMapObject *mapObj, int dir, u16 keyPad, u16 keyPress);

void sub_0205D83C(PlayerAvatar *playerAvatar, LocalMapObject *mapObj, int dir, u16 keyPad, u16 keyPress);

void sub_0205D948(PlayerAvatar *playerAvatar, LocalMapObject *mapObj, int dir, u16 keyPad, u16 keyPress);

void sub_0205D978(PlayerAvatar *playerAvatar, LocalMapObject *mapObj, int dir, u16 keyPad, u16 keyPress);


void sub_0205D6E8(PlayerAvatar *playerAvatar, LocalMapObject *mapObj, const LandDataManager *landDataManager, int dir, u16 keyPad, u16 keyPress) {
    enum AvatarBikeState bikeState = sub_0205D75C(playerAvatar, dir);

    switch (bikeState) {
    case AVATAR_BIKE_STATE_NONE:
        sub_0205D818(playerAvatar, mapObj, dir, keyPad, keyPress);
        break;
    case AVATAR_BIKE_STATE_MOVING:
        sub_0205D83C(playerAvatar, mapObj, dir, keyPad, keyPress);
        break;
    case AVATAR_BIKE_STATE_TURNING:
        sub_0205D948(playerAvatar, mapObj, dir, keyPad, keyPress);
        break;
    case AVATAR_BIKE_STATE_BRAKE:
        sub_0205D978(playerAvatar, mapObj, dir, keyPad, keyPress);
        break;
    }
}
