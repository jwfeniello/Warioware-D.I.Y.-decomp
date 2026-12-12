/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
#define SetIrqDisableBit target_02094b80
#define DisableIrq target_02094b6c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))


 OS_LockMutex();
 OS_UnlockMutex();
 SetIrqDisableBit();
 target_02226b19();
extern M2C_UNK target_022541c4;
extern s32 DisableIrq();
extern s32 target_022541b4;
extern s8 target_02254130;

s32 ov030_02226328_usa_context(s32 arg0, s32 arg1) {
    s32 temp_r4;

    if (arg1 > 0) {
        OS_LockMutex(&target_022541c4);
        temp_r4 = M2C_FIELD(&target_02254130, s32 (**)(s32), 4)(arg1);
        OS_UnlockMutex(&target_022541c4);
        return temp_r4;
    }
    return 0;
}

void ov030_02226b54_usa_context(s32 arg0, s32 *arg1, u8 *arg2, s32 arg3) {
    target_02226b19(arg0, (s32 *) arg2, (u8 *) arg3);
}

void ov030_02226358_usa_context(s32 arg0, s32 arg1, s32 arg2) {
    if ((arg1 != 0) && (arg2 > 0)) {
        OS_LockMutex(&target_022541c4);
        M2C_FIELD(&target_02254130, M2C_UNK (**)(s32), 0xC)(arg1);
        OS_UnlockMutex(&target_022541c4);
    }
}

s32 ov030_022263a8_usa_context(void) {
    s32 temp_r0;
    s32 temp_r2;
    s32 var_r4;

    temp_r0 = DisableIrq();
    if (M2C_FIELD(&target_02254130, s32 *, 0x68) == M2C_FIELD(&target_02254130, s32 *, 0x6C)) {
        var_r4 = 0;
    } else {
        var_r4 = (&target_022541b4)[M2C_FIELD(&target_02254130, s32 *, 0x6C)];
        temp_r2 = M2C_FIELD(&target_02254130, s32 *, 0x6C) + 1;
        M2C_FIELD(&target_02254130, s32 *, 0x6C) = temp_r2;
        if (temp_r2 >= 4) {
            M2C_FIELD(&target_02254130, s32 *, 0x6C) = 0;
        }
    }
    SetIrqDisableBit(temp_r0);
    return var_r4;
}

