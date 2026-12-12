/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleButtonPressWithSound ov027_021df9f8_usa_m2c_records_members_sweep_sp2p4_natural_s
#define PlaySoundEffect target_02005ba4
#define ActivateButtonAndPlaySound target_02037bd4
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

struct Data_func_ov027_021df9f8_arg0 {
    u8 padding_0[53600];
    u32 field_d160;
    u32 field_d164;
    u8 field_d168;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_021cad24;
void PlaySoundEffect(void *, s32);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);

void HandleButtonPressWithSound(struct Data_func_ov027_021df9f8_arg0 *arg0, void *arg1) {
    s32 outgoing_0;
    u32 temp_r2;

    if (arg0->field_d168 != 0) {
        outgoing_0 = 0;
        ActivateButtonAndPlaySound(arg0, arg1, 0U, 2, outgoing_0);
        arg0->field_d168 = 0;
        PlaySoundEffect(&arg0->padding_0[0x154] + 0xD000, 0x35);
        temp_r2 = arg0->field_d160 + 1;
        arg0->field_d164 = temp_r2;
        if ((s32) temp_r2 >= (s32) M2C_FIELD(M2C_FIELD(&target_021cad24, void **, 0xB2C), u8 *, 0x102)) {
            arg0->field_d164 = 0;
        }
        return;
    }
    outgoing_0 = 0;
    ActivateButtonAndPlaySound(arg0, arg1, 0U, 1, outgoing_0);
    arg0->field_d168 = 1;
    PlaySoundEffect(&arg0->padding_0[0x154] + 0xD000, 0x34);
    arg0->field_d164 = arg0->field_d160;
}

