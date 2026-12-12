/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ProcessSceneDataTable ov011_021e1fd0_usa_m2c_records_sweep_sp2p4_natural_s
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

struct Data_func_ov011_021e1fd0_arg0 {
    u8 padding_0[84844];
    u32 field_14b6c;
    u32 field_14b70;
    u32 field_14b74;
    u32 field_14b78;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))


void ProcessSceneDataTable(struct Data_func_ov011_021e1fd0_arg0 *arg0, s32 arg1) {
    s32 temp_r2;

    arg0->field_14b6c += arg0->field_14b74;
    temp_r2 = (arg1 * 0x54) + (s32) (&arg0->padding_0[0x16C] + 0x14800);
    if (((s32) arg0->field_14b74 < 0) && ((s32) arg0->field_14b6c < 0x80000)) {
        arg0->field_14b6c = 0x80000;
        arg0->field_14b74 = 0;
    }
    if (((s32) arg0->field_14b74 > 0) && ((s32) arg0->field_14b6c > 0x80000)) {
        arg0->field_14b6c = 0x80000;
        arg0->field_14b74 = 0;
    }
    arg0->field_14b70 += arg0->field_14b78;
    if (((s32) arg0->field_14b78 < 0) && ((s32) arg0->field_14b70 < 0x68000)) {
        arg0->field_14b70 = 0x68000;
        arg0->field_14b78 = 0;
    }
    if (((s32) arg0->field_14b78 > 0) && ((s32) arg0->field_14b70 > 0x68000)) {
        arg0->field_14b70 = 0x68000;
        arg0->field_14b78 = 0;
    }
    M2C_FIELD(temp_r2, s32 *, 8) = (s32) ((s32) arg0->field_14b6c >> 0xC);
    M2C_FIELD(temp_r2, s32 *, 0xC) = (s32) ((s32) arg0->field_14b70 >> 0xC);
    M2C_FIELD(temp_r2, s32 *, 0x24) = (s32) M2C_FIELD(temp_r2, s32 *, 8);
    M2C_FIELD(temp_r2, s32 *, 0x28) = (s32) M2C_FIELD(temp_r2, s32 *, 0xC);
}

