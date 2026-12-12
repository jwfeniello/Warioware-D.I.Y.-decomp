
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

s32 ov030_0224893c_usa_local(s8 *arg0, s32 arg1) {
    s32 temp_r1;
    s32 temp_r3;
    s32 var_r1;
    s32 var_r2;

    if (arg1 == 0x20) {
        M2C_FIELD(arg0, s8 *, 0) = 0x2B;
        return 1;
    }
    if (((arg1 >= 0x30) && (arg1 <= 0x39)) || ((arg1 >= 0x41) && (arg1 <= 0x5A)) || ((arg1 >= 0x61) && (arg1 <= 0x7A))) {
        M2C_FIELD(arg0, s8 *, 0) = (s8) arg1;
        return 1;
    }
    temp_r3 = (arg1 >> 4) & 0xF;
    M2C_FIELD(arg0, s8 *, 0) = 0x25;
    if (temp_r3 < 0xA) {
        var_r2 = temp_r3 + 0x30;
    } else {
        var_r2 = temp_r3 + 0x37;
    }
    temp_r1 = arg1 & 0xF;
    M2C_FIELD(arg0, s8 *, 1) = var_r2;
    if (temp_r1 < 0xA) {
        var_r1 = temp_r1 + 0x30;
    } else {
        var_r1 = temp_r1 + 0x37;
    }
    M2C_FIELD(arg0, s8 *, 2) = var_r1;
    return 3;
}

