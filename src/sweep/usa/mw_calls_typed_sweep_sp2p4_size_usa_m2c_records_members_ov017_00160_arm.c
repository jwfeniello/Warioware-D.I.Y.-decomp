/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveCanvasUndoSnapshot ov017_021f1a80_usa_m2c_records_members_sweep_sp2p4_natural_s
#define CopyCanvasLayerBuffer target_02012c1c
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

struct Data_CopyCanvasLayerBuffer_arg0 {
    u8 padding_0[8];
    u32 field_8;
    u8 padding_c[8];
    u16 field_14;
    u8 padding_16[2];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u8 padding_2c[56];
    u32 field_64;
    u32 field_68;
    u32 field_6c;
    u32 field_70;
};
struct Data_CopyCanvasLayerBuffer_arg1 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u16 field_14;
    u8 padding_16[2];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
    u32 field_28;
};
struct Data_func_ov017_021f1a80_arg0 {
    u8 padding_0[118178];
    u8 field_1cda2;
    u8 padding_1cda3[3997];
    u32 field_1dd40;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
M2C_UNK * CopyCanvasLayerBuffer(struct Data_CopyCanvasLayerBuffer_arg0 *, struct Data_CopyCanvasLayerBuffer_arg1 *);

void SaveCanvasUndoSnapshot(struct Data_func_ov017_021f1a80_arg0 *arg0) {
    s32 var_r0;
    s32 var_r9;
    u32 temp_r1;
    u32 var_r1;
    void *temp_r2;

    if (arg0->field_1cda2 != 0) {
        return;
    }
    arg0->field_1cda2 = 1;
    var_r9 = 0;
    do {
        temp_r1 = arg0->field_1dd40;
        temp_r2 = &arg0->padding_0[0xE40] + 0x1C000 + (var_r9 << 8);
        if (temp_r1 == 0) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        CopyCanvasLayerBuffer(temp_r2 + (var_r0 << 7), temp_r2 + (temp_r1 << 7));
        var_r9 += 1;
    } while (var_r9 < 4);
    if (arg0->field_1dd40 == 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    arg0->field_1dd40 = var_r1;
}

