/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WcmGetLinkLevel main_020875d8_usa_m2c
#define MD5Final main_02087684_usa_m2c
#define NNSi_FndFinalizeHeap main_02087974_usa_m2c
#define NNS_FndDestroyFrmHeap main_020880d0_usa_m2c
#define NNS_FndDestroyExpHeap main_02087ebc_usa_m2c
#define MD5Init main_0208766c_usa_m2c
#define MD5Update main_02087678_usa_m2c
#define NNS_FndRemoveListObject target_020877dc
#define DGT_Hash1Reset target_0209986c
#define MATH_MD5Update target_020998ac
#define DGT_Hash1GetDigest_R target_02099974
#define WCMi_GetRssiAverage target_02087558
#define FindListContainHeap target_020878d0
/* NAMES END */
/* WCM: signal strength; MD5 under its usual names; NNS_Fnd: ends of heaps.
 * Functions without parameters pass theirs on. */
#include "wwdiy/net_stack.h"

/* The build resolves calls by address, so a call to a function of this very
 * file goes through these names. */
#define CallNNSi_FndFinalizeHeap target_02087974

int NNS_FndRemoveListObject();
int CallNNSi_FndFinalizeHeap();
int DGT_Hash1Reset();
int MATH_MD5Update();
int DGT_Hash1GetDigest_R();
extern int WCMi_GetRssiAverage();
extern int FindListContainHeap();

/* Average signal strength of the last packets as a level from 0 to 3. */
int WcmGetLinkLevel(void) {
    int level;
    u32 strength;

    strength = WCMi_GetRssiAverage();
    level = 0;
    if (strength >= 28U) {
        level = 3;
    } else if (strength >= 22U) {
        level = 2;
    } else if (strength >= 16U) {
        level = 1;
    }
    return level;
}

void MD5Final(void) {
    DGT_Hash1GetDigest_R();
}

/* Takes a heap out of the list of heaps it is in. */
void NNSi_FndFinalizeHeap(void *heap) {
    NNS_FndRemoveListObject(FindListContainHeap(), heap);
}

void NNS_FndDestroyFrmHeap(void) {
    CallNNSi_FndFinalizeHeap();
}

void NNS_FndDestroyExpHeap(void) {
    CallNNSi_FndFinalizeHeap();
}

void MD5Init(void) {
    DGT_Hash1Reset();
}

void MD5Update(void) {
    MATH_MD5Update();
}
