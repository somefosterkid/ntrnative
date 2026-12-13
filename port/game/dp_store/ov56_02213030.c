// The Wi-Fi Club's "show the link's error". The decomp's C calls sub_02033180 and then ov04_021D80E0 without arguments: the
// error code goes from one to the other in r0, which only the DS does. Here it is passed.
#include "global/assert.h"
#include "inlines.h"

u32 sub_02033180(void);
int ov04_021D80E0(int errorCode, int errorType);
void ov56_02212F7C(void *param0, int param1);

void ov56_02213030(void *arg0)
{
    ov56_02212F7C(arg0, ov04_021D80E0((int)sub_02033180(), 0));
}
