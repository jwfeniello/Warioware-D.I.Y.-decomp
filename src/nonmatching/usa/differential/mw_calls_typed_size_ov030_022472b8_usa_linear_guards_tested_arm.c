/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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


extern u8 target_0225585c[];
extern u8 target_0225586c[];
extern void target_02245f6c(void);
extern void target_02245f80(void);

void ov030_022472b8_usa_linear_guards(void * arg0, void * arg1) {
    u32 value0;
    u32 value1;
    u32 value2;
    u32 value3;
    u32 value4;
    u32 value5;
    u32 value6;
    u32 value7;
    u32 value8;
    u32 value9;
    u32 value10;
    u32 value11;
    *(u32 *)(((u32)arg0)) = 0;
    *(u32 *)(((u32)arg1)) = 0;
    target_02245f6c();
    value0 = *(u32 *)(((u32)target_0225585c));
    if (((u32)(value0) != (u32)(0))) {
        if (((u32)((*(u32 *)(((*(u32 *)((value0 + 0xc))) + 0x14)))) != (u32)(0))) {
            *(u32 *)(((u32)arg0)) = (*(u32 *)(((*(u32 *)(((*(u32 *)((value0 + 0xc))) + 0x30))) + 0x4)));
            value6 = *(u32 *)(((u32)target_0225585c));
            value8 = *(u32 *)(((*(u32 *)((value6 + 0xc))) + 0x14));
            if (((u32)(value8) == (u32)(0xffffffffu))) {
            } else {
                value10 = *(u32 *)(((*(u32 *)((value6 + 0xc))) + 0x14));
            }
            *(u32 *)(((u32)arg1)) = (((u32)(value8) == (u32)(0xffffffffu)) ? 0 : value10);
        }
    } else {
        if (((u32)((*(u32 *)(((u32)target_0225586c)))) != (u32)(0))) {
        } else {
        }
    }
    target_02245f80();
    return;
}

