/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountActiveChannelSlots main_020199c0_usa_m2c_register
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

u32 CountActiveChannelSlots(s32 arg0) {
    u32 var_r3;
    u32 var_ip;

    var_r3 = 0;
    var_ip = 0;
    do {
        if ((var_ip < 0x10U) && (M2C_FIELD(((var_ip * 0xC) + arg0), u8 *, 0x1520) != 0)) {
            var_r3 += 1;
        }
        var_ip += 1;
    } while (var_ip < 0x10U);
    return var_r3;
}

