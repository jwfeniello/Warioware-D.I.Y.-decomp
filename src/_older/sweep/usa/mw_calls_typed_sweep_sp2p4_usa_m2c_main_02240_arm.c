/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsUdpMsgHandlerCompare2 main_02053ddc_usa_m2c_sweep_sp2p4_byte
#define memcmp target_020a8d1c
/* NAMES END */
typedef unsigned int u32;

 memcmp();

void gsUdpMsgHandlerCompare2(void *arg0, void *arg1) {
    memcmp(((void *)arg0) + 0x10, ((void *)arg1) + 0x10, 0x10);
}

