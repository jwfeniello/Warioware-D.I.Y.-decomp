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

typedef unsigned char uint8_t; typedef signed char int8_t;
typedef unsigned short uint16_t; typedef signed short int16_t;
typedef unsigned int uint32_t; typedef int int32_t;
typedef unsigned long long uint64_t; typedef long long int64_t;
typedef _Bool bool;
#define false 0
#define true 1



unsigned short * main_020954f0_usa_angr(unsigned short *a0, unsigned short *a1, int a2)
{
    int iter;  
    unsigned short v1;  

    iter = 0;
    while (1)
    {
        if (iter < a2)
        {
            v1 = *(short *)((char *)a0 + iter);
            goto LABEL_209550c;
        }
        else if (iter < a2)
        {
LABEL_209550c:
            *(unsigned short *)((char *)a1 + iter) = v1;
            goto LABEL_2095518;
        }
        else if (iter < a2)
        {
LABEL_2095518:
            iter += 2;
        }
        else if (iter >= a2)
        {
            break;
        }
    }
    return a0;
}

