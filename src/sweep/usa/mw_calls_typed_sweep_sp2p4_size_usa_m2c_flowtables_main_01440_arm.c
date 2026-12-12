/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CompareGameRecordData main_020308d8_usa_m2c_flowtables_sweep_sp2p4_loop0_s
#define AnyMicrogameObjectHasRule main_02030a98_usa_m2c_flowtables_sweep_sp2p4_loop0_s
#define CountActiveRuleEntries target_0202de40
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define NULL 0

s32 CountActiveRuleEntries();

s32 CompareGameRecordData(u8 *arg0, u8 *arg1) {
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
    while (var_ip < 0x10000) {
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

s32 AnyMicrogameObjectHasRule(s32 arg0) {
    s32 var_r6;

    var_r6 = 0;
    while (var_r6 < 0xF) {
        if (CountActiveRuleEntries((var_r6 * 0x2D0) + (arg0 + 0xBB89)) != 0) {
            return 1;
        }
        var_r6 += 1;
    }
    return 0;
}

