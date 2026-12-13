/* UndergroundMan_UnpauseResources: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "comm_player_manager.h"
#include "render_window.h"
#include "underground/secret_bases.h"
#include "underground/spheres.h"
#include "underground/traps.h"

#include "../notwin/ov18_0223E154.h"

extern UnkStruct_ov18_0223E154 *sUndergroundMan;

void UndergroundMan_UnpauseResources(void) {
    if (sUndergroundMan != NULL) {
        CommPlayerMan_Restart();
        UndergroundRecords_Dummy();
        Spheres_EnableBuriedSphereSparkles();
        SecretBases_EnableBaseEntranceGraphics();
        Traps_EnableTrapGraphics();
        Mining_Dummy2();
        sUndergroundMan->unk_14B = 0;
        LoadMessageBoxGraphics(sUndergroundMan->unk_0C->unk_08, 3U, 0x1E2U, 0xAU, 0U, 4U);
    }
}
