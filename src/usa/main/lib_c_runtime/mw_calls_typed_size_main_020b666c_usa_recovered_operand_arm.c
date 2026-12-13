/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreUnwindRegisters main_020b666c_usa_recovered_operand
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

s32 RestoreUnwindRegisters(void *arg0) {
    s32 temp_ip;
    s32 *var_lr;
    s32 var_r4;
    s32 var_r2;

    temp_ip = M2C_FIELD(arg0, s32 *, 0x60);
    var_r4 = 0xF;
    if (M2C_FIELD(arg0, u8 *, 0x6A) != 0) {
        var_r2 = 0x10;
    } else {
        var_r2 = 0;
    }
    var_lr = (M2C_FIELD(arg0, s32 *, 0x18) + temp_ip) - var_r2;
    do {
        if (M2C_FIELD(arg0, u16 *, 0x68) & (1 << var_r4)) {
            --var_lr;
            M2C_FIELD((arg0 + (var_r4 * 4)), s32 *, 0x1C) = (s32) *var_lr;
        }
        var_r4 -= 1;
    } while (var_r4 >= 0);
    M2C_FIELD(arg0, s32 *, 0x14) = (s32) (M2C_FIELD(arg0, s32 *, 0x18) + temp_ip);
    return M2C_FIELD(arg0, s32 *, 0x54);
}
