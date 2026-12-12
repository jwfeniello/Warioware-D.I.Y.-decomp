/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetSceneRecordSlots main_020308a0_usa_m2c_consensus_control_sweep_sp2p4_indexed_0_0_do_s
#define ClearBackgroundBuffer target_0202ea58
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

s32 ClearBackgroundBuffer(void *);

void ResetSceneRecordSlots(void *arg0) {
    s32 var_r2;
    void *temp_r0;

    ClearBackgroundBuffer(arg0);
    var_r2 = 0;
    M2C_FIELD(arg0, s8 *, 0xBA71) = 0;
    do {
        *(s8 *)((u8 *)arg0 + 0xf680 + var_r2) = 1;
        ++var_r2;
    } while (var_r2 < 5);
}

