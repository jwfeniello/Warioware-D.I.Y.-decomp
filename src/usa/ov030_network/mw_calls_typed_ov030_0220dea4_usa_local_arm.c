/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

u8 ov030_0220dea4_usa_local(void *arg0) {
    u8 temp_ip;
    u8 var_r2;
    u8 var_r3;

    temp_ip = M2C_FIELD(arg0, u8 *, 0xD12);
    var_r3 = 0;
    var_r2 = 0;
    if ((u32) temp_ip > (u32) var_r3) {
loop_1:
        if (((u32) (M2C_FIELD((arg0 + (var_r2 * 4)), u8 *, 0x447) << 0x18) >> 0x1F) == 0) {
            var_r3 = var_r2;
        } else {
            var_r2 += 1;
            if ((u32) var_r2 < (u32) temp_ip) {
                goto loop_1;
            }
        }
    }
    return var_r3;
}

