/* BerryTag_InitGraph: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "dwc.h"
#include "berry_data.h"
#include "berry_tag_data.h"
#include "bg_window.h"
#include "camera.h"
#include "font_special_chars.h"
#include "message.h"
#include "nitro/fx/fx.h"
#include "spider_graph.h"
#include "string_template.h"

#include "../notwin/ov68_021D8294.h"

extern BerryTagBoundsView0 ov68_021D89BC;
extern BerryTagBoundsView1 ov68_021D89FC;
extern BerryTagBoundsView2 ov68_021D8A3C;
extern BerryTagBoundsView3 ov68_021D8A7C;
void BerryTag_InitMaxAndDeltaRects(BerryTag *berryTag);

void BerryTag_InitGraph(BerryTag *berryTag)
{
    VecFx16 vtx1, vtx2, vtx3, vtx4;

    vtx1 = ov68_021D89BC.min;
    berryTag->graph.currRects[RECT_Q1].topLeft = vtx1;
    berryTag->graph.currRects[RECT_Q1].topRight = vtx1;
    berryTag->graph.currRects[RECT_Q1].bottomLeft = vtx1;
    berryTag->graph.currRects[RECT_Q1].bottomRight = vtx1;

    vtx2 = ov68_021D89FC.min;
    berryTag->graph.currRects[RECT_Q2].topLeft = vtx2;
    berryTag->graph.currRects[RECT_Q2].topRight = vtx2;
    berryTag->graph.currRects[RECT_Q2].bottomLeft = vtx2;
    berryTag->graph.currRects[RECT_Q2].bottomRight = vtx2;

    vtx3 = ov68_021D8A3C.min;
    berryTag->graph.currRects[RECT_Q3].topLeft = vtx3;
    berryTag->graph.currRects[RECT_Q3].topRight = vtx3;
    berryTag->graph.currRects[RECT_Q3].bottomLeft = vtx3;
    berryTag->graph.currRects[RECT_Q3].bottomRight = vtx3;

    vtx4 = ov68_021D8A7C.min;
    berryTag->graph.currRects[RECT_Q4].topLeft = vtx4;
    berryTag->graph.currRects[RECT_Q4].topRight = vtx4;
    berryTag->graph.currRects[RECT_Q4].bottomLeft = vtx4;
    berryTag->graph.currRects[RECT_Q4].bottomRight = vtx4;

    BerryTag_InitMaxAndDeltaRects(berryTag);
}
