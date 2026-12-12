/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateCreationCursorSpriteAndSound ov012_021e4238_usa_point_update
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
#define MoveSpriteToObjectPos target_0200f144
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

struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_func_ov012_021e4238_arg1 {
    u8 padding_0[188];
    u8 field_bc;
};
struct Data_func_ov012_021e4238_arg0 {
    u8 padding_0[124964];
    u32 field_1e824;
};
extern M2C_UNK target_021ecd00;
void PlaySoundEffect(void *, s32);
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void MoveSpriteToObjectPos(void *, void *, u16, s32);

void UpdateCreationCursorSpriteAndSound(struct Data_func_ov012_021e4238_arg0 *arg0, struct Data_func_ov012_021e4238_arg1 *arg1) {
    M2C_UNK outgoing_4;
    M2C_UNK outgoing_0;
    s8 temp_r1;
    s32 var_r1;
    s32 var_r1_2;
    u8 temp_lr;

    if (arg0->field_1e824 != arg1->field_bc) {
        PlaySoundEffect(&arg0->padding_0[0x5C] + 0x2800, 0xE);
        temp_lr = arg1->field_bc;
        arg0->field_1e824 = (u32) temp_lr;
        MoveSpriteToObjectPos(&arg0->padding_0[0x14] + 0x18800, (void *) ((temp_lr * 0x170) + (s32) (&arg0->padding_0[0x3C4] + 0x18000)), 8U, 4);
        if (arg0->field_1e824 == 0) {
            var_r1 = 1;
        } else {
            var_r1 = 0;
        }
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_0[0x64] + 0x18C00), var_r1);
        if (arg0->field_1e824 == 1) {
            var_r1_2 = 1;
        } else {
            var_r1_2 = 0;
        }
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_0[0x8C] + 0x1A800), var_r1_2);
        M2C_FIELD(arg0, s32 *, 0x182F8) = 0;
        {
            struct Point { s32 x, y; } point;
            point.x = M2C_FIELD(&target_021ecd00, s32 *, 0x1B0);
            point.y = M2C_FIELD(&target_021ecd00, s32 *, 0x1B4) - 0x70;
            *(struct Point *)&(M2C_FIELD(arg0, s32 *, 0x18348)) = point;
        }
    }
}
