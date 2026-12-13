/* FieldInput_Process: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field/field_system.h"
#include "overlay005/field_control.h"
#include "player_avatar.h"
#include "savedata.h"
#include "vars_flags.h"

int PlayerAvatar_GetUnk14(PlayerAvatar *playerAvatar);
int PlayerAvatar_GetUnk10(PlayerAvatar *playerAvatar);
VarsFlags *Save_VarsFlags_Get(SaveData *saveData);
BOOL Save_VarsFlags_CheckHaveFollower(VarsFlags *varsFlags);
void Field_StepInDirection(FieldSystem *fieldSystem, int direction, int *x, int *z);
int Field_NextTileBehavior(FieldSystem *fieldSystem);
int GetMetatileBehavior(FieldSystem *fieldSystem, int x, int z);
BOOL sub_0205478C(int tileBehavior);

int FieldInput_Process(const FieldInput *input, FieldSystem *fieldSystem)
{
    int v0 = PlayerAvatar_GetUnk14(fieldSystem->playerAvatar);

    if (fieldSystem->location->mapId != 0x156) {
        return FALSE;
    }

    if (Save_VarsFlags_CheckHaveFollower(Save_VarsFlags_Get(fieldSystem->saveData)) == FALSE) {
        return FALSE;
    }

    if (v0 == 0) {
        int v1 = PlayerAvatar_GetUnk10(fieldSystem->playerAvatar);

        if ((s8)input->playerDir != -1 && v1 == 1) {
            int x, z;

            Field_StepInDirection(fieldSystem, input->playerDir, &x, &z);

            if (sub_0205478C(GetMetatileBehavior(fieldSystem, x, z))) {
                return TRUE;
            }
        } else if (input->transitionDir != -1) {
            if (sub_0205478C(Field_NextTileBehavior(fieldSystem))) {
                return TRUE;
            }
        }
    } else if (v0 == 3) {
        int x, z;

        Field_StepInDirection(fieldSystem, input->playerDir, &x, &z);

        if (sub_0205478C(GetMetatileBehavior(fieldSystem, x, z))) {
            return TRUE;
        }
    }

    return FALSE;
}
