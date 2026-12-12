/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CompareRecordDataSmall main_02032054_usa_m2c_flowtables_sweep_sp2p4_loop0_s
#define CompareRecordDataMedium main_020321e8_usa_m2c_flowtables_sweep_sp2p4_loop0_s
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define NULL 0

s32 CompareRecordDataSmall(u8 *arg0, u8 *arg1) {
    s32 var_ip;
    u8 *var_r0;
    u8 *var_r1;
    u8 temp_r2;
    u8 temp_r3;

    var_r0 = arg0;
    var_r1 = arg1;
    if (var_r1 == NULL) {
        return 0;
    }
    var_ip = 0;
    while (var_ip < 0x2000) {
        temp_r3 = *var_r1;
        var_r1 += 1;
        temp_r2 = *var_r0;
        var_r0 += 1;
        if (temp_r3 != temp_r2) {
            return 0;
        }
        var_ip += 1;
    }
    return 1;
}

s32 CompareRecordDataMedium(u8 *arg0, u8 *arg1) {
    s32 var_ip;
    u8 *var_r0;
    u8 *var_r1;
    u8 temp_r2;
    u8 temp_r3;

    var_r0 = arg0;
    var_r1 = arg1;
    if (var_r1 == NULL) {
        return 0;
    }
    var_ip = 0;
    while (var_ip < 0x3800) {
        temp_r3 = *var_r1;
        var_r1 += 1;
        temp_r2 = *var_r0;
        var_r0 += 1;
        if (temp_r3 != temp_r2) {
            return 0;
        }
        var_ip += 1;
    }
    return 1;
}

