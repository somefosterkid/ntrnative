#include "../notwin/ov84_end_credits.h"
#include "../notwin/ov84_021D82B8.h"
#include "../notwin/ov84_021D821C.h"

#include "brightness_controller.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"

extern const BgTemplate ov84_021DACD4;
extern const BgTemplate ov84_021DAD28;

void ov84_021D7AC8(void);
void ov84_021D7B54(DpEndCreditsApp *app);
void ov84_021D7BC8(DpEndCreditsApp *app);
void TradeSequence_GetReceivingSpecies(UnkStruct_ov84_021D847C *arg0, struct DpEndCreditsApp *arg1);
void ov84_021D81D4(void *arg0);
void ov84_021D821C(UnkStruct_ov84_021D821C *arg0);
void sub_0201FFC8(void *arg0);
void ov84_021D9544(DpEndCreditsSkyScene *scene);
void ov84_021D9C04(DpEndCreditsSkyScene *scene);

void ov84_021D7AA0(DpEndCreditsApp *app);

void ov84_021D8458(DpEndCreditsApp *app);

BOOL ov84_021D93C8(DpEndCreditsSkyScene *scene, int *state);

BOOL ov84_021D93DC(DpEndCreditsSkyScene *scene, int *state);

BOOL ov84_021D9478(DpEndCreditsSkyScene *scene, int *state);

void ov84_021D9A04(DpEndCreditsCityScene *scene);

BOOL ov84_021D95B8(DpEndCreditsCityScene *scene, int *state);

void ov84_021D9A04(DpEndCreditsCityScene *scene)
{
    if (scene->unk_50 != NULL) {
        sub_0201FFC8(scene->unk_50);
    }

    if (scene->unk_08 != NULL) {
        ov84_021D81D4(scene->unk_08);
    }

    if (scene->unk_0C != NULL) {
        ov84_021D81D4(scene->unk_0C);
    }

    if (scene->unk_48 != NULL) {
        ov84_021D821C(scene->unk_48);
    }

    Bg_FreeTilemapBuffer(scene->bgConfig, BG_LAYER_MAIN_2);
    Bg_FreeTilemapBuffer(scene->bgConfig, BG_LAYER_MAIN_3);
    Bg_FreeTilemapBuffer(scene->bgConfig, BG_LAYER_SUB_2);
    Bg_FreeTilemapBuffer(scene->bgConfig, BG_LAYER_SUB_3);
}

BOOL ov84_021D9A88(DpEndCreditsSkyScene *scene, int *state);

BOOL ov84_021D9A9C(DpEndCreditsSkyScene *scene, int *state);

BOOL ov84_021D9B38(DpEndCreditsSkyScene *scene, int *state);
