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



char * main_02078160_usa_angr(char *a0, char *iter, int a2, char *a3)
{
    char *v0;  
    unsigned int v1;  
    char *v10;  
    unsigned int v2;  
    unsigned int v3;  
    int v4;  
    int i;  
    int v6;  
    char v7;  
    char v8;  
    unsigned int v9;  

    v0 = a0 + 4;
    v1 = 0x1000000 + *a0 * 0x1000000;
    v2 = a0[1] * 0x1000000;
    v3 = v0[v1 >> 24];
    v4 = a2 - 1;
    if (a2 - 1 >= 0)
    {
        do
        {
            i = v4;
            v2 += v3 * 0x1000000;
            v6 = i - 1;
            v7 = v0[v2 >> 24];
            v8 = *iter;
            iter += 1;
            v0[v1 >> 24] = v7;
            v0[v2 >> 24] = v3;
            v1 += 0x1000000;
            v9 = v0[v1 >> 24];
            v10 = a3 + 1;
            *a3 = v8 ^ v0[v3 + v7 & 0xff];
            v3 = v9;
            v4 = v6;
            a3 = v10;
        } while (1 <= i);
    }
    *(v0 - 4) = v1 - 0x1000000 >> 24;
    *(v0 - 3) = v2 >> 24;
    return v0;
}

