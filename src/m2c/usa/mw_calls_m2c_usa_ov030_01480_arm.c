/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NNS_FndDestroyExpHeap target_02087ebc
#define EnableIrqMask target_0209281c
#define HaltForever target_02094ec0
#define NNS_FndAllocFromExpHeapEx target_02087ec8
#define DisableIrqMask target_0209284c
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


 NNS_FndDestroyExpHeap();
 EnableIrqMask();
 HaltForever();
 target_022438d8();
 target_02244c28();
extern s32 target_022557e8;
extern void *target_022557e0;
s32 NNS_FndAllocFromExpHeapEx();
s32 DisableIrqMask();
void * target_022438b4();

void ov030_02242820_usa_m2c(s32 arg0) {
    void *temp_r0;

    temp_r0 = target_022438b4(((arg0 + 1) * 4) + 8, 4);
    M2C_FIELD(temp_r0, s16 *, 0) = (s16) (arg0 + 1);
    M2C_FIELD(temp_r0, s8 *, 2) = 0;
    M2C_FIELD(temp_r0, s8 *, 3) = 0;
}

void ov030_02242c38_usa_m2c(u8 *arg0, void *arg1) {
    M2C_FIELD(arg1, s16 *, 4) = (s16) (M2C_FIELD(arg1, s16 *, 4) + 1);
    if ((s32) M2C_FIELD(arg1, s16 *, 4) < (s32) M2C_FIELD(arg1, u16 *, 6)) {
        return;
    }
    M2C_FIELD(arg1, s8 *, 9) = 0;
    target_02244c28(1, arg0);
}

void ov030_022429a8_usa_m2c(void) {
    target_022438d8(&target_022557e0);
}

void ov030_02243844_usa_m2c(void) {
    NNS_FndDestroyExpHeap(target_022557e8);
    target_022557e8 = 0;
}

s32 ov030_02243868_usa_m2c(M2C_UNK arg0, M2C_UNK arg1) {
    s32 temp_r0;
    s32 temp_r5;

    temp_r5 = DisableIrqMask(1);
    temp_r0 = NNS_FndAllocFromExpHeapEx(target_022557e8, arg0, arg1);
    if (temp_r0 == 0) {
        HaltForever();
    }
    EnableIrqMask(temp_r5);
    return temp_r0;
}

