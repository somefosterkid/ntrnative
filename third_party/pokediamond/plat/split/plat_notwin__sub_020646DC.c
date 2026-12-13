/* sub_020646DC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

typedef struct UnkStruct_sub_020646DC UnkStruct_sub_020646DC;
typedef void (*UnkFn_sub_020646DC)(UnkStruct_sub_020646DC *, int);
struct UnkStruct_sub_020646DC {
    u8 unk_00[0xB4];
    UnkFn_sub_020646DC unk_B4;
};
int sub_02064738(UnkStruct_sub_020646DC *arg0);

void sub_020646DC(UnkStruct_sub_020646DC *arg0)
{
    arg0->unk_B4(arg0, sub_02064738(arg0));
}
