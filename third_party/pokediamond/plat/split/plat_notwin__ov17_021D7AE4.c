/* ov17_021D7AE4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "pokemon_sprite.h"
#include "render_oam.h"

#include "../notwin/ov17_021D7AE4.h"

void ov17_021D7AE4(UnkStruct_ov17_021D7AE4 *arg0) {
    Bg_RunScheduledUpdates(arg0->unk_38);
    PokemonSpriteManager_UpdateCharAndPltt(arg0->unk_20);
    RenderOam_Transfer();
}
