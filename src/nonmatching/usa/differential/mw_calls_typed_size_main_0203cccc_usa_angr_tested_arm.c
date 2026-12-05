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
typedef struct st_203cccc_1 {
    char padding_0[1232];
    unsigned int field_4d0;
    unsigned int field_4d4;
    char padding_4d8[340];
    char field_62c;
} st_203cccc_1;

typedef struct st_203cccc_0 {
    char padding_0[45056];
    char field_b000;
    char padding_b001[1231];
    unsigned int field_b4d0;
    unsigned int field_b4d4;
    char padding_b4d8[340];
    char field_b62c;
} st_203cccc_0;



extern int target_0200c3cc();
extern int target_021a2760;

unsigned int main_0203cccc_usa_angr(st_203cccc_0 *a0, unsigned int a1, unsigned int a2, unsigned int a3, unsigned int a4, unsigned int a5, unsigned int a6, unsigned int a7)
{
    st_203cccc_1 *v0;  
    unsigned int v2;  
    st_203cccc_1 *v3;  

    v0 = (st_203cccc_1 *)(&a0->field_b000);
    v2 = (v0->field_4d0 ? target_0200c3cc(&target_021a2760, 31) : target_0200c3cc(&target_021a2760, v0->field_4d4 + 26));
    v3 = (st_203cccc_1 *)(&a0->field_b000);
    if (v3->field_62c)
        goto LABEL_203cd14;
    return v2;
LABEL_203cd14:
    if (v3->field_4d4)
    {
        if (v3->field_4d4 == 1)
            goto LABEL_203cd38;
        return v2;
LABEL_203cd38:
        return target_0200c3cc(&target_021a2760, 30);
    }
    return target_0200c3cc(&target_021a2760, 29);
}

