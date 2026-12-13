/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetMessageScrollState main_02045c94_usa_m2c_consensus_abi_sweep_sp2p4_byte
#define CountMessageLines target_020430ec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

s32 CountMessageLines(u8 *);

void * ResetMessageScrollState(void *arg0) {
    s32 var_r0;
    u8 *temp_r0;

    M2C_FIELD(arg0, s16 *, 0x13FE) = 0;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x1394) + M2C_FIELD(arg0, s32 *, 0x13E4);
    if (temp_r0 == NULL) {
        return temp_r0;
    }
    var_r0 = CountMessageLines(temp_r0);
    if (var_r0 == 1) {
        var_r0 = (s32) (((void *)arg0) + 0x1300);
        M2C_FIELD(var_r0, s16 *, 0xFE) = 5;
    }
    return (void *) var_r0;
}

