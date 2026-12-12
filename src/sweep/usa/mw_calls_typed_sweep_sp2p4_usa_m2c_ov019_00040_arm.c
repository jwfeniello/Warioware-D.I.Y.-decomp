/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearFlagAndResetControl ov019_021e7d88_usa_m2c_sweep_sp2p4_byte
#define CloseControlIfOpen target_0200e4a4
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 CloseControlIfOpen();

void ClearFlagAndResetControl(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
    CloseControlIfOpen(((void *)arg0) + 0x3D78);
}

