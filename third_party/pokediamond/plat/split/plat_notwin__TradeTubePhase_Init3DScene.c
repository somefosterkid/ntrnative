/* TradeTubePhase_Init3DScene: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "camera.h"
#include "cutscenes/trade_sequence/3d_scene.h"
#include "gx_layers.h"
#include "nitro/gx/g3.h"
#include "nitro/gx/g3imm.h"
#include "nitro/gx/g3x.h"
#include "nitro/gx/gx.h"
#include "nitro/gx/gx_bgcnt.h"
#include "nitro/gx/gxcommon.h"
#include "nnsys/g3d/util.h"
#include "nnsys/gfd/VramManager/gfd_FramePlttVramMan.h"
#include "nnsys/gfd/VramManager/gfd_FrameTexVramMan.h"

#include "../notwin/ov81_02239CDC.h"

extern const GXRgb ov81_0223D0A4[8];
extern TradeTubeCameraAngleSlot ov81_0223D444;
extern CameraAngle ov81_0223D448;

void TradeTubePhase_Init3DScene(TradeTubePhase *ttPhase)
{
    NNS_G3dInit();

    G3X_InitMtxStack();
    G3X_SetShading(GX_SHADING_TOON);
    G3X_AntiAlias(1);
    G3X_AlphaTest(0, 0);
    G3X_AlphaBlend(1);
    G3X_EdgeMarking(1);
    G3X_SetEdgeColorTable(ov81_0223D0A4);
    G3X_SetClearColor(GX_RGB(31, 31, 16), 0, 0x7fff, 63, 0);
    G3_SwapBuffers(GX_SORTMODE_AUTO, GX_BUFFERMODE_W);
    G3_ViewPort(0, 0, 255, 191);

    NNS_GfdInitFrmTexVramManager(1, 1);
    NNS_GfdInitFrmPlttVramManager(0x4000, 1);

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, 1);
    G2_SetBG0Priority(0);

    ttPhase->scene = Trade3DScene_New(1, 0, 0, 0);
    ttPhase->model = Trade3DModel_Load(ttPhase->scene, 0, 0x5D, 27, 0, -227328, 0, 0);

    ov81_0223D444.angle.x = 0xEBE0;
    ov81_0223D444.angle.y = 0;
    ov81_0223D444.angle.z = 0;

    Trade3DScene_SetCameraAngle(ttPhase->scene, &ov81_0223D448);

    Trade3DModel_SetScale(ttPhase->model, 0x1C00);
}
