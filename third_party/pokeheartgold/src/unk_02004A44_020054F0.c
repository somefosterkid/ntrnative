#include "global.h"

int GF_NNS_SndPlayerGetSeqNo(NNSSndHandle *arg0);

u16 GF_GetBankBySeqNo(int seqID);
const NNSSndArcBankInfo *GF_GetBankInfoBySeqNo(int seqID);

int GF_NNS_SndPlayerGetSeqNo(NNSSndHandle *handle) {
    return NNS_SndPlayerGetSeqNo(handle);
}

const NNSSndArcBankInfo *GF_GetBankInfoBySeqNo(int seqID) {
    return NNS_SndArcGetBankInfo(GF_GetBankBySeqNo(seqID));
}
