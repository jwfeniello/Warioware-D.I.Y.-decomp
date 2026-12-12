/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitDivisionResult main_02032284_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;

s32 WaitDivisionResult(void) {
    do {

    } while (*(u16 *)0x040002B0 & 0x8000);
    return *(s32 *)0x040002B4;
}

