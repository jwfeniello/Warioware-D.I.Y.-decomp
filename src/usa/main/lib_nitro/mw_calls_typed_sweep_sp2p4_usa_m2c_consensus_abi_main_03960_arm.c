/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountIrqListEntries main_02096898_usa_m2c_consensus_abi_sweep_sp2p4_natural
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;
#define NULL 0

extern M2C_UNK *target_021d4a20;
s32 DisableIrq(void);
s32 SetIrqDisableBit(s32);

s32 CountIrqListEntries(void) {
    M2C_UNK *var_r1;
    s32 temp_r0;
    s32 var_r4;

    temp_r0 = DisableIrq();
    var_r4 = 0;
    var_r1 = target_021d4a20;
    if (var_r1 != NULL) {
        do {
            var_r1 = *var_r1;
            var_r4 += 1;
        } while (var_r1 != NULL);
    }
    SetIrqDisableBit(temp_r0);
    return var_r4;
}

