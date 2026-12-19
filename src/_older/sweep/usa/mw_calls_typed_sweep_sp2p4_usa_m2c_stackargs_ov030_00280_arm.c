/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_CanChangeFriendList ov030_02218f98_usa_m2c_stackargs_sweep_sp2p4_natural
#define DWC_DeleteBuddyFriendData ov030_02218fcc_usa_m2c_stackargs_sweep_sp2p4_natural
#define DWC_SetBuddyFriendCallback ov030_02219060_usa_m2c_stackargs_sweep_sp2p4_natural
#define DWCi_StopFriendProcess ov030_02219534_usa_m2c_stackargs_sweep_sp2p4_natural
#define gFriendState target_02252a08
#define DWCi_GetUserData target_02218530
#define gpIsBuddy target_0205dd50
#define gpDeleteBuddy target_0205ddc8
#define DWCi_SetError target_02215b6c
#define DWC_Free target_02215c0c
#define DWCi_CheckLogin target_02218df8
#define DWC_GetGsProfileId target_02245634
#define MI_CpuFill8 target_0209561c
#define DWCi_CloseFriendProcess target_0221997c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern M2C_UNK gFriendState;
s32 gpIsBuddy(s32 **, s32);
s32 gpDeleteBuddy(s32 **, s32);
s32 DWCi_SetError(s32, s32);
s32 DWC_Free(s32, s32, s32);
s32 DWCi_GetUserData(void);
s32 DWCi_CheckLogin(void);
s32 DWC_GetGsProfileId(void *, void *);
void MI_CpuFill8(u32, s32, u32);
void DWCi_CloseFriendProcess(void);

s32 DWC_CanChangeFriendList(void) {
    if ((M2C_FIELD(&gFriendState, void **, 0xC) != NULL) && ((u32) (u8) (M2C_FIELD(M2C_FIELD(&gFriendState, void **, 0xC), u8 *, 0x1E) + 0xFF) <= 1U)) {
        return 0;
    }
    return 1;
}

void DWC_DeleteBuddyFriendData(s32 *arg0) {
    s32 temp_r0;

    if ((M2C_FIELD(&gFriendState, void **, 0xC) != NULL) && (DWCi_CheckLogin() != 0) && (DWCi_GetUserData() != 0)) {
        temp_r0 = DWC_GetGsProfileId((void *) DWCi_GetUserData(), arg0);
        if ((temp_r0 != 0) && (temp_r0 != -1)) {
            if (gpIsBuddy(M2C_FIELD(M2C_FIELD(&gFriendState, void **, 0xC), s32 ***, 4), temp_r0) != 0) {
                gpDeleteBuddy(M2C_FIELD(M2C_FIELD(&gFriendState, void **, 0xC), s32 ***, 4), temp_r0);
            }
        }
    }
    MI_CpuFill8((u32) arg0, 0, 0xCU);
}

s32 DWC_SetBuddyFriendCallback(s32 *arg0, u8 *arg1) {
    if (M2C_FIELD(&gFriendState, void **, 0xC) == NULL) {
        return 0;
    }
    M2C_FIELD(M2C_FIELD(&gFriendState, void **, 0xC), s32 **, 0x44) = arg0;
    M2C_FIELD(M2C_FIELD(&gFriendState, void **, 0xC), u8 **, 0x48) = arg1;
    return 1;
}

void DWCi_StopFriendProcess(u32 arg0, s32 arg1) {
    s32 temp_r0;
    s32 temp_r1;

    if ((M2C_FIELD(&gFriendState, void **, 0xC) != NULL) && (arg0 != 0)) {
        DWCi_SetError((s32) arg0, arg1);
        temp_r0 = M2C_FIELD(M2C_FIELD(&gFriendState, void **, 0xC), s32 *, 0);
        if ((temp_r0 != 0) && (temp_r0 != 2)) {
            temp_r1 = M2C_FIELD(M2C_FIELD(&gFriendState, void **, 0xC), s32 *, 0x5C);
            if (temp_r1 != 0) {
                DWC_Free(4, temp_r1, 0);
                M2C_FIELD(M2C_FIELD(&gFriendState, void **, 0xC), s32 *, 0x5C) = 0;
            }
            M2C_FIELD(M2C_FIELD(&gFriendState, void **, 0xC), M2C_UNK (**)(u32, u8, s32), 0x2C)(arg0, M2C_FIELD(M2C_FIELD(&gFriendState, void **, 0xC), u8 *, 0x1D), M2C_FIELD(M2C_FIELD(&gFriendState, void **, 0xC), s32 *, 0x30));
        }
        DWCi_CloseFriendProcess();
    }
}

