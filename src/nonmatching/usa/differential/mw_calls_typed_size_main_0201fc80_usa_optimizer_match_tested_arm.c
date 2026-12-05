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

struct Data_func_0201eef0_arg0 {
    u8 padding_0[9084];
    u32 field_237c;
    u8 padding_2380[60];
    u8 field_23bc;
};
struct Data_func_0201ef1c_arg0 {
    u8 padding_0[9084];
    u32 field_237c;
    u8 padding_2380[60];
    u8 field_23bc;
};
struct Data_func_0201ef74_arg0 {
    u8 padding_0[9160];
    u32 field_23c8;
    u32 field_23cc;
};
struct Data_func_0201fc80_arg0_field1a5c {
    u8 padding_0[50];
    u16 field_32;
};
struct Data_func_0201fc80_arg0 {
    u8 padding_0[6748];
    struct Data_func_0201fc80_arg0_field1a5c * field_1a5c;
    u8 padding_1a60[232];
    u16 field_1b48;
    u16 field_1b4a;
    u8 field_1b4c;
};
struct Data_func_0201fc80_arg1 {
    u8 padding_0[2];
    u16 field_2;
    u8 padding_4[4];
    u16 field_8;
    u16 field_a;
};
s32 target_0201f3d4(void *, u16 *);
void target_0201856c(s32);
void target_0201eef0(struct Data_func_0201eef0_arg0 *, s32);
void target_0201ef1c(struct Data_func_0201ef1c_arg0 *, s32);
void target_0201ef74(struct Data_func_0201ef74_arg0 *, s32);

void main_0201fc80_usa_optimizer_match(struct Data_func_0201fc80_arg0 *arg0, struct Data_func_0201fc80_arg1 *arg1) {
    u16 sp0;
    u32 var_ip;
    u16 temp_r0;
    u16 temp_r1;
    u16 var_r4;
    u8 temp_r2;
    u8 var_r5;

    if (arg1->field_2 != 0) {
        target_0201ef74((struct Data_func_0201ef74_arg0 *) arg0, 5);
        target_0201ef1c((struct Data_func_0201ef1c_arg0 *) arg0, 7);
        return;
    }
    sp0 = arg1->field_8;
    temp_r1 = arg1->field_a;
    temp_r0 = arg0->field_1b48;
    if ((u32) temp_r0 > (u32) temp_r1) {
        arg0->field_1b48 = temp_r1;
        arg0->field_1b4a = 1 << (sp0 - 1);
    } else if (temp_r0 == temp_r1) {
        arg0->field_1b4a |= (u16) (1 << (sp0 - 1));
    }
    sp0 += 1;
    if (target_0201f3d4(arg0, &sp0) == 0) {
        if ((u32) sp0 > 0x10U) {
            var_r5 = arg0->field_1b4c;
            var_r4 = 0;
            if (arg0->field_1b4a == 0) {
                target_0201856c(0x2133);
            }
            var_ip = 0;
loop_16:
            if (var_ip < 0x10) {
                if ((u32) var_r5 >= 0x10U) {
                    var_r5 = 0;
                }
                if (arg0->field_1b4a & (1 << var_r5)) {
                    var_r4 = var_r5 + 1;
                } else {
                    var_ip += 1;
                    var_r5 += 1;
                    goto loop_16;
                }
            }
            temp_r2 = var_r5 + 1;
            arg0->field_1b4c = temp_r2;
            if ((u32) temp_r2 >= 0x10U) {
                arg0->field_1b4c = 0;
            }
            arg0->field_1a5c->field_32 = var_r4;
            target_0201eef0((struct Data_func_0201eef0_arg0 *) arg0, 7);
            return;
        }
        target_0201ef1c((struct Data_func_0201ef1c_arg0 *) arg0, 7);
    }
}
