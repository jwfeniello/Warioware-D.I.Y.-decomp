/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Copy32 target_02095540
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


extern void Copy32(u32, u32, u32);

void ov030_0220d028_usa_linear_guards(u8 arg0, void * arg1, u8 arg2, void * arg3) {
    u16 value0;
    u8 value1;
    *(u8 *)((((u32)arg3) + 0x46d)) = arg0;
    value0 = *(u16 *)((((u32)arg1) + 0x2));
    if (((u32)((value0 & 2)) == (u32)(0))) {
    }
    *(u8 *)((((u32)arg3) + 0x46e)) = ((((u32)((value0 & 2)) == (u32)(0)) ? (((s32)(value0) >> 2) + 0x19) : ((s32)(value0) >> 2)) & 0xffu);
    value1 = *(u8 *)((((u32)arg3) + 0x46f));
    *(u8 *)((((u32)arg3) + 0x46f)) = ((value1 & ~ 0x7fu) | (arg2 & 0x7fu));
    Copy32(((u32)arg1), (((u32)arg3) + 0xbf0), 0xc0u);
    return;
}

