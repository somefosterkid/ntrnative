/* sub_0204CC9C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_player_manager.h"
#include "player_avatar.h"

#include "field/field_system.h"

int PlayerAvatar_GetXCoord(PlayerAvatar *const playerAvatar);
int PlayerAvatar_GetZCoord(PlayerAvatar *const playerAvatar);
extern CommPlayerManager *sCommPlayerManager;
void CommPlayer_InitPersonal(void);

void sub_0204CC9C(void)
{
    if (sCommPlayerManager == NULL) {
        return;
    }

    sCommPlayerManager->sendAllPos = TRUE;
    sCommPlayerManager->isDisabled = FALSE;

    CommPlayer_InitPersonal();
    CommPlayer_SendPos(TRUE);
    PlayerAvatar_GetXCoord(sCommPlayerManager->fieldSystem->playerAvatar);
    PlayerAvatar_GetZCoord(sCommPlayerManager->fieldSystem->playerAvatar);
}
