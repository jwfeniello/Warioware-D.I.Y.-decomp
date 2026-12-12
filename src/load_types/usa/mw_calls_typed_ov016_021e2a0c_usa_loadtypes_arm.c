/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateSceneDisplayWidget ov016_021e2a0c_usa_loadtypes
#define StartWidgetMotionDefault target_0200d75c
#define StartWidgetMotion target_0200d78c
#define UpdateAnimationTimer target_0200d814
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
typedef struct st_21e2a0c_0 {
    char padding_0[36];
    char field_24;
    char padding_25[7];
    u8 field_2c;
    char padding_2d[11];
    short field_38;
} st_21e2a0c_0;


extern int StartWidgetMotionDefault();
extern int StartWidgetMotion();
extern int UpdateAnimationTimer();

void AnimateSceneDisplayWidget(unsigned int a0, st_21e2a0c_0 *a1, unsigned int a2)
{
    UpdateAnimationTimer(&a1->field_24);
    if (a2)
    {
        StartWidgetMotionDefault(&a1->field_24, 0, -0x1, -0xff, 0, 4);
        StartWidgetMotionDefault(&a1->field_24, 12, -0x1, 0, 0, 0);
    }
    else
    {
        StartWidgetMotionDefault(&a1->field_24, 0, -0x1, a1->field_38, 0, 2);
        StartWidgetMotion(&a1->field_24, 8, -0x1, -0xff, 0, 0, 254);
    }
    a1->field_2c = a1->field_2c & ~0x1u;
    return;
}

