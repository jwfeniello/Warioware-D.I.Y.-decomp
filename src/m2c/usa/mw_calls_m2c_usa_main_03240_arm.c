/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadRecord target_02081cd8
#define MemFill32_0209561c target_0209561c
#define MemCopyAsm target_020956d8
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


 target_0207e3b4();
 target_0208283c();
 target_02082d14();
 target_020831a8();
 target_0208330c();
 target_02083a74();
 MemFill32_0209561c();
 MemCopyAsm();
extern s32 ReadRecord();
extern u8 target_020c7a34;
extern u8 target_020c7b74;
extern u8 target_020c7b75;
extern u8 target_021cf388;
u8 * target_0207e2d4();

s32 main_020825c4_usa_m2c(void *arg0) {
    if (ReadRecord() != 7) {
        return 1;
    }
    if (ReadRecord(arg0) != 6) {
        return 1;
    }
    return 0;
}

void main_02083b2c_usa_m2c(u8 *arg0, u8 *arg1) {
    s32 temp_r0;
    u32 var_r2;

    target_0208330c(arg1, arg0 + 0x14, 8U);
    temp_r0 = ((u32) M2C_FIELD(arg0, u32 *, 0x18) >> 3) & 0x3F;
    if (temp_r0 < 0x38) {
        var_r2 = 0x38 - temp_r0;
    } else {
        var_r2 = 0x78 - temp_r0;
    }
    target_02083a74(arg0, &target_020c7b74, var_r2);
    target_02083a74(arg0, arg1, 8U);
    target_0208330c(arg1, (u32 *) arg0, 0x14U);
}

s32 main_02082980_usa_m2c(void *arg0) {
    s32 temp_r1;
    void *temp_r4;

    temp_r4 = M2C_FIELD(arg0, void **, 0xC);
    if ((M2C_FIELD(temp_r4, s32 *, 0x824) != 0) && (M2C_FIELD(temp_r4, u8 *, 0x456) != 0)) {

    } else {
        target_0208283c(arg0);
    }
    temp_r1 = M2C_FIELD(temp_r4, s32 *, 0x824);
    if ((temp_r1 != 0) && (M2C_FIELD(temp_r4, u8 *, 0x456) != 0)) {
        return M2C_FIELD(temp_r4, s32 *, 0x828) - M2C_FIELD(temp_r4, s32 *, 0x82C);
    }
    if ((temp_r1 == 0) && ((M2C_FIELD(arg0, u8 *, 8) != 4) || (M2C_FIELD(temp_r4, u8 *, 0x455) == 9))) {
        return -1;
    }
    return 0;
}

void main_02083b94_usa_m2c(u8 *arg0, u8 *arg1) {
    target_02083a74(arg0, &target_020c7b75, 0x2CU);
    target_0208330c(arg1, (u32 *) arg0, 0x14U);
}

void main_02083260_usa_m2c(u8 *arg0, u8 *arg1) {
    s32 temp_r0;
    u32 var_r2;

    target_02082d14(arg1, arg0 + 0x10, 8);
    temp_r0 = ((u32) M2C_FIELD(arg0, u32 *, 0x10) >> 3) & 0x3F;
    if (temp_r0 < 0x38) {
        var_r2 = 0x38 - temp_r0;
    } else {
        var_r2 = 0x78 - temp_r0;
    }
    target_020831a8(arg0, &target_020c7a34, var_r2);
    target_020831a8(arg0, arg1, 8U);
    target_02082d14(arg1, arg0, 0x10);
}

void main_02082cf8_usa_m2c(void) {
    MemFill32_0209561c(&target_021cf388, 0, 0x170);
}

s32 main_020819c0_usa_m2c(u8 *arg0, u32 arg1, void *arg2) {
    u32 sp0;
    u32 var_r6;
    u8 *temp_r0;
    u8 *var_r7;

    var_r7 = arg0;
    var_r6 = arg1;
loop_1:
    temp_r0 = target_0207e2d4(&sp0, arg2);
    if (sp0 == 0) {
        return -1;
    }
    if (sp0 > var_r6) {
        sp0 = var_r6;
    }
    MemCopyAsm(temp_r0, var_r7, sp0);
    target_0207e3b4(sp0, arg2);
    var_r6 -= sp0;
    var_r7 = &var_r7[sp0];
    if ((s32) var_r6 <= 0) {
        return 0;
    }
    goto loop_1;
}

