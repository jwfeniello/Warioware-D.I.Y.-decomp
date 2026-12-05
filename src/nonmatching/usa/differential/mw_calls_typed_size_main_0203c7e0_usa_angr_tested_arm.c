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
typedef struct st_203c7e0_0 {
    char padding_0[45056];
    char field_b000;
    char padding_b001[1231];
    unsigned int field_b4d0;
    char padding_b4d4[4];
    unsigned int field_b4d8;
} st_203c7e0_0;


extern int target_0200ea20();

void main_0203c7e0_usa_angr(st_203c7e0_0 *a0, unsigned short a1, unsigned short a2, unsigned int a3)
{
    int i;  
    unsigned int j;  
    unsigned int *v3;  
    unsigned int v4;  
    unsigned short *v5;  
    unsigned short *v6;  
    unsigned short *v7;  
    unsigned int v0;  

    v0 = a3;
    i = 0;
    do
    {
        target_0200ea20(&a0->padding_0[30832 + 368 * i], 0);
        i += 1;
    } while (i < 36);
    j = 0;
    for (v3 = &a0->field_b000; (int)j < (int)v3[310]; j += 1)
    {
        if (!v3[308])
        {
            v4 = j * 368;
            if (18 > (int)j)
            {
                v5 = &a0->padding_0[v4 + 0x7800];
                v5[66] = a1 + (unsigned short)j * 11;
                v5[67] = a2;
            }
            else
            {
                v6 = &a0->padding_0[v4 + 0x7800];
                v6[66] = a1 + (unsigned short)(j - 18) * 11;
                v6[67] = a2 + 16;
            }
        }
        else
        {
            v4 = j * 368;
            v7 = &a0->padding_0[v4 + 0x7800];
            v7[66] = a1 + (unsigned short)j * 16 + (unsigned short)((int)(j + ((int)(j) >> 1 >> 30)) >> 2) * 16;
            v7[67] = a2;
        }
        target_0200ea20(&a0->padding_0[30832 + v4], 1);
    }
    return;
}

