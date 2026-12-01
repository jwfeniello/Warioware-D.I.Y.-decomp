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

struct Data_func_0200e360_arg0 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_func_0200ea20_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_func_0200ee2c_arg0 {
    u8 padding_0[44];
    u8 field_2c;
};
struct Data_func_ov016_021e0ed0_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[50795];
    u32 field_c6c4;
};
struct Data_func_ov016_021e0f70_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[50795];
    u32 field_c6c4;
};
struct Data_func_ov016_021e2ffc_arg0 {
    u8 padding_0[3248];
    u8 field_cb0;
};
struct Data_func_ov016_021e3470_arg0 {
    u8 padding_0[3248];
    u8 field_cb0;
};
struct Data_func_ov016_021e390c_arg0 {
    u8 padding_0[3248];
    u8 field_cb0;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
extern M2C_UNK target_020bfc00;
u32 target_0200e360();
void target_0200ea20();
void target_0200ee2c();
void target_021e2ffc();
void target_021e3470();
void target_021e390c();

void ov016_021e0ed0_usa_m2c_records_objects_sweep_sp2p4_both(struct Data_func_ov016_021e0ed0_arg0 *arg0, void *arg1) {
    u32 temp_r1;

    arg0->field_58 &= ~0x80;
    temp_r1 = arg0->field_c6c4;
    switch (temp_r1) {
    case 1:
        target_021e2ffc((struct Data_func_ov016_021e2ffc_arg0 *) arg0);
        target_0200e360((struct Data_func_0200e360_arg0 *) (&arg0->padding_59[0x807] + 0x5000));
        target_0200ea20((struct Data_func_0200ea20_arg0 *) (&arg0->padding_59[0x807] + 0x5000), 0);
        break;
    case 2:
        target_021e3470((struct Data_func_ov016_021e3470_arg0 *) arg0);
        target_0200e360((struct Data_func_0200e360_arg0 *) (&arg0->padding_59[0x807] + 0x5000));
        target_0200ea20((struct Data_func_0200ea20_arg0 *) (&arg0->padding_59[0x807] + 0x5000), 1);
        break;
    }
    M2C_FIELD(arg0, u32 *, 0xC6C0) = (u32) arg0->field_c6c4;
    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
}

void ov016_021e0f70_usa_m2c_records_objects_sweep_sp2p4_both(struct Data_func_ov016_021e0f70_arg0 *arg0, void *arg1) {
    u32 temp_r1;

    arg0->field_58 &= ~0x80;
    temp_r1 = arg0->field_c6c4;
    switch (temp_r1) {
    case 2:
        target_021e3470((struct Data_func_ov016_021e3470_arg0 *) arg0);
        target_0200e360((struct Data_func_0200e360_arg0 *) (&arg0->padding_59[0x697] + 0x5000));
        target_0200ee2c((struct Data_func_0200ee2c_arg0 *) (&arg0->padding_59[0x807] + 0x5000), 1);
        target_0200ea20((struct Data_func_0200ea20_arg0 *) (&arg0->padding_59[0x807] + 0x5000), 1);
        break;
    case 3:
        target_021e390c((struct Data_func_ov016_021e390c_arg0 *) arg0);
        target_0200e360((struct Data_func_0200e360_arg0 *) (&arg0->padding_59[0x807] + 0x5000));
        target_0200ea20((struct Data_func_0200ea20_arg0 *) (&arg0->padding_59[0x807] + 0x5000), 1);
        break;
    }
    M2C_FIELD(arg0, u32 *, 0xC6C0) = (u32) arg0->field_c6c4;
    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
}

