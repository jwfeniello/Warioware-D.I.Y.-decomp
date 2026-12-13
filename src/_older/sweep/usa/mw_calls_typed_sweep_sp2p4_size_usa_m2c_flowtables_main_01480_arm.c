/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsMicrogameObjectNameTaken main_0203187c_usa_m2c_flowtables_sweep_sp2p4_loop0_s
#define IsObjectAnimationNameTaken main_020318e8_usa_m2c_flowtables_sweep_sp2p4_loop0_s
#define strcmp target_020ab570
#define IsObjectSlotUsed target_02030964
#define HasObjectAnimationFrames target_0203099c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

s32 IsObjectSlotUsed();
s32 HasObjectAnimationFrames();
s32 strcmp();

s32 IsMicrogameObjectNameTaken(s32 arg0, M2C_UNK arg1, s32 arg2) {
    s32 var_r6;

    var_r6 = 0;
    while (var_r6 < 0xF) {
        if ((var_r6 != arg2) && (IsObjectSlotUsed(arg0, var_r6) != 0) && (strcmp((var_r6 * 0x88) + (arg0 + 0xB106), arg1) == 0)) {
            return 1;
        }
        var_r6 += 1;
    }
    return 0;
}

s32 IsObjectAnimationNameTaken(s32 arg0, M2C_UNK arg1, s32 arg2, s32 arg3) {
    s32 var_r7;

    var_r7 = 0;
    while (var_r7 < 4) {
        if ((var_r7 != arg3) && (HasObjectAnimationFrames(arg0, arg2, var_r7) != 0) && (strcmp((var_r7 * 0x1C) + ((arg2 * 0x88) + (arg0 + 0xB11F)), arg1) == 0)) {
            return 1;
        }
        var_r7 += 1;
    }
    return 0;
}

