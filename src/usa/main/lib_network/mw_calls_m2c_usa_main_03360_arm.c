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
typedef unsigned int u32;
typedef int s32;

 NNS_FndRemoveListObject();
 target_02087974();
 DGT_Hash1Reset();
 MATH_MD5Update();
 DGT_Hash1GetDigest_R();
extern s32 WCMi_GetRssiAverage();
extern s32 FindListContainHeap();

s32 WcmGetLinkLevel(void) {
    s32 var_r1;
    u32 temp_r0;

    temp_r0 = (u32) WCMi_GetRssiAverage();
    var_r1 = 0;
    if (temp_r0 >= 0x1CU) {
        var_r1 = 3;
    } else if (temp_r0 >= 0x16U) {
        var_r1 = 2;
    } else if (temp_r0 >= 0x10U) {
        var_r1 = 1;
    }
    return var_r1;
}

void MD5Final(void) {
    DGT_Hash1GetDigest_R();
}

void NNSi_FndFinalizeHeap(s32 arg0) {
    NNS_FndRemoveListObject(FindListContainHeap(), arg0);
}

void NNS_FndDestroyFrmHeap(void) {
    target_02087974();
}

void NNS_FndDestroyExpHeap(void) {
    target_02087974();
}

void MD5Init(void) {
    DGT_Hash1Reset();
}

void MD5Update(void) {
    MATH_MD5Update();
}

