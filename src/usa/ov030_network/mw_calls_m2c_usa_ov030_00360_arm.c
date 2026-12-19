/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_DoNatNegotiationAsync ov030_0221d13c_usa_m2c
#define DWCi_GetDefaultMatchFilter ov030_0221cde8_usa_m2c
#define str_dwc_pid target_02250898
#define OS_SNPrintf target_02092cfc
#define FillWords_02095524 target_02095524
#define DWC_Free target_02215c0c
#define DWCi_SetGPStatus target_022197a0
#define DWCi_CloseMatching target_0221cb50
#define dwc_match_DWCi_HandleGPError target_02220f80
#define DWCi_HandleSBError target_02220ff4
#define DWCi_NNCompletedCallback target_022216bc
#define DWCi_NNProgressCallback target_022216b8
#define str_dwc_mtype target_022508a0
#define str_dwc_mresv target_022508ac
#define str_dwc_mver target_022508b8
#define DWCi_GetDefaultMatchFilter_data_022508d8 target_022508d8
#define gt2AddressToString target_0206f188
#define NNBeginNegotiationWithSocket target_02070474
#define DWCi_GetFriendListIndex target_02219704
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 target_0207424c();
 OS_SNPrintf();
 FillWords_02095524();
 DWC_Free();
 DWCi_SetGPStatus();
 DWCi_CloseMatching();
 dwc_match_DWCi_HandleGPError();
 DWCi_HandleSBError();
 DWCi_NNCompletedCallback();
M2C_UNK ** target_02221b20();
extern M2C_UNK DWCi_NNProgressCallback;
extern M2C_UNK target_0225084c;
extern M2C_UNK str_dwc_pid;
extern M2C_UNK str_dwc_mtype;
extern M2C_UNK str_dwc_mresv;
extern M2C_UNK str_dwc_mver;
extern M2C_UNK DWCi_GetDefaultMatchFilter_data_022508d8;
extern u8 target_02252a5c;
s32 target_0206c9dc();
s32 gt2AddressToString();
s32 NNBeginNegotiationWithSocket();
s32 DWCi_GetFriendListIndex();

s32 DWCi_DoNatNegotiationAsync(void *arg0) {
    M2C_UNK **temp_r4;
    s32 temp_r0;
    s32 var_r6;

    if (M2C_FIELD(arg0, u8 *, 0) == 0) {
        temp_r4 = target_02221b20();
        target_0207424c(M2C_FIELD(temp_r4, s32 *, 0xE4), gt2AddressToString(M2C_FIELD(arg0, s32 *, 4), 0, 0), M2C_FIELD(arg0, u16 *, 2), M2C_FIELD(arg0, s32 *, 8));
        if (DWCi_HandleSBError() != 0) {
            return 2;
        }
    }
    var_r6 = 0;
loop_4:
    temp_r0 = NNBeginNegotiationWithSocket(target_0206c9dc(*M2C_FIELD(target_02221b20(), s32 **, 4)), M2C_FIELD(arg0, s32 *, 8), M2C_FIELD(arg0, u8 *, 0), &DWCi_NNProgressCallback, DWCi_NNCompletedCallback, arg0);
    if (temp_r0 == 0) {
        return temp_r0;
    }
    if (temp_r0 != 3) {
        return temp_r0;
    }
    var_r6 += 1;
    if (var_r6 >= 5) {
        return temp_r0;
    }
    goto loop_4;
}

void DWCi_GetDefaultMatchFilter(M2C_UNK *arg0, s32 arg1, s32 arg2, s32 arg3) {
    OS_SNPrintf(arg0, 0x100, &DWCi_GetDefaultMatchFilter_data_022508d8, &str_dwc_mver, 3, &str_dwc_pid, arg1, arg2, arg2, &str_dwc_mtype, arg3, &str_dwc_mresv, &str_dwc_pid);
}

void ov030_0221fb54_usa_m2c(void) {
    M2C_UNK **temp_r5;
    M2C_UNK var_r6;
    M2C_UNK var_r7;
    s32 temp_r4;

    DWCi_SetGPStatus(1, &target_0225084c, 0);
    if (dwc_match_DWCi_HandleGPError() != 0) {
        return;
    }
    DWCi_CloseMatching();
    if (M2C_FIELD(target_02221b20(), s32 *, 0x20C) != 0) {
        var_r6 = 1;
    } else if (M2C_FIELD(target_02221b20(), u8 *, 0x15) == 2) {
        var_r6 = 1;
    } else {
        var_r6 = 0;
    }
    if (M2C_FIELD(target_02221b20(), s32 *, 0x20C) == 0) {
        var_r7 = 1;
    } else {
        var_r7 = 0;
    }
    temp_r5 = target_02221b20();
    temp_r4 = DWCi_GetFriendListIndex(M2C_FIELD(target_02221b20(), s32 *, 0x20C));
    M2C_FIELD(temp_r5, M2C_UNK (**)(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32), 0x464)(0, 1, var_r7, var_r6, temp_r4, M2C_FIELD(target_02221b20(), s32 *, 0x468));
    M2C_FIELD(target_02221b20(), s8 *, 0x1A9) = 0;
}

void ov030_022208bc_usa_m2c(void) {
    s32 temp_r1;
    s32 var_r6;
    u8 *var_r7;

    var_r6 = 0;
    var_r7 = &target_02252a5c;
    do {
        temp_r1 = M2C_FIELD(var_r7, s32 *, 4);
        if (temp_r1 != 0) {
            DWC_Free(4, temp_r1, 0);
        }
        var_r6 += 1;
        var_r7 += 0xC;
    } while (var_r6 < 0x9A);
    FillWords_02095524(0, &target_02252a5c, 0x738);
}

