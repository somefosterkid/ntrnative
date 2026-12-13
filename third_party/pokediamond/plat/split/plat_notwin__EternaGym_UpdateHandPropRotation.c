/* EternaGym_UpdateHandPropRotation: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/SetEternaGymFlowerClockState.h"
#include "message.h"

void EternaGym_UpdateHandPropRotation(EternaGymFlowerClock *arg0, int arg1, int arg2)
{
    MessageLoader_GetString(arg0->msgLoader, arg1, arg0->strings[arg0->numEntries]);
    arg0->entries[arg0->numEntries].text = arg0->strings[arg0->numEntries];
    if (arg2 == 250) {
        arg0->entries[arg0->numEntries].value = -3;
    } else {
        arg0->entries[arg0->numEntries].value = arg2;
    }
    arg0->numEntries++;
}
