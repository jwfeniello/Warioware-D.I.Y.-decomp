/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExitProgram main_020a7a14_usa_early_reads
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
#define CallDebugBreakSemihost target_020b687c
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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
M2C_UNK * target_020a8524(M2C_UNK *);
extern M2C_UNK target_021ddc70;
extern M2C_UNK target_021dddc8;
extern u16 target_021d4680;
extern u32 target_021ddc80[];
extern u32 target_021ddd80[];
extern u32 target_021ddda4[];
s32 target_02093d00(void *);
void OS_LockMutex(void *);
void OS_UnlockMutex(void *);
void CallDebugBreakSemihost(void);

void ExitProgram(void) {
    s32 temp_r1;
    u32 temp_r1_2;

    if (target_02093d00(&target_021dddc8) == 0) {
        *target_021ddd80 = VOL_FIELD(VOL_FIELD(&target_021d4680, void **, 4), u32 *, 0x6C);
        *target_021ddda4 = 1;
    } else if (*target_021ddd80 == VOL_FIELD(VOL_FIELD(&target_021d4680, void **, 4), u32 *, 0x6C)) {
        *target_021ddda4 += 1;
    } else {
        OS_LockMutex(&target_021dddc8);
        *target_021ddd80 = VOL_FIELD(VOL_FIELD(&target_021d4680, void **, 4), u32 *, 0x6C);
        *target_021ddda4 = 1;
    }
    if ((s32) VOL_FIELD(&target_021ddc70, s32 *, 8) > 0) {
        do {
            temp_r1 = VOL_FIELD(&target_021ddc70, s32 *, 8) - 1;
            M2C_UNK (*cb)() = (M2C_UNK (*)())((u32 *)target_021ddc80)[temp_r1];
            VOL_FIELD(&target_021ddc70, s32 *, 8) = temp_r1;
            cb();
        } while ((s32) VOL_FIELD(&target_021ddc70, s32 *, 8) > 0);
    }
    temp_r1_2 = *target_021ddda4 - 1;
    *target_021ddda4 = temp_r1_2;
    if (temp_r1_2 == 0) {
        OS_UnlockMutex(&target_021dddc8);
    }
    if (VOL_FIELD(&target_021ddc70, M2C_UNK (**)(), 0) != NULL) {
        VOL_FIELD(&target_021ddc70, M2C_UNK (**)(), 0)();
        VOL_FIELD(&target_021ddc70, M2C_UNK (**)(), 0) = NULL;
    }
    target_020a8524(NULL);
    CallDebugBreakSemihost();
}
