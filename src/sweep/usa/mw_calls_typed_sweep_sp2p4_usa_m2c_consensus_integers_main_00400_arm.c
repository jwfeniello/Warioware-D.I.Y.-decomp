/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PushControlAnimationKeyframe main_0200d840_usa_m2c_consensus_integers_sweep_sp2p4_cast_implicit
#define PushAnimationKeyframe target_0200d7bc
#define UpdateAnimationTimer target_0200d814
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
void PushAnimationKeyframe(void *, u16, s16, s16, s16, u8, u8, s16);
void UpdateAnimationTimer(void *);

void PushControlAnimationKeyframe(void *arg0, s32 arg1) {
    UpdateAnimationTimer(arg0);
    PushAnimationKeyframe(arg0, 0U, -1, 0, 0, 1U, 1U, -1);
    PushAnimationKeyframe(arg0, 0x10U, -1, 0, (0 - (s16) (arg1 * 2)), 2U, 1U, -1);
    PushAnimationKeyframe(arg0, 0x18U, -1, 0, 0, 0U, 1U, -1);
    PushAnimationKeyframe(arg0, 0x20U, -1, 0, 0, 0U, 1U, -1);
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) | 2);
}

