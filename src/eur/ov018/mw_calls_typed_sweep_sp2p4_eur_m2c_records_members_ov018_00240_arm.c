/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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

struct Data_func_0200aacc_arg0 {
    u8 padding_0[28];
    u32 field_1c;
    u8 padding_20[12];
    u32 field_2c;
    u8 padding_30[72];
    s16 field_78;
};
struct Data_func_0200d8f0_arg0 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_020329b0_arg0 {
    u8 padding_0[1];
    u8 field_1;
    u8 field_2;
};
struct Data_func_ov018_021f527c_arg0 {
    u8 padding_0[133608];
    u8 field_209e8;
    u8 field_209e9;
};
struct Data_func_ov018_021f5318_arg0 {
    u8 padding_0[133608];
    u8 field_209e8;
    u8 field_209e9;
};
struct Data_func_ov018_021f53ac_arg0 {
    u8 padding_0[133608];
    u8 field_209e8;
    u8 field_209e9;
    u8 padding_209ea[6753];
    u8 field_2244b;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern struct Data_func_020329b0_arg0 *target_021a391c;
s32 target_020962fc(u16 *, void *, s32);
void target_0200aacc(struct Data_func_0200aacc_arg0 *, s16);
void target_0200d8f0(struct Data_func_0200d8f0_arg0 *);

void ov018_021f527c_eur_m2c_records_members_sweep_sp2p4_byte(struct Data_func_ov018_021f527c_arg0 *arg0) {
    target_020962fc((u16 *) target_021a391c, &arg0->padding_0[0x1E8] + 0x1C800, 0x19E7);
    target_0200d8f0(((void *)arg0) + 0xCB00);
    if ((arg0->field_209e8 == 0) && (arg0->field_209e9 == 0)) {
        target_0200aacc((struct Data_func_0200aacc_arg0 *) (&arg0->padding_0[0x3A4] + 0xC800), 0x192);
    } else if (arg0->field_209e9 != 0) {
        target_0200aacc((struct Data_func_0200aacc_arg0 *) (&arg0->padding_0[0x3A4] + 0xC800), 0x193);
    }
    arg0->field_209e8 = 1;
    arg0->field_209e9 = 0;
}

void ov018_021f5318_eur_m2c_records_members_sweep_sp2p4_natural(struct Data_func_ov018_021f5318_arg0 *arg0) {
    target_020962fc((u16 *) target_021a391c, &arg0->padding_0[0x1E8] + 0x1C800, 0x19E7);
    if ((arg0->field_209e8 == 0) && (arg0->field_209e9 == 0)) {
        target_0200aacc((struct Data_func_0200aacc_arg0 *) (&arg0->padding_0[0x3A4] + 0xC800), 0x192);
    } else if (arg0->field_209e9 != 0) {
        target_0200aacc((struct Data_func_0200aacc_arg0 *) (&arg0->padding_0[0x3A4] + 0xC800), 0x193);
    }
    arg0->field_209e8 = 1;
    arg0->field_209e9 = 0;
}

void ov018_021f53ac_eur_m2c_records_members_sweep_sp2p4_byte(struct Data_func_ov018_021f53ac_arg0 *arg0) {
    if (arg0->field_2244b != 0) {
        target_020962fc((u16 *) (&arg0->padding_0[0x264] + 0x20800), &arg0->padding_0[0x1E8] + 0x1C800, 0x19E7);
    } else {
        target_020962fc((u16 *) target_021a391c, &arg0->padding_0[0x1E8] + 0x1C800, 0x19E7);
    }
    target_0200d8f0(((void *)arg0) + 0xCB00);
    if ((arg0->field_209e8 == 0) && (arg0->field_209e9 == 0)) {
        target_0200aacc((struct Data_func_0200aacc_arg0 *) (&arg0->padding_0[0x3A4] + 0xC800), 0x192);
    } else if (arg0->field_209e9 != 0) {
        target_0200aacc((struct Data_func_0200aacc_arg0 *) (&arg0->padding_0[0x3A4] + 0xC800), 0x193);
    }
    arg0->field_209e8 = 1;
    arg0->field_209e9 = 0;
}

