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


extern u32 target_0220c9b8(u32);
extern u32 target_0220ecd8(u32);
extern u32 target_0220ed84(u32);

s32 ov030_0220cdc0_usa_operand_width(void *arg0) {
    struct Flags {
        unsigned char mode : 4;
        unsigned char other : 4;
    };
    u32 context = target_0220c9b8(16);
    unsigned state;

    state = ((struct Flags *)((u8 *)context + 0xD0C))->mode;
    if ((state == 0 || state == 4) &&
        (((int)*(u16 *)((u8 *)arg0 + 44) >> 4) & 1) == 1 &&
        target_0220ed84((u32)arg0 + 12) == 1) {
        return 6;
    }

    state = ((struct Flags *)((u8 *)context + 0xD0C))->mode;
    if ((state == 0 || state == 5) &&
        (((int)*(u16 *)((u8 *)arg0 + 44) >> 4) & 1) == 1 &&
        target_0220ecd8((u32)arg0 + 12) == 1) {
        return 7;
    }
    return -1;
}
