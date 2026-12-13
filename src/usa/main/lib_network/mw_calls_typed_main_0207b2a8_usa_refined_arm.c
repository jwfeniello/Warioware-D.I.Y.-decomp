/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WakeThreadLocked target_020934dc
#define SetIrqDisableBit target_02094b80
#define OS_IsThreadTerminated target_02093410
#define DisableIrq target_02094b6c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK WakeThreadLocked();
M2C_UNK SetIrqDisableBit();
extern M2C_UNK target_021cdcec;
extern s8 target_021cdb44;
s32 OS_IsThreadTerminated();
s32 DisableIrq();

s32 main_0207b2a8_usa_refined(void) {
    s32 temp_r4;
    s32 temp_r0;

    temp_r4 = DisableIrq();
    temp_r0 = OS_IsThreadTerminated(&target_021cdcec);
    if ((temp_r0 == 0) && (M2C_FIELD(&target_021cdb44, s32 *, 0x44) == 0)) {
        M2C_FIELD(&target_021cdb44, s32 *, 0x44) = 1;
        WakeThreadLocked(&target_021cdcec);
    }
    SetIrqDisableBit(temp_r4);
    return temp_r0;
}

