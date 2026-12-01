#include "global.h"

#include "gf_gfx_planes.h"
#include "sprite.h"
#include "unk_02005D10.h"
#include "pokeathlon/pokeathlon.h"

BOOL ov96_021E839C(PokeathlonCourseData *work);

#define SEQ_SE_GS_UNK_899 0x899

#define SEQ_SE_GS_UNK_898 0x898

BOOL ov96_021E667C(PokeathlonCourseData *work);

BOOL ov96_021E667C(PokeathlonCourseData *work) {
    VecFx32 pos;
    switch (work->hud.unk_5) {
    case 0:
        Sprite_SetDrawFlag(work->hud.unk_C, FALSE);
        PlaySE(SEQ_SE_GS_UNK_899);
        pos.z = 0;
        pos.x = FX32_CONST(128);
        pos.y = (work->hud.unk_6 + 0x48) * FX32_ONE;
        Sprite_SetMatrix(work->hud.unk_0, &pos);
        Sprite_SetAnimCtrlSeq(work->hud.unk_0, 3);
        Sprite_SetDrawFlag(work->hud.unk_0, TRUE);
        work->hud.unk_5 = 1;
        break;
    case 1:
        work->hud.unk_4++;
        if (work->hud.unk_4 > 60) {
            work->hud.unk_4 = 0;
            work->hud.unk_5 = 2;
        }
        break;
    case 2:
        if (work->unk_D6C != NULL) {
            work->unk_D6C(work);
        }
        if (ov96_021E839C(work)) {
            PlaySE(SEQ_SE_GS_UNK_898);
            Sprite_SetAnimCtrlSeq(work->hud.unk_8, 0);
            Sprite_SetDrawFlag(work->hud.unk_8, TRUE);
        }
        GfGfx_EngineATogglePlanes(work->hud.planes, GF_PLANE_TOGGLE_ON);
        work->unk_D6C = NULL;
        work->hud.unk_5 = 3;
        break;
    case 3:
        work->hud.unk_4++;
        if (work->hud.unk_4 > 120) {
            work->hud.unk_4 = 0;
            work->hud.unk_5 = 4;
            return TRUE;
        }
        break;
    case 4:
        return TRUE;
    }
    return FALSE;
}
