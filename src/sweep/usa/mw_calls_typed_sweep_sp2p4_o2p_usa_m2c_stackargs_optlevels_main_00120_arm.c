/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SendCardCommandWaitIdle main_02002c48_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define WriteCardCommand target_02002c8c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

s32 WriteCardCommand(u8, u8);

s32 SendCardCommandWaitIdle(u8 arg0, s32 arg1) {
    if (WriteCardCommand(arg0, 0U) == 0) {
        return 0;
    }
    *(s32 *)0x040001A4 = arg1 | 0xA0800000;
    do {

    } while (*(s32 *)0x040001A4 & 0x80000000);
    return 1;
}

