/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_EndUpdateServers ov030_02219c7c_usa_m2c
#define DWC_Free target_02215c0c
#define NNFreeNegotiateList target_0206fb74
#define gpSendBuddyRequestA target_0205d86c
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 NNFreeNegotiateList();
 DWC_Free();
 target_0221a00c();
 target_022208bc();
 target_02221b10();
extern M2C_UNK target_0225083c;
extern M2C_UNK target_02252a08;
extern M2C_UNK target_02252a1c;
s32 gpSendBuddyRequestA();

void DWCi_EndUpdateServers(void) {
    M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), M2C_UNK (**)(M2C_UNK, u8, s32), 0x2C)(0, M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), u8 *, 0x1D), M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x30));
    M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0) = 2;
}

s32 ov030_02219f1c_usa_m2c(s32 arg0) {
    s32 temp_r4;

    temp_r4 = gpSendBuddyRequestA(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 4), arg0, &target_0225083c);
    target_0221a00c();
    return temp_r4;
}

s32 ov030_0221a7a8_usa_m2c(void) {
    return M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x20);
}

void ov030_0221a9cc_usa_m2c(void) {
    if (M2C_FIELD(&target_02252a1c, s32 *, 0x10) != 0) {
        M2C_FIELD(&target_02252a1c, s32 *, 0xC) = 1;
        return;
    }
    NNFreeNegotiateList();
}

void ov030_0221c724_usa_m2c(void) {
    target_02221b10(0);
    if (M2C_FIELD(&target_02252a1c, s32 *, 8) != 0) {
        DWC_Free(4, M2C_FIELD(&target_02252a1c, s32 *, 8), 0);
        M2C_FIELD(&target_02252a1c, s32 *, 8) = 0;
    }
    target_022208bc();
    if (M2C_FIELD(&target_02252a1c, s32 *, 0) != 0) {
        DWC_Free(4, M2C_FIELD(&target_02252a1c, s32 *, 0), 0);
        M2C_FIELD(&target_02252a1c, s32 *, 0) = 0;
    }
    M2C_FIELD(&target_02252a1c, s8 *, 0x1C) = 0;
    M2C_FIELD(&target_02252a1c, s8 *, 0x1D) = 0;
}

