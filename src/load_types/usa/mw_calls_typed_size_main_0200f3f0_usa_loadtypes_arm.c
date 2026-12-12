/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateWidgetScrollYMotion main_0200f3f0_usa_loadtypes
#define StartWidgetMotion target_0200d78c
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


extern void StartWidgetMotion(u32, u32, u32, u32, u32, u32, u32);
extern void UpdateAnimationTimer(u32);

void UpdateWidgetScrollYMotion(void * arg0, s16 arg1, s32 arg2, s16 arg3, s16 arg4) {
    UpdateAnimationTimer((((u32)arg0) + 0x24));
    StartWidgetMotion((((u32)arg0) + 0x24), 0, 0xffffffffu, arg1, arg2, 0, 1);
    StartWidgetMotion((((u32)arg0) + 0x24), 1, 0xffffffffu, arg1, arg2, 2, 3);
    StartWidgetMotion((((u32)arg0) + 0x24), 8, 0xffffffffu, arg3, (arg4), 0, 2);
    StartWidgetMotion((((u32)arg0) + 0x24), 0xfu, 0xffffffffu, arg3, (s16)(arg4), 0, 2);
    StartWidgetMotion((((u32)arg0) + 0x24), 0x10u, 0xffffffffu, arg3, 0x3e8u, 0, 2);
    u8 value0 = *(u8 *)((((u32)arg0) + 0x2c));
    *(u8 *)((((u32)arg0) + 0x2c)) = ((value0 & ~ 1) | 1);
}

