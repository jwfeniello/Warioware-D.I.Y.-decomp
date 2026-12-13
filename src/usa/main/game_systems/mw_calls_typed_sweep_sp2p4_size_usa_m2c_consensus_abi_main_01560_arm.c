/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetMicrogameObjectTimers main_02033850_usa_m2c_consensus_abi_sweep_sp2p4_natural_s
#define gScreens target_020c94f4
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern M2C_UNK gScreens;
void SetControlVisibility(void *, s32);

void ResetMicrogameObjectTimers(s32 arg0) {
    s32 temp_r3;
    s32 var_ip;
    void *temp_r0;

    var_ip = 0;
    M2C_FIELD(&gScreens, s32 *, 0xCC) = 0;
    do {
        temp_r3 = (var_ip * 0x118) + arg0;
        var_ip += 1;
        M2C_FIELD(temp_r3, s16 *, 0x50) = 0;
    } while (var_ip < 0xF);
    temp_r0 = M2C_FIELD(arg0, void **, 0x10E0);
    if (temp_r0 == NULL) {
        return;
    }
    SetControlVisibility(temp_r0, 0);
}

