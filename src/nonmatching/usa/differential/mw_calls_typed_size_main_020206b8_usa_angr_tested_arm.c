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
typedef struct st_20206b8_0 {
    char padding_0[2];
    unsigned short field_2;
    char padding_4[4];
    unsigned short field_8;
    char field_a;
    char padding_b[5];
    unsigned short field_10;
} st_20206b8_0;


extern int target_0201eef0();
extern int target_0201ef1c();
extern int target_0201ef74();
extern int target_0201f248();

void main_020206b8_usa_angr(unsigned int a0, st_20206b8_0 *a1, unsigned int a2, unsigned int a3, unsigned int a4, unsigned int a5, unsigned int a6, unsigned int a7, unsigned int a8, unsigned int a9, unsigned int a10, unsigned int a11)
{
    unsigned int v2;  
    unsigned int v0;  
    unsigned int v1;  

    if (a1->field_2)
    {
        target_0201ef74(a0, 5, a2, a1);
        target_0201ef1c(a0, 11);
        return;
    }
    v2 = a1->field_8;
    if (7 >= (int)v2)
    {
        if ((int)v2 >= 7)
        {
            target_0201f248(a0, 1, a1->field_10, &a1[1].field_2, &a1->field_a, a3, v0, v1, a4, a5, a6, a7, a8, a9, a10, a11);
            return;
        }
        else if (2 < (int)v2)
        {
            return;
        }
        else if ((int)v2 < 0)
        {
            return;
        }
        else if (v2)
        {
            return;
        }
        else
        {
            target_0201eef0(a0, 9);
            return;
        }
    }
    else
    {
        if (9 >= (int)v2)
        {
            if (v2 == 9)
            {
                target_0201f248(a0, 0, a1->field_10, NULL, NULL, a3, v0, v1, a4, a5, a6, a7, a8, a9, a10, a11);
                return;
            }
            return;
        }
        else
        {
            if (v2 == 26)
            {
                target_0201f248(a0, 0, a1->field_10, NULL, NULL, a3, v0, v1, a4, a5, a6, a7, a8, a9, a10, a11);
                return;
            }
            return;
        }
    }
}

