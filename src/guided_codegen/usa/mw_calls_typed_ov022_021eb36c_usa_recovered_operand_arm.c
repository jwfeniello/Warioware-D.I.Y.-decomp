/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartControlMotion ov022_021eb36c_usa_recovered_operand
#define _s32_div_f target_020b3f68
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
#define SetControlVisibility target_0200ea20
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
typedef struct st_21eb36c_0 {
    char padding_0[278132];
    char field_43e74;
    char padding_43e75[19];
    unsigned short field_43e88;
    unsigned short field_43e8a;
    char padding_43e8c[12];
    char field_43e98;
    char padding_43e99[7];
    u8 field_43ea0;
} st_21eb36c_0;



extern int target_020c0b70;
extern unsigned long long _s32_div_f(int, int);
extern void StartWidgetMotionDefault(void *, unsigned short, short, short, short, unsigned char);
extern void UpdateAnimationTimer(void *);
extern void SetControlVisibility(void *, int);

void StartControlMotion(st_21eb36c_0 *a0, short a1, unsigned int a2, unsigned int a3)
{
    unsigned long long v4;  
    unsigned long long v3;  
    unsigned long long v2;  
    unsigned long long v1;  
    unsigned int v0;  

    v0 = a3;
    a0->field_43e88 = 0;
    a0->field_43e8a = 0;
    UpdateAnimationTimer(&a0->field_43e98);
    v4 = _s32_div_f(1920, target_020c0b70);
    StartWidgetMotionDefault(&a0->field_43e98, v4, a1, 360, 80, 1);
    v3 = _s32_div_f(3600, target_020c0b70);
    StartWidgetMotionDefault(&a0->field_43e98, v3, a1, 128, 80, 1);
    v2 = _s32_div_f(27120, target_020c0b70);
    StartWidgetMotionDefault(&a0->field_43e98, v2, a1, 128, 80, 1);
    v1 = _s32_div_f(28800, target_020c0b70);
    StartWidgetMotionDefault(&a0->field_43e98, v1, a1, -0x68, 80, 1);
    u32 call_value_21_1 = (u32)(1);
    a0->field_43ea0 = a0->field_43ea0 & ~2;
    SetControlVisibility(&a0->field_43e74, call_value_21_1);
    return;
}
