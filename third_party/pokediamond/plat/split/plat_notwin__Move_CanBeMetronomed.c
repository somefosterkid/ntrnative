/* Move_CanBeMetronomed: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

extern const u16 ov11_0225E300[];

BOOL Move_CanBeMetronomed(u16 move)
{
    int i = 0;
    const u16 *p = ov11_0225E300;

    do {
        if (move == *p) {
            break;
        }
        p++;
        i++;
    } while (*p != 0xFFFF);

    if (ov11_0225E300[i] == 0xFFFF) {
        return TRUE;
    }

    return FALSE;
}
