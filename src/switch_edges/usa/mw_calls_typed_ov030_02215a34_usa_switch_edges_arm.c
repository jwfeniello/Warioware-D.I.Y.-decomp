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


extern M2C_UNK target_02252840;

s32 ov030_02215a34_usa_switch_edges(u32 *arg0, u32 *arg1) {
    if (arg0 != NULL) {
        *arg0 = M2C_FIELD(&target_02252840, u32 *, 4);
    }
    if (arg1 != NULL) {
        switch (M2C_FIELD(&target_02252840, u32 *, 0)) {
case 2: case 3: case 4: case 5: case 8: 
            *arg1 = 6;
            break;
        case 6: 
            *arg1 = 3;
            break;
        case 7: 
            *arg1 = 4;
            break;
        case 10: case 11: case 12: case 13: 
            *arg1 = 1;
            break;
        case 1: case 9: 
            *arg1 = 7;
            break;
        case 14: 
            *arg1 = 5;
            break;
        case 15: case 17: case 19: 
            *arg1 = 6;
            break;
        case 16: case 18: case 20: case 21: 
            *arg1 = 2;
            break;
        default: case 0: 
            *arg1 = 0;
            break;
        }
    }
    return (s32) M2C_FIELD(&target_02252840, u32 *, 0);
}
