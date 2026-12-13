/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DecrementCounter_02039d1c main_02039d1c_usa_m2c_records_sweep_sp2p4_natural_s
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

struct Data_DecrementCounter_02039d1c_arg0 {
    u8 padding_0[9408];
    u32 field_24c0;
};

s32 DecrementCounter_02039d1c(struct Data_DecrementCounter_02039d1c_arg0 *arg0) {
    u32 temp_r1;

    temp_r1 = arg0->field_24c0;
    if ((s32) temp_r1 > 0) {
        arg0->field_24c0 = temp_r1 - 1;
        return 1;
    }
    return 0;
}

