/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetMicrogameRuntime itcm_01ff9ccc_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define SeedMicrogameRandomState target_01ff813c
#define ResetMicrogameObjectState target_01ff90e4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

void SeedMicrogameRandomState(void *, s32);
void ResetMicrogameObjectState(void *);

void ResetMicrogameRuntime(void *arg0, s32 arg1) {
    s32 var_r2;
    s32 var_r7;
    void *temp_r0;

    var_r7 = 0;
    M2C_FIELD(arg0, s8 *, 0x26) = 0;
    M2C_FIELD(arg0, s8 *, 0x27) = 0;
    M2C_FIELD(arg0, s8 *, 0x28) = 0;
    M2C_FIELD(arg0, s8 *, 0x29) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    do {
        ResetMicrogameObjectState((void *) ((var_r7 * 0x2A14) + (s32) (arg0 + 0x50)));
        var_r7 += 1;
    } while (var_r7 < 0xF);
    SeedMicrogameRandomState(arg0 + 0x2779C, arg1);
    var_r2 = 0;
    M2C_FIELD(arg0, s32 *, 0x277C0) = 0;
    do {
        temp_r0 = arg0 + (var_r2 * 4);
        M2C_FIELD(temp_r0, s32 *, 0x277C4) = 0;
        var_r2 += 1;
        M2C_FIELD(temp_r0, s32 *, 0x277E4) = 0;
    } while (var_r2 < 8);
}

