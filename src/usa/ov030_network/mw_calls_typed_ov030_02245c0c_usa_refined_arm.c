/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTPi_memfind target_02248cfc
#define incAscii target_02245bd8
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s8 target_0224f023;
s32 NHTTPi_memfind(s32, s32, s8 *, s32);
s8 incAscii(u8);

s32 ov030_02245c0c_usa_refined(void *arg0, s32 arg1, s32 arg2) {
    s32 var_r11;
    s8 var_r5;
    s8 *var_r6;
    void *temp_r7;

    if (NHTTPi_memfind(arg1, arg2, arg0 + 0x46, 0x12) < 0) {
        return 1;
    }
    var_r6 = &target_0224f023;
    var_r11 = 0x13;
loop_3:
    temp_r7 = arg0 + var_r11;
    var_r5 = M2C_FIELD(temp_r7, s8 *, 0x44);
loop_4:
    var_r5 = incAscii((u8) var_r5);
    M2C_FIELD(temp_r7, s8 *, 0x44) = var_r5;
    if (var_r5 != *var_r6) {
        if (NHTTPi_memfind(arg1, arg2, arg0 + 0x46, 0x12) < 0) {
            return 1;
        }
        goto loop_4;
    }
    var_r11 -= 1;
    var_r6 -= 1;
    if (var_r11 < 2) {
        return 0;
    }
    goto loop_3;
}

