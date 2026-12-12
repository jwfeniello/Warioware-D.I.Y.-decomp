/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetAnimationTimer_0200d4b4 main_0200d4b4_usa_flag_updates
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

void ResetAnimationTimer_0200d4b4(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, u8 *, 0x1C) = (u8) (M2C_FIELD(arg0, u8 *, 0x1C) & ~0x20);
    M2C_FIELD(arg0, s16 *, 0x10) = -2;
    M2C_FIELD(arg0, s16 *, 0x18) = 0;
    {M2C_FIELD(arg0, u8 *, 0x1C) &= ~8;M2C_FIELD(arg0, u8 *, 0x1C) = M2C_FIELD(arg0, u8 *, 0x1C) & ~0x10;}
}
