/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetField70 target_020936a8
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


 target_0207fcc4();
 target_02080d94();
 target_02081070();
 target_020810d0();
 target_02093600();
extern M2C_UNK target_020c798c;
extern M2C_UNK target_021d4680;
u32 GetField70();

u32 main_0207fe70_usa_m2c(void) {
    s32 temp_r5;
    u32 temp_r4;

    if ((u32) M2C_FIELD(&target_020c798c, u32 *, 4) >= 0x20U) {
        return -1U;
    }
    temp_r5 = M2C_FIELD(&target_021d4680, s32 *, 4);
    temp_r4 = GetField70(temp_r5);
    target_02093600(temp_r5, M2C_FIELD(&target_020c798c, u32 *, 4));
    return temp_r4;
}

s32 main_02080c20_usa_m2c(u8 arg0) {
    if (arg0 == 3) {
        return 1;
    }
    return 0;
}

void main_0207fe60_usa_m2c(s32 arg0) {
    M2C_FIELD(&target_020c798c, s32 *, 4) = arg0;
}

void main_02081550_usa_m2c(u8 *arg0) {
    s32 var_r2;
    u8 *var_r0;
    u8 temp_r1;

    var_r0 = arg0;
    var_r2 = 8;
loop_1:
    var_r0 -= 1;
    temp_r1 = *var_r0 + 1;
    *var_r0 = temp_r1;
    if (temp_r1 != 0) {
        return;
    }
    var_r2 -= 1;
    if (var_r2 == 0) {
        return;
    }
    goto loop_1;
}

s32 main_0207fe50_usa_m2c(void) {
    return M2C_FIELD(&target_020c798c, s32 *, 4);
}

void main_0208129c_usa_m2c(u8 *arg0, s32 arg1) {
    target_02080d94(arg0, arg1, M2C_FIELD(arg0, void **, 0x81C));
    target_02081070(arg0);
    target_0207fcc4(arg0, 0, 0);
    target_020810d0(arg0);
    M2C_FIELD(arg0, s8 *, 0x455) = 5;
}

