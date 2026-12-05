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
typedef struct st_209a6a0_0 {
    unsigned int field_0;
    unsigned int field_4;
    unsigned int field_8;
    unsigned int field_c;
    unsigned int field_10;
    unsigned int field_14;
    unsigned short field_18;
    unsigned short field_1a;
} st_209a6a0_0;

typedef struct st_209a6a0_1 {
    unsigned int field_0;
    unsigned int field_4;
    unsigned short field_8;
    unsigned short field_a;
} st_209a6a0_1;



extern unsigned int target_04000290;
extern unsigned int target_04000294;
extern unsigned int target_04000298;
extern unsigned int target_0400029c;
extern unsigned int target_040002b8;
extern unsigned int target_040002bc;
extern unsigned short target_04000280;
extern unsigned short target_040002b0;

void main_0209a6a0_usa_angr(st_209a6a0_0 *a0)
{
    unsigned int v0;  
    unsigned int v1;  
    unsigned int v2;  
    unsigned short v3;  
    st_209a6a0_1 *v4;  
    unsigned int v5;  

    v0 = a0->field_4;
    v1 = a0->field_8;
    v2 = a0->field_c;
    target_04000290 = a0->field_0;
    target_04000294 = v0;
    target_04000298 = v1;
    target_0400029c = v2;
    v3 = a0->field_1a;
    target_04000280 = a0->field_18;
    target_040002b0 = v3;
    v4 = (st_209a6a0_1 *)(&a0->field_10);
    v5 = v4->field_4;
    target_040002b8 = v4->field_0;
    target_040002bc = v5;
    return;
}

