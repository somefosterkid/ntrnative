/* aliasfix (rn1): D/P `ScheduleSetBgPosText` is NOT Platinum `Bg_ScheduleAffineRotation` (pair audit: contradicted). Platinum's prototype of Bg_ScheduleAffineRotation under the D/P name; ONE copy for every piece. */
#ifndef DPCALL_SCHEDULESETBGPOSTEXT_H
#define DPCALL_SCHEDULESETBGPOSTEXT_H

#include "bg_window.h"

void ScheduleSetBgPosText(BgConfig *bgConfig, u8 bgLayer, u8 bgAffineUpdateOp, u16 val);

#endif
