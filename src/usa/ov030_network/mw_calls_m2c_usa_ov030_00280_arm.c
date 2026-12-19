/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_RemoteAuthCallback ov030_022187cc_usa_m2c
#define gpGetInfo target_0205d740
#define MI_CpuFill8 target_0209561c
#define DWCi_SetError target_02215b6c
#define DWCi_GPConnectCallback target_02218694
#define DWCi_GPConnect target_022187e4
#define DWCi_RemoteLogin target_02218880
#define DWCi_RecvCallback target_0222203c
#define DWCi_PingCallback target_02222078
#define DWCi_GetUserData target_02218530
#define DWCi_CheckLogin target_02218df8
#define gpGetLoginTicket target_0205e1a4
#define DWC_GetGsProfileId target_02245634
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 gpGetInfo();
 target_0206c9dc();
 MI_CpuFill8();
 DWCi_SetError();
 DWCi_GPConnectCallback();
 DWCi_GPConnect();
 DWCi_RemoteLogin();
 DWCi_RecvCallback();
 DWCi_PingCallback();
extern M2C_UNK target_022529fc;
extern M2C_UNK target_02252a08;
extern s32 *target_02252874;
extern s32 DWCi_GetUserData();
extern s32 DWCi_CheckLogin();
s32 target_020501f4();
s32 gpGetLoginTicket();
s32 DWC_GetGsProfileId();
void target_022187cc();
void target_0221a324();

void ov030_02218400_usa_m2c(void) {
    DWCi_RemoteLogin(target_022187cc, 0);
    M2C_FIELD(M2C_FIELD(&target_022529fc, void **, 4), s32 *, 4) = 1;
    M2C_FIELD(M2C_FIELD(&target_022529fc, void **, 4), s32 *, 0x30) = 0;
}

s32 ov030_02218e24_usa_m2c(M2C_UNK arg0) {
    if (DWCi_CheckLogin() == 0) {
        return 0;
    }
    if (gpGetLoginTicket(*M2C_FIELD(&target_022529fc, s32 **, 4), arg0) == 0) {
        return 1;
    }
    return 0;
}

void ov030_02218334_usa_m2c(void) {
    DWCi_PingCallback();
}

void ov030_02217fc0_usa_m2c(void) {
    DWCi_RecvCallback();
}

s32 ov030_022196bc_usa_m2c(s32 arg0) {
    s32 temp_r0;
    s32 temp_r4;

    temp_r4 = M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18);
    if (temp_r4 == 0) {
        return 0;
    }
    temp_r0 = DWC_GetGsProfileId(DWCi_GetUserData(), (M2C_UNK *) ((arg0 * 0xC) + temp_r4));
    if ((temp_r0 != 0) && (temp_r0 != -1)) {
        return temp_r0;
    }
    return 0;
}

void ov030_022195bc_usa_m2c(M2C_UNK arg0, s32 *arg1) {
    if (M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) == 0) {
        return;
    }
    gpGetInfo(arg0, *arg1, 0, 0, target_0221a324, 0);
}

void DWCi_RemoteAuthCallback(M2C_UNK *arg0, M2C_UNK *arg1) {
    DWCi_GPConnect(arg0, arg1, DWCi_GPConnectCallback, 2);
}

void ov030_0221837c_usa_m2c(M2C_UNK *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    M2C_FIELD(&target_022529fc, M2C_UNK **, 4) = arg0;
    MI_CpuFill8(arg0, 0, 0x280);
    M2C_FIELD(M2C_FIELD(&target_022529fc, M2C_UNK **, 4), s32 *, 0) = arg2;
    M2C_FIELD(M2C_FIELD(&target_022529fc, M2C_UNK **, 4), s32 *, 4) = 0;
    M2C_FIELD(M2C_FIELD(&target_022529fc, M2C_UNK **, 4), s32 *, 8) = arg3;
    M2C_FIELD(M2C_FIELD(&target_022529fc, M2C_UNK **, 4), s32 *, 0xC) = arg4;
    M2C_FIELD(M2C_FIELD(&target_022529fc, M2C_UNK **, 4), s32 *, 0x10) = arg5;
    M2C_FIELD(M2C_FIELD(&target_022529fc, M2C_UNK **, 4), s32 *, 0x14) = arg6;
    M2C_FIELD(M2C_FIELD(&target_022529fc, M2C_UNK **, 4), s32 *, 0x18) = arg7;
    M2C_FIELD(M2C_FIELD(&target_022529fc, M2C_UNK **, 4), s32 *, 0x1C) = arg1;
}

void ov030_02218340_usa_m2c(void) {
    target_0206c9dc();
    M2C_FIELD(&target_02252874, s32 *, 4) = target_020501f4();
    DWCi_SetError(9, 0xFFFE8515);
    *M2C_FIELD(&target_02252874, s32 **, 0) = 0;
}

