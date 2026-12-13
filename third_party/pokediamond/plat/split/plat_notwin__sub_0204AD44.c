/* sub_0204AD44: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/fieldmap.h"
#include "player_avatar.h"

BOOL IsNighttime(void);
u16 MapHeader_GetDayMusicId(enum MapHeaderID mapHeaderID);
u16 MapHeader_GetNightMusicId(enum MapHeaderID mapHeaderID);

u16 sub_0204AD44(enum MapHeaderID mapHeaderID) {
    if (IsNighttime() == 0) {
        return MapHeader_GetDayMusicId(mapHeaderID);
    }
    return MapHeader_GetNightMusicId(mapHeaderID);
}
