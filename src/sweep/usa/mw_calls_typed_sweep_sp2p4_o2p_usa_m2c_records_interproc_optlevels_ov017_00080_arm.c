/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectFramePickerObject ov017_021ec058_usa_m2c_records_interproc_sweep_sp2p4_natural_o2p
#define GetObjectAnimationByte16 target_02031458
#define PlaySoundEffect target_02005ba4
#define SetAnimationActive target_0200ee2c
#define MoveSpriteToObjectPos target_0200f144
#define RefreshGraphicsFramePreviews target_021f489c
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

struct Data_SetAnimationActive_arg0 {
    u8 padding_0[36];
    s32 field_24;
    u8 padding_28[4];
    u8 field_2c;
    u8 padding_2d[23];
    void * field_44;
    u32 field_48;
    u8 padding_4c[12];
    u32 field_58;
    u8 padding_5c[80];
    u32 field_ac;
    s32 field_b0;
    u32 field_b4;
    s32 field_b8;
};
struct Data_MoveSpriteToObjectPos_arg0 {
    u8 padding_0[20];
    s16 field_14;
    s16 field_16;
    u8 padding_18[32];
    s16 field_38;
    s16 field_3a;
    u8 padding_3c[12];
    u32 field_48;
};
struct Data_MoveSpriteToObjectPos_arg1 {
    u8 padding_0[20];
    s16 field_14;
    s16 field_16;
    u8 padding_18[32];
    s16 field_38;
    s16 field_3a;
};
struct Data_func_ov017_021ec058_arg1 {
    u8 padding_0[20];
    s16 field_14;
    s16 field_16;
    u8 padding_18[32];
    s16 field_38;
    s16 field_3a;
    u8 padding_3c[128];
    u8 field_bc;
};
struct Data_func_ov017_021ec058_arg0 {
    u8 padding_0[96500];
    u32 field_178f4;
    u8 padding_178f8[12];
    u16 field_17904;
    u16 field_17906;
    u8 padding_17908[342];
    s16 field_17a5e;
    u8 padding_17a60[8472];
    u8 field_19b78;
    u8 field_19b79;
    u8 padding_19b7a[22];
    u16 field_19b90;
    u16 field_19b92;
    u8 padding_19b94[7308];
    u8 field_1b820;
    u8 field_1b821;
    u8 padding_1b822[22];
    u16 field_1b838;
    u16 field_1b83a;
    u8 padding_1b83c[5460];
    u32 field_1cd90;
    u8 padding_1cd94[40];
    u32 field_1cdbc;
    u32 field_1cdc0;
};
struct Data_func_ov017_021f489c_arg0 {
    u8 padding_0[96500];
    u32 field_178f4;
    u8 padding_178f8[12];
    u16 field_17904;
    u16 field_17906;
    u8 padding_17908[204];
    u32 field_179d4;
    u8 padding_179d8[12];
    u32 field_179e4;
    u8 padding_179e8[72];
    s16 field_17a30;
    u8 padding_17a32[44];
    s16 field_17a5e;
    u8 padding_17a60[8472];
    u8 field_19b78;
    u8 field_19b79;
    u8 padding_19b7a[22];
    u16 field_19b90;
    u16 field_19b92;
    u8 padding_19b94[544];
    s16 field_19db4;
    s16 field_19db6;
    u8 padding_19db8[32];
    s16 field_19dd8;
    s16 field_19dda;
    u8 padding_19ddc[6724];
    u8 field_1b820;
    u8 field_1b821;
    u8 padding_1b822[22];
    u16 field_1b838;
    u16 field_1b83a;
    u8 padding_1b83c[5460];
    u32 field_1cd90;
    u8 padding_1cd94[40];
    u32 field_1cdbc;
    u32 field_1cdc0;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_021cad24;
extern s32 target_021a2bcc;
s32 GetObjectAnimationByte16(s32, s32, s32);
void PlaySoundEffect(void *, s32);
void SetAnimationActive(struct Data_SetAnimationActive_arg0 *, s32);
void MoveSpriteToObjectPos(struct Data_MoveSpriteToObjectPos_arg0 *, struct Data_MoveSpriteToObjectPos_arg1 *, u16, s32);
void RefreshGraphicsFramePreviews(struct Data_func_ov017_021f489c_arg0 *, s32);

void SelectFramePickerObject(struct Data_func_ov017_021ec058_arg0 *arg0, struct Data_func_ov017_021ec058_arg1 *arg1) {
    s32 temp_r4;
    s32 var_r8;

    temp_r4 = arg1->field_bc - 0x14;
    if ((GetObjectAnimationByte16(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), target_021a2bcc, temp_r4) != 0) && (arg0->field_1cdbc != temp_r4)) {
        arg0->field_1cdbc = (u32) temp_r4;
        MoveSpriteToObjectPos((struct Data_MoveSpriteToObjectPos_arg0 *) (&arg0->padding_0[0x8F0] + 0x17000), (struct Data_MoveSpriteToObjectPos_arg1 *) arg1, 8U, 4);
        var_r8 = 0;
        do {
            SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (((var_r8 + 0x23) * 0x170) + (s32) (&arg0->padding_0[0xAF0] + 0x14000)), 0);
            var_r8 += 1;
        } while (var_r8 < 2);
        RefreshGraphicsFramePreviews((struct Data_func_ov017_021f489c_arg0 *) arg0, 0);
        PlaySoundEffect(&arg0->padding_0[0x364] + 0x2800, 0xE);
    }
}

