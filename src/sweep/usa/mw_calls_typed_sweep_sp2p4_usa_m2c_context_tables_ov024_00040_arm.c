/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSceneActorPositionIndex ov024_021ef6ec_usa_m2c_context_tables_sweep_sp2p4_array0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

extern M2C_UNK target_021ef8f8;

s16 GetSceneActorPositionIndex(s32 arg0, s32 arg1, s32 arg2) {
    s16 var_r0;

    if (arg1 <= 0) {
        return -1;
    }
    if (arg1 > 4) {
        return -1;
    }
    if (arg1 == 1) {
        if (arg2 == 0) {
            var_r0 = 4;
        } else {
            var_r0 = arg2 + 0x35;
        }
        return var_r0;
    }
    return (s16) (arg2 + *(s16 *)((u8 *)&target_021ef8f8 + (((arg1 - 1) * 2))));
}

