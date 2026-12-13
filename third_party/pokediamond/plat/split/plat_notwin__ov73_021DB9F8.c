/* ov73_021DB9F8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

extern const u8 ov73_021DBF63[5];

int ov73_021DB9F8(u32 param0, u32 param1)
{
    int v0 = ((param0 / 6) * ov73_021DBF63[param1]) / 10;

    if (v0 > 9999) {
        v0 = 9999;
    }

    return v0;
}
