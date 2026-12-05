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
typedef struct st_2040604_0 {
    char padding_0[92];
    unsigned int field_5c;
    unsigned int field_60;
    char padding_64[80];
    unsigned int field_b4;
    unsigned int field_b8;
    char padding_bc[168];
    unsigned short field_164;
} st_2040604_0;



extern int target_020b6384();
extern int target_020c0544;
extern int target_020c0588;
extern unsigned int target_020c1c3c;
extern unsigned int target_020c1c40;

int main_02040604_usa_angr(unsigned int a0, st_2040604_0 *a1)
{
    st_2040604_0 *v0;  

    v0 = a1;
    if (a1)
        v0 = target_020b6384(v0, &target_020c0544, &target_020c0588, -0x1);
    v0->field_164 = v0->field_164 & 0xf3ff;
    a1->field_b4 = 0;
    a1->field_b8 = 0;
    a1->field_5c = target_020c1c3c;
    a1->field_60 = target_020c1c40;
    return target_020c1c40;
}

