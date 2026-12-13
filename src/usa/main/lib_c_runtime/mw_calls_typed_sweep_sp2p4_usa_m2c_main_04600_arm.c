/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SkipExceptionRecordHeader main_020b6788_usa_m2c_sweep_sp2p4_byte
#define DecodeUnsignedNumber target_020b4a08
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

 DecodeUnsignedNumber();

void SkipExceptionRecordHeader(u8 *arg0) {
    s32 sp0;
    u8 temp_r4;
    void *temp_r0;

    temp_r4 = *arg0;
    temp_r0 = DecodeUnsignedNumber(((void *)arg0) + 2, &sp0);
    if (!(temp_r4 & 0x40)) {
        return;
    }
    DecodeUnsignedNumber(temp_r0, &sp0);
}

