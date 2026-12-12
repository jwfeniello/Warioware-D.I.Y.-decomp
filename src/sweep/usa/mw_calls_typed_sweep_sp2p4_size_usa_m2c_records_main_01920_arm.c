/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ComputeMessageScrollPosition main_02045c58_usa_m2c_records_sweep_sp2p4_natural_s
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

struct Data_ComputeMessageScrollPosition_arg0 {
    u8 padding_0[5106];
    u8 field_13f2;
    u8 padding_13f3[2];
    u8 field_13f5;
    u8 padding_13f6[4];
    s16 field_13fa;
    u16 field_13fc;
};

void ComputeMessageScrollPosition(struct Data_ComputeMessageScrollPosition_arg0 *arg0) {
    arg0->field_13fa = 2;
    if (arg0->field_13f5 != 0) {
        arg0->field_13fa += (0x18 - arg0->field_13f2) * 8;
    }
    arg0->field_13fc = (u16) arg0->field_13fa;
}

