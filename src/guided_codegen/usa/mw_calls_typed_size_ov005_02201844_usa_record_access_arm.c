/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSpriteFlags ov005_02201844_usa_record_access
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

void SetSpriteFlags(void *arg0, s32 arg1) {
M2C_FIELD(arg1, u8 *, 0x20) &= ~0x20;
    M2C_FIELD(arg1, u8 *, 0x20) |= 0x80;
}
