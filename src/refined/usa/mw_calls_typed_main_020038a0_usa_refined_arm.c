/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RetryCardCommandB5 main_020038a0_usa_refined
#define PollCardTransfer target_02003314
#define SendCardCommandB5 target_020030fc
#define WaitCardReadStatus target_02003274
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_020c94a8;
extern s32 SendCardCommandB5();
extern s32 WaitCardReadStatus();
s32 PollCardTransfer();

s32 RetryCardCommandB5(void) {
    if ((M2C_FIELD(&target_020c94a8, s32 *, 0x28) == 5) || (M2C_FIELD(&target_020c94a8, s32 *, 0x28) & 0x80)) {
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 5;
        return 0;
    }
    if ((s32) SendCardCommandB5(M2C_FIELD(&target_020c94a8, s32 *, 0x44)) == 0) {
        PollCardTransfer();
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x95;
        return 0;
    }
    if (WaitCardReadStatus(-1) != 0) {
        return 1;
    }
    PollCardTransfer();
    M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x84;
    return 0;
}

