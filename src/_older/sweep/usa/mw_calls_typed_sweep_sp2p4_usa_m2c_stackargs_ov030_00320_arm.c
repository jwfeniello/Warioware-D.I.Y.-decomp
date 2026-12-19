/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_DeleteFriendFromList ov030_02219cb4_usa_m2c_stackargs_sweep_sp2p4_natural
#define gFriendState target_02252a08
#define MI_CpuFill8 target_0209561c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern M2C_UNK gFriendState;
void MI_CpuFill8(u32, s32, u32);

void DWCi_DeleteFriendFromList(s32 arg0, u8 arg1, s32 arg2) {
    M2C_UNK (*temp_r3)(u8, s32, s32);

    if (M2C_FIELD(&gFriendState, void **, 0xC) == NULL) {
        return;
    }
    MI_CpuFill8((arg1 * 0xC) + arg0, 0, 0xCU);
    temp_r3 = M2C_FIELD(M2C_FIELD(&gFriendState, void **, 0xC), M2C_UNK (**)(u8, s32, s32), 0x3C);
    if (temp_r3 == NULL) {
        return;
    }
    temp_r3(arg1, arg2, M2C_FIELD(M2C_FIELD(&gFriendState, void **, 0xC), s32 *, 0x40));
}

