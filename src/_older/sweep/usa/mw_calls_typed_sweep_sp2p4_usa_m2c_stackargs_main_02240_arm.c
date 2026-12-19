/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define _UTF8ToUCS2ConversionLengthOnly main_02053c7c_usa_m2c_stackargs_sweep_sp2p4_natural
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

s32 _UTF8ToUCS2ConversionLengthOnly(s8 *arg0) {
    s32 var_r2;
    s8 *var_r0;
    u8 temp_r3;

    var_r0 = arg0;
    var_r2 = 0;
    if (var_r0 == NULL) {
        return 0;
    }
    if (*var_r0 != 0) {
        do {
            temp_r3 = (u8) M2C_FIELD(var_r0, s8 *, 0);
            if (((temp_r3 & 0xE0) == 0xC0) && ((M2C_FIELD(var_r0, u8 *, 1) & 0xC0) == 0x80)) {
                var_r0 += 2;
            } else if (((temp_r3 & 0xF0) == 0xE0) && ((M2C_FIELD(var_r0, u8 *, 1) & 0xC0) == 0x80) && ((M2C_FIELD(var_r0, u8 *, 2) & 0xC0) == 0x80)) {
                var_r0 += 3;
            } else {
                var_r0 += 1;
            }
            var_r2 += 1;
        } while (*var_r0 != 0);
    }
    return var_r2;
}

