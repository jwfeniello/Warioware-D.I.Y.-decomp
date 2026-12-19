/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCs_FlushSendPool ov030_02221be0_usa_m2c
#define DWCi_QR2AddErrorCallback ov030_022214cc_usa_m2c
#define DWCs_HasSendPoolSpace ov030_02221bc4_usa_m2c
#define MI_CpuFill8 target_0209561c
#define DWCi_StopMatching target_0221bebc
#define DWCi_HandleQR2Error target_02221088
#define DWCs_FlushSendPoolWith target_02221bf4
#define gt2Send target_0206c814
#define DWCi_IsError target_02215b50
#define DWCi_IsValidAID target_02217ae4
#define DWCs_GetRequiredHeaderSize target_02221fdc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 MI_CpuFill8();
 DWCi_StopMatching();
 DWCi_HandleQR2Error();
 target_02221b44();
 DWCs_FlushSendPoolWith();
extern M2C_UNK *target_02253194;
extern s32 target_02221bc4();
extern void *target_02252a1c;
extern void *target_0225319c;
s32 gt2Send();
s32 DWCi_IsError();
s32 target_02217860();
s32 DWCi_IsValidAID();
s32 DWCs_GetRequiredHeaderSize();
s32 target_02222310();
s32 target_0222272c();
void * target_02221b20();

void ov030_02221b10_usa_m2c(s32 arg0) {
    M2C_FIELD(&target_02252a1c, s32 *, 4) = arg0;
}

s32 ov030_02221dc0_usa_m2c(u8 arg0, s16 arg1) {
    s32 temp_r4;

    if ((DWCi_IsError() != 0) || ((arg1 == 1) && (target_02217860(arg0) == 0)) || (DWCi_IsValidAID(arg0) == 0)) {
        return 0;
    }
    if (target_02222310(arg0) == 1) {
        return 0;
    }
    temp_r4 = target_0222272c(arg0);
    if (temp_r4 < DWCs_GetRequiredHeaderSize(arg1)) {
        return 0;
    }
    if (target_02221bc4() != 0) {
        return 1;
    }
    return 0;
}

void DWCs_FlushSendPool(void) {
    DWCs_FlushSendPoolWith(gt2Send);
}

void ov030_02221ffc_usa_m2c(void *arg0) {
    target_0225319c = arg0;
    MI_CpuFill8(arg0, 0, 0x614);
    M2C_FIELD(target_0225319c, s16 *, 0x610) = 0x5B9;
    target_02221b44();
}

void * ov030_02221b20_usa_m2c(void) {
    return M2C_FIELD(&target_02252a1c, void **, 4);
}

void ov030_02221b30_usa_m2c(s32 arg0) {
    M2C_FIELD(M2C_FIELD(&target_02252a1c, void **, 4), s32 *, 0x1A0) = arg0;
}

void DWCi_QR2AddErrorCallback(void) {
    DWCi_HandleQR2Error();
}

s32 DWCs_HasSendPoolSpace(void) {
    if ((s32) M2C_FIELD(&target_02253194, s32 *, 4) < 0x6000) {
        return 1;
    }
    return 0;
}

s32 ov030_02221aa0_usa_m2c(s32 arg0) {
    void *temp_r0;

    if (arg0 != 0) {
        return 1;
    }
    if (M2C_FIELD(target_02221b20(), u8 *, 0x15) != 3) {
        temp_r0 = target_02221b20();
        M2C_FIELD(temp_r0, u8 *, 0x17D) = (u8) (M2C_FIELD(temp_r0, u8 *, 0x17D) + 1);
    }
    if ((M2C_FIELD(target_02221b20(), u8 *, 0x15) == 3) || ((u32) M2C_FIELD(target_02221b20(), u8 *, 0x17D) >= 5U)) {
        DWCi_StopMatching(6U, 0xFFFEAE6C);
        return 0;
    }
    return 1;
}

