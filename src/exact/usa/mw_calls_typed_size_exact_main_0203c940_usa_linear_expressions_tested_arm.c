/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTextEditorCursorOrigin main_0203c940_usa_linear_expressions_v0
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

void SetTextEditorCursorOrigin(void * arg0) {
    if (M2C_FIELD(arg0, u32 *, 0xb4d0) == 0) {
        M2C_FIELD(arg0, u16 *, 0x7714) = 0x15;
        M2C_FIELD(arg0, u16 *, 0x7716) = 0x96;
    } else {
        M2C_FIELD(arg0, u16 *, 0x7714) = 0x28;
        M2C_FIELD(arg0, u16 *, 0x7716) = 0x6c;
    }
}