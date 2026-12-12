/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetPanelSpriteYPositions ov024_021ef77c_usa_refined
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

void SetPanelSpriteYPositions(void *arg0, u16 arg1) {
    s16 temp_r3;
    s16 temp_r3_2;

    M2C_FIELD(arg0, s16 *, 0x438FC) = 0x30;
    temp_r3 = arg1;
    M2C_FIELD(arg0, s16 *, 0x438FE) = temp_r3;
    M2C_FIELD(arg0, s16 *, 0x43A6C) = 0xD0;
    M2C_FIELD(arg0, s16 *, 0x43A6E) = temp_r3;
    M2C_FIELD(arg0, s16 *, 0x43BDC) = 0x30;
    temp_r3_2 = arg1 - 0x100;
    M2C_FIELD(arg0, s16 *, 0x43BDE) = temp_r3_2;
    M2C_FIELD(arg0, s16 *, 0x43D4C) = 0xD0;
    M2C_FIELD(arg0, s16 *, 0x43D4E) = temp_r3_2;
}

