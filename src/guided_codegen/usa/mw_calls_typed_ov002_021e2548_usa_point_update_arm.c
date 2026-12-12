/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateWidgetModeTransition_Anim8F ov002_021e2548_usa_point_update
#define StartAnimationSimple target_0200d730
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

struct Data_UpdateAnimationTimer_arg0 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov002_021e2548_arg1 {
    u8 padding_0[180];
    u32 field_b4;
    u32 field_b8;
};
struct Data_func_ov002_021e2548_arg0 {
    u8 padding_0[47512];
    u32 field_b998;
    u32 field_b99c;
};
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021ef7c0;
void StartAnimationSimple(void *, s32, s32);
void UpdateAnimationTimer(struct Data_UpdateAnimationTimer_arg0 *);

void AnimateWidgetModeTransition_Anim8F(struct Data_func_ov002_021e2548_arg0 *arg0, struct Data_func_ov002_021e2548_arg1 *arg1) {
    M2C_UNK outgoing_4;
    M2C_UNK outgoing_0;
    u32 temp_r1;
    u8 *temp_r4;

    temp_r4 = &arg0->padding_0[0x108];
    {
        struct CopyPair7 { s32 first, second; };
        *(struct CopyPair7 *)&(arg1->field_b4) = *(const struct CopyPair7 *)&(M2C_FIELD(&target_020bfc00, u32 *, 0));
    }
    UpdateAnimationTimer((struct Data_UpdateAnimationTimer_arg0 *) (temp_r4 + 0xB800));
    StartAnimationSimple(temp_r4 + 0xB800, 0, 0x8B);
    StartAnimationSimple(temp_r4 + 0xB800, 0x1E, 0x8F);
    StartAnimationSimple(temp_r4 + 0xB800, 0x2D, 0x8B);
    StartAnimationSimple(temp_r4 + 0xB800, 0x3C, 0x8F);
    StartAnimationSimple(temp_r4 + 0xB800, 0x4B, 0x8B);
    StartAnimationSimple(temp_r4 + 0xB800, 0x5A, 0x8F);
    {
        struct Point { s32 x, y; } point;
        point.x = M2C_FIELD(&target_021ef7c0, u32 *, 0x408);
        point.y = M2C_FIELD(&target_021ef7c0, s32 *, 0x40C) - 0x70;
        *(struct Point *)&(arg0->field_b998) = point;
    }
}
