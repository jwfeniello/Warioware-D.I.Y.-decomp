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

struct Data_func_020b4af8_arg1 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
};
struct Data_func_020b4c00_arg0 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_020b4c1c_arg0 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_020b4fa4_arg1 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_020b5854_arg1 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u32 field_14;
};
struct Data_func_020b5854_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
};
struct Data_func_020b59a8_arg1 {
    u32 field_0;
    u8 padding_4[8];
    u32 field_c;
};
struct Data_func_020b5ad8_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u8 padding_c[12];
    u32 field_18;
};
struct Data_func_020b5ad8_arg2 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
};
struct Data_func_020b5b38_arg1 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u32 field_14;
};
struct Data_func_020b5b38_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
};
struct Data_func_020b5d14_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u8 padding_c[12];
    u32 field_18;
};
struct Data_func_020b5d70_arg0 {
    u8 padding_0[16];
    u32 field_10;
};
struct Data_func_020b666c_arg0 {
    u8 padding_0[24];
    u32 field_18;
    u8 padding_1c[68];
    u32 field_60;
    u8 padding_64[4];
    u16 field_68;
    u8 field_6a;
};
struct Data_func_020b66c8_arg1 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_020b66c8_arg0 {
    u8 padding_0[104];
    u16 field_68;
    u8 field_6a;
    u8 field_6b;
    u8 field_6c;
};
struct Data_func_020b67b8_arg0 {
    u8 padding_0[44];
    u32 field_2c;
    u32 field_30;
    u32 field_34;
    u32 field_38;
    u32 field_3c;
    u32 field_40;
    u32 field_44;
    u32 field_48;
    u8 padding_4c[16];
    u32 field_5c;
    u8 padding_60[4];
    u32 field_64;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
s32 target_020b497c(s8 *, s32 *);
s32 target_020b4af8(s32, struct Data_func_020b4af8_arg1 *);
s32 target_020b4fa4(u8 **, struct Data_func_020b4fa4_arg1 *, void *);
s32 target_020b5854(struct Data_func_020b5854_arg0 *, struct Data_func_020b5854_arg1 *);
s32 target_020b59a8(u8 *, struct Data_func_020b59a8_arg1 *);
s32 target_020b64bc(u8 *, u8 *, u32 *);
u32 target_020b4c00(struct Data_func_020b4c00_arg0 *);
u32 target_020b4c1c(struct Data_func_020b4c1c_arg0 *);
void * target_020b4a08(u8 *, s32 *);
void * target_020b5b38(struct Data_func_020b5b38_arg0 *, struct Data_func_020b5b38_arg1 *, s32 *);
void target_020b5ad8(struct Data_func_020b5ad8_arg0 *, u32 *, struct Data_func_020b5ad8_arg2 *, void *);
void target_020b5d14(struct Data_func_020b5d14_arg0 *, s32, s32);
void target_020b5d70(struct Data_func_020b5d70_arg0 *);
void target_020b6154(s32 *, void *, u32 *);
void target_020b646c(void);
void target_020b66c8(struct Data_func_020b66c8_arg0 *, struct Data_func_020b66c8_arg1 *);
void target_020b67b8(struct Data_func_020b67b8_arg0 *, void *);

void main_020b66c8_usa_recovered_locals(struct Data_func_020b66c8_arg0 *arg0, struct Data_func_020b66c8_arg1 *arg1) {
    u32 temp_r1;
    u8 var_r2;
    u8 var_r0;
    s32 temp_r4;
    u8 var_r2_2;
    u8 temp_r0;
    u8 *temp_r0_2;
    s32 temp_r5;

    temp_r1 = arg1->field_4;
    temp_r0 = VOL_FIELD(temp_r1, u8 *, 0);
    temp_r4 = temp_r0 & 0x40;
    if (temp_r4 != 0) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    arg0->field_6b = var_r2;
    if (temp_r0 & 0x20) {
        var_r2_2 = 1;
    } else {
        var_r2_2 = 0;
    }
    temp_r5 = temp_r0 & 0x80;
    arg0->field_6a = var_r2_2;
    if (temp_r5 != 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    arg0->field_6c = var_r0;
    arg0->field_68 = VOL_FIELD(temp_r1, u8 *, 1) * 0x10;
    arg0->field_68 |= 0x4000;
    temp_r0_2 = target_020b4a08(temp_r1 + 2, (s32 *) &arg0->padding_0[0x60]);
    if (temp_r4 != 0) {
        target_020b4a08(temp_r0_2, (s32 *) &arg0->padding_0[0x64]);
    }
    if (temp_r4 != 0) {
        if (temp_r5 != 0) {
            VOL_FIELD(arg0, s32 *, 0x18) = (s32) VOL_FIELD(arg0, s32 *, 0x38);
        } else {
            VOL_FIELD(arg0, s32 *, 0x18) = (s32) VOL_FIELD(arg0, s32 *, 0x48);
        }
        return;
    }
    VOL_FIELD(arg0, s32 *, 0x18) = (s32) VOL_FIELD(arg0, s32 *, 0x14);
}
