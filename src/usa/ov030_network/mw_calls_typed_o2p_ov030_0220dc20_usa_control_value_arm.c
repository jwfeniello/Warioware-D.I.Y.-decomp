/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemCopyAsm target_020956d8
#define str_Wayport2FREESPOTNINTENDOWFC target_0224bc24
#define str_NINTENDOWFC target_0224bc34
#define str_NWCUSBAP_0224f1c0 target_0224f1c0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK MemCopyAsm();
extern M2C_UNK str_Wayport2FREESPOTNINTENDOWFC;
extern M2C_UNK str_NINTENDOWFC;
extern M2C_UNK str_NWCUSBAP_0224f1c0;
void * target_0220dd0c();

s32 ov030_0220dc20_usa_control_value(void *arg0) {
    u32 temp_r0;
    u32 temp_r0_3;
    void *var_r6;
    s32 var_r4;
    s32 var_r5;
    u32 temp_r0_2;

    var_r6 = arg0;
    var_r5 = var_r6 + 0x300;
    var_r4 = target_0220dd0c();
    var_r5 += (s32) var_r4 * 0x24;
    temp_r0 = (u32) (M2C_FIELD(var_r6, u8 *, 0xD0C) << 0x1C) >> 0x1C;
    if ((temp_r0 != 0) && (temp_r0 != 4)) {

    } else {
        MemCopyAsm(&str_NWCUSBAP_0224f1c0, var_r5 + 4, 8);
        M2C_FIELD(var_r5, s8 *, 3) = 8;
        M2C_FIELD(var_r5, s8 *, 1) = 6;
        var_r4 = (u8) (var_r4 + 1);
        var_r5 += 0x24;
    }
    temp_r0_2 = (u32) (M2C_FIELD(var_r6, u8 *, 0xD0C) << 0x1C) >> 0x1C;
    if ((temp_r0_2 != 0) && (temp_r0_2 != 7)) {

    } else {
        MemCopyAsm(&str_Wayport2FREESPOTNINTENDOWFC, var_r5 + 4, 8);
        M2C_FIELD(var_r5, s8 *, 3) = 8;
        M2C_FIELD(var_r5, s8 *, 1) = 9;
        var_r4 = (u8) (var_r4 + 1);
        var_r5 += 0x24;
    }
    temp_r0_3 = (u32) (M2C_FIELD(var_r6, u8 *, 0xD0C) << 0x1C) >> 0x1C;
    if ((temp_r0_3 != 0) && (temp_r0_3 != 8)) {

    } else {
        MemCopyAsm(&str_NINTENDOWFC, var_r5 + 4, 0xB);
        M2C_FIELD(var_r5, s8 *, 3) = 0xB;
        M2C_FIELD(var_r5, s8 *, 1) = 0xA;
        var_r4 = (u8) (var_r4 + 1);
    }
    return (s32)var_r4;
}
