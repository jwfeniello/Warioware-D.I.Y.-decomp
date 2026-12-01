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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 target_02002878();
 target_0201988c();
 target_0201d68c();
 target_0201d6b0();
 target_0201d6b4();
 target_0201db08();
extern M2C_UNK target_020c09d8;

s32 main_0201c684_usa_m2c_sweep_sp2p4_volatile(void *arg0, s32 arg1, s32 arg2) {
    s32 var_r0;
    s32 var_r1;
    s32 var_r2;

    var_r1 = arg1;
    var_r2 = arg2;
    if (VOL_FIELD(arg0, u8 *, 4) == 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        var_r2 |= 1;
    } else {
        var_r1 = 1;
    }
    return var_r1 & ~var_r2;
}

void * main_0201d6b4_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    target_0201d6b0(((void *)arg0) + 0xE4);
    return arg0;
}

M2C_UNK ** main_0201d6cc_usa_m2c_sweep_sp2p4_byte(M2C_UNK **arg0) {
    *arg0 = &target_020c09d8;
    target_0201db08();
    target_0201d6b4(((void *)arg0) + 0x1B50);
    target_0201d68c(((void *)arg0) + 0x19FC);
    target_0201988c(((void *)arg0) + 0x38);
    return arg0;
}

M2C_UNK ** main_0201d70c_usa_m2c_sweep_sp2p4_byte(M2C_UNK **arg0) {
    *arg0 = &target_020c09d8;
    target_0201db08();
    target_0201d6b4(((void *)arg0) + 0x1B50);
    target_0201d68c(((void *)arg0) + 0x19FC);
    target_0201988c(((void *)arg0) + 0x38);
    target_02002878(arg0);
    return arg0;
}

