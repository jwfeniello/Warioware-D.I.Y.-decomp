/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ghiRequestToConnection target_02057d10
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 target_02057bc0();
 target_02059e60();
extern s32 ghiRequestToConnection();

s32 main_0205a414_usa_m2c_register(void) {
    s32 temp_r2;
    s32 temp_r0;

    temp_r0 = ghiRequestToConnection();
    if (temp_r0 == 0) {
        return 0;
    }
    if ((s32) M2C_FIELD(temp_r0, s32 *, 0x10) < 9) {
        return 0;
    }
    temp_r2 = M2C_FIELD(temp_r0, s32 *, 0x11C);
    if (temp_r2 >= (s32) M2C_FIELD(temp_r0, s32 *, 0xA8)) {
        return 0;
    }
    return M2C_FIELD(temp_r0, s32 *, 0xA0) + temp_r2;
}

void main_0205a3fc_usa_m2c_register(void) {
    if (ghiRequestToConnection() == 0) {
        return;
    }
    target_02057bc0();
}

s32 main_0205a3dc_usa_m2c_register(void) {
    if (ghiRequestToConnection() == 0) {
        return 0;
    }
    target_02059e60();
    return 1;
}

