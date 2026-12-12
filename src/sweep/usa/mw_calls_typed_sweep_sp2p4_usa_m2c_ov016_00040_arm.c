/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetFlagAndHideControl ov016_021e2948_usa_m2c_sweep_sp2p4_byte
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 SetControlVisibility();

void SetFlagAndHideControl(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xC6DC) = 1;
    SetControlVisibility(((void *)arg0) + 0x9120, 0);
}

