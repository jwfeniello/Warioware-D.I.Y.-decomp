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


 target_02088058();
 target_0208806c();
 target_020881dc();
 target_0208861c();
 target_020889ac();
 target_020954f0();

void main_02088a1c_usa_m2c(M2C_UNK arg0, s32 arg1) {
    target_020954f0(arg0, arg1 + 0x07000400);
}

void main_02088218_usa_m2c(void) {
    target_020881dc();
}

void main_02088a0c_usa_m2c(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x1C) = arg1;
    target_020889ac();
}

void main_020883ac_usa_m2c(s32 arg0) {
    target_0208861c(arg0 + 8);
}

s32 main_02088374_usa_m2c(void *arg0, u32 arg1) {
    if ((u32) M2C_FIELD(arg0, u16 *, 0) > arg1) {
        return M2C_FIELD(arg0, s32 *, 4) + (arg1 * 0x10);
    }
    return 0;
}

void main_02088110_usa_m2c(M2C_UNK arg0, s32 arg1) {
    if (arg1 & 1) {
        target_02088058();
    }
    if (!(arg1 & 2)) {
        return;
    }
    target_0208806c(arg0);
}

void main_02088a30_usa_m2c(M2C_UNK arg0, s32 arg1) {
    target_020954f0(arg0, arg1 + 0x07000000);
}

u16 main_0208911c_usa_m2c(void *arg0) {
    s32 var_r2;
    u16 temp_ip;
    u16 temp_r3;

    temp_ip = M2C_FIELD(arg0, u16 *, 6);
    temp_r3 = M2C_FIELD(arg0, u16 *, 8);
    var_r2 = 0;
    if (((s32) temp_r3 <= (s32) (temp_ip + 1)) && ((u32) M2C_FIELD(arg0, u16 *, 4) <= (u32) temp_ip)) {
        var_r2 = 1;
    }
    if (var_r2 == 0) {
        return 0U;
    }
    return (u16) ((temp_ip - temp_r3) + 1);
}

u16 main_02089160_usa_m2c(void *arg0) {
    s32 var_r2;
    u16 temp_ip;
    u16 temp_r3;

    temp_ip = M2C_FIELD(arg0, u16 *, 0xC);
    temp_r3 = M2C_FIELD(arg0, u16 *, 0xE);
    var_r2 = 0;
    if (((s32) temp_r3 <= (s32) (temp_ip + 1)) && ((u32) M2C_FIELD(arg0, u16 *, 0xA) <= (u32) temp_ip)) {
        var_r2 = 1;
    }
    if (var_r2 == 0) {
        return 0U;
    }
    return (u16) ((temp_ip - temp_r3) + 1);
}

