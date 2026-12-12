/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RetryCardCommandB5 main_020038a0_usa_refined
#define PollCardTransfer target_02003314
#define SendCardCommandB5 target_020030fc
#define WaitCardReadStatus target_02003274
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

