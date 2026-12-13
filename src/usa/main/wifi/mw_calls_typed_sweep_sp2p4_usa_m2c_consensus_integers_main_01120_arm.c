/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateStateBusyFlag main_020262cc_usa_m2c_consensus_integers_sweep_sp2p4_boolean
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

void UpdateStateBusyFlag(void *arg0) {
    s8 var_r1;

    var_r1 = !((M2C_FIELD(arg0, u8 *, 0xF60) == 0) && (M2C_FIELD(arg0, s32 *, 0xF20) == 3));
    M2C_FIELD(arg0, s8 *, 0xF63) = var_r1;
}

