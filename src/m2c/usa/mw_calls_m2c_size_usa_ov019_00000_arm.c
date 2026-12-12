/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetEditorFlagAndResetCursor ov019_021e02f4_usa_m2c
/* NAMES END */
typedef unsigned int u32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

void SetEditorFlagAndResetCursor(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x2B765) = arg1;
    if (arg1 == 0) {
        M2C_FIELD(arg0, s16 *, 0x5ED00) = -1;
        M2C_FIELD(arg0, s16 *, 0x5ED02) = -1;
    }
}

