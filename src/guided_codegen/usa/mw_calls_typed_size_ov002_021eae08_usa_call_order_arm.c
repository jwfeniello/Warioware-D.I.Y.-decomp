/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionNumberDisplayByDigits ov002_021eae08_usa_call_order
#define SetControlVisibility target_0200ea20
#define _s32_div_f target_020b3f68
/* NAMES END */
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
typedef struct st_21eae08_0 {
    char padding_0[20];
    unsigned short field_14;
} st_21eae08_0;


extern int SetControlVisibility();
extern int _s32_div_f();

void PositionNumberDisplayByDigits(unsigned int a0, st_21eae08_0 *a1, int a2, unsigned int a3, unsigned int a4, unsigned int a5, unsigned int a6, unsigned int a7)
{
    unsigned int i;  
    unsigned long long v1;  

    if (a1)
        goto LABEL_21eae14;
    return;
LABEL_21eae14:
    i = 0;
    if (a2 != -0x1)
    {
        for (; 0 < a2; i += 1)
        {
            v1 = _s32_div_f(a2, 10);
            a2 = v1;
        }
    }
    else
    {
        i = 1;
    }
    a1->field_14 = 40 - (i - 1) * 8;
    SetControlVisibility(a1, 1);
    return;
}
