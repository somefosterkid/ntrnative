#include "global.h"
#include "sprite_resources_header.h"

#include "unk_02095EAC.h"
#include "yes_no_prompt.h"
#include "error_handling.h"

struct BgConfig;

struct Options;

struct SpriteResource;

struct String;


enum BgLayer {
    BG_LAYER_MAIN_0 = 0,
    BG_LAYER_MAIN_1,
    BG_LAYER_MAIN_2,
    BG_LAYER_MAIN_3,
    BG_LAYER_SUB_0,
    BG_LAYER_SUB_1,
    BG_LAYER_SUB_2,
    BG_LAYER_SUB_3,

    BG_LAYER_MAX,
};

void ov37_021E68AC(UnkStruct_02095EAC *param0);

int ov37_021E76A0(int param0);

void ov37_021E7844(UnkStruct_02095EAC *param0, int param1);

BOOL ov37_021E7880(UnkStruct_02095EAC *param0, YesNoPromptTemplate *param1);

int ov37_021E6CC0(UnkStruct_02095EAC *param0, int param1);

int ov37_021E6CC0(UnkStruct_02095EAC *param0, int param1) {
    if (ov37_021E76A0(param0->unk_30)) {
        YesNoPromptTemplate v0;
        v0.bgConfig = param0->unk_00;
        v0.bgId = BG_LAYER_MAIN_0;
        v0.tileStart = 180;
        v0.plttSlot = 8;
        v0.x = 25;
        v0.y = 6;
        v0.shapeParam = 0;
        if (ov37_021E7880(param0, &v0) == 0) {
            GF_AssertFail();
        }
        ov37_021E7844(param0, 14);
    }
    ov37_021E68AC(param0);
    return param1;
}
