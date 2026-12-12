/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IncrementTransferCountAndShowPrompt ov005_021e8054_usa_m2c_records_members_sweep_sp2p4_natural
#define StartPendingTransferPromptAction target_021fc0dc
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

struct Data_func_ov005_021e8054_arg0_field22bd4 {
    u8 padding_0[11472];
    u32 field_2cd0;
};
struct Data_func_ov005_021e8054_arg0 {
    u8 padding_0[9644];
    u8 field_25ac;
    u8 padding_25ad[23];
    u32 field_25c4;
    u8 padding_25c8[132];
    u8 field_264c;
    u8 padding_264d[132487];
    struct Data_func_ov005_021e8054_arg0_field22bd4 * field_22bd4;
};
struct Data_func_ov005_021fc0dc_arg0 {
    u8 padding_0[9524];
    u32 field_2534;
    u8 padding_2538[80];
    u32 field_2588;
    u32 field_258c;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_02205e48;
void StartPendingTransferPromptAction(struct Data_func_ov005_021fc0dc_arg0 *, s32, s32);

void IncrementTransferCountAndShowPrompt(struct Data_func_ov005_021e8054_arg0 *arg0) {
    struct Data_func_ov005_021e8054_arg0_field22bd4 *temp_r1;
    u32 temp_r3;

    if (arg0->field_25c4 != 0) {
        temp_r1 = arg0->field_22bd4;
        temp_r3 = temp_r1->field_2cd0 + 1;
        temp_r1->field_2cd0 = temp_r3;
        if (temp_r3 > 0x270FU) {
            temp_r1->field_2cd0 = 0x270F;
        }
    }
    arg0->field_25ac = 0;
    arg0->field_264c |= 0x80;
    StartPendingTransferPromptAction((struct Data_func_ov005_021fc0dc_arg0 *) arg0, M2C_FIELD(&target_02205e48, s32 *, 0), M2C_FIELD(&target_02205e48, s32 *, 4));
}

