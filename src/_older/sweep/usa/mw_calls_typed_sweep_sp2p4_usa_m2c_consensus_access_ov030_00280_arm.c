/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_StopFriendProcess ov030_02219534_usa_m2c_consensus_access_sweep_sp2p4_calls
#define gFriendState target_02252a08
#define DWCi_SetError target_02215b6c
#define DWC_Free target_02215c0c
#define DWCi_CloseFriendProcess target_0221997c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern M2C_UNK gFriendState;
s32 DWCi_SetError();
s32 DWC_Free();
void DWCi_CloseFriendProcess();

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

