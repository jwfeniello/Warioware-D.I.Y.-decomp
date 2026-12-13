/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearChannelPendingFlags main_0201eab0_usa_m2c_records_sweep_sp2p4_natural_s
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

struct Data_ClearChannelPendingFlags_arg0 {
    u8 padding_0[9155];
    u8 field_23c3;
    u8 field_23c4;
    u8 field_23c5;
    u8 field_23c6;
};

void ClearChannelPendingFlags(struct Data_ClearChannelPendingFlags_arg0 *arg0, s32 arg1) {
    if (arg1 != 0) {
        arg0->field_23c5 = 1;
        arg0->field_23c6 = 1;
    }
    if ((arg0->field_23c5 != 0) && (arg0->field_23c3 != 0)) {
        arg0->field_23c3 = 0;
    }
    arg0->field_23c5 = 0;
    if ((arg0->field_23c6 != 0) && (arg0->field_23c4 != 0)) {
        arg0->field_23c4 = 0;
    }
    arg0->field_23c6 = 0;
}

