/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollListDownStep ov009_021dfa24_usa_m2c_records_sweep_sp2p4_natural
#define PlaySoundEffect target_02005ba4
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

struct Data_func_ov009_021dfa24_arg0 {
    u8 padding_0[70232];
    u32 field_11258;
    u8 padding_1125c[8];
    u32 field_11264;
    u32 field_11268;
    u32 field_1126c;
    u32 field_11270;
    u32 field_11274;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
void PlaySoundEffect(void *, s32);

void ScrollListDownStep(struct Data_func_ov009_021dfa24_arg0 *arg0) {
    s32 temp_r1_2;
    u32 temp_lr;
    u32 temp_r1;

    temp_r1 = arg0->field_11274 - 1;
    arg0->field_11274 = temp_r1;
    if ((s32) temp_r1 >= 0) {
        return;
    }
    temp_lr = arg0->field_11268;
    arg0->field_11268 = temp_lr + 0x13;
    arg0->field_1126c = arg0->field_11264;
    temp_r1_2 = (arg0->field_11258 - 7) * 0x13;
    if ((s32) arg0->field_11268 > temp_r1_2) {
        arg0->field_11268 = (u32) temp_r1_2;
    }
    arg0->field_11270 = 8;
    arg0->field_11274 = 8;
    if (temp_lr == arg0->field_11268) {
        return;
    }
    PlaySoundEffect(&arg0->padding_0[0x120], 5);
}

