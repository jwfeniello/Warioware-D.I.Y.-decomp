/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

u32 target_02050664();

void main_020722a8_usa_m2c_sweep_sp2p4_natural_s(s32 arg0) {
    s32 var_r4;
    u32 temp_r0;
    void *temp_r3;

    var_r4 = 0;
    temp_r0 = target_02050664();
    do {
        temp_r3 = arg0 + (var_r4 * 0x10);
        if ((M2C_FIELD(temp_r3, s32 *, 0x118) != 0) && ((u32) (temp_r0 - M2C_FIELD(temp_r3, s32 *, 0x120)) > 0xFA0U)) {
            M2C_FIELD(temp_r3, s32 *, 0x118) = 0;
        }
        var_r4 += 1;
    } while (var_r4 < 0xC8);
}

