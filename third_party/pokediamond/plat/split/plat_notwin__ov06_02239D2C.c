/* ov06_02239D2C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "camera.h"
#include "overlay006/ov6_0223E140.h"

#include "../notwin/ov06_02239D2C.h"

BOOL ov06_02239D2C(UnkStruct_ov06_02239D2C *arg0)
{
    switch (arg0->state) {
    case 0:
        arg0->counter = 0;
        arg0->state++;
        break;
    case 1:
        arg0->counter--;
        if (arg0->counter < 0) {
            ov6_02240000(arg0->unk_0C, 13, 4, 16);
            arg0->state++;
            arg0->counter = 80;
        }
        break;
    case 2:
        arg0->counter--;
        if (arg0->counter < 0) {
            ov6_02240000(arg0->unk_0C, 13, 4, 24);
            ov6_0223FE1C(arg0->unk_08, 0x2000, 0, 1, 8, arg0->camera);
            arg0->state++;
            arg0->counter = 32;
        }
        break;
    case 3:
        arg0->counter--;
        if (arg0->counter < 0) {
            ov6_02240000(arg0->unk_0C, 13, 4, 27);
            arg0->state++;
            arg0->counter = 60;
        }
        break;
    case 4:
        arg0->counter--;
        if (arg0->counter < 0) {
            ov6_0223FE1C(arg0->unk_08, 0x3000, 0, 1, 10, arg0->camera);
            arg0->state++;
            arg0->counter = 60;
        }
        break;
    case 5:
        arg0->counter--;
        if (arg0->counter < 0) {
            ov6_02240000(arg0->unk_0C, 13, 8, 32);
            arg0->state++;
            arg0->counter = 40;
        }
        break;
    case 6:
        arg0->counter--;
        if (arg0->counter < 0) {
            ov6_02240000(arg0->unk_0C, 13, 4, 16);
            ov6_0223FE1C(arg0->unk_08, 0x4000, 0, 1, 12, arg0->camera);
            arg0->state++;
        }
        break;
    case 7:
        return TRUE;
    }

    return FALSE;
}
