/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopySceneWidgetState main_0203d4b8_usa_packed
/* NAMES END */
typedef unsigned int u32;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

void CopySceneWidgetState(void *arg0, void *arg1) {
    struct PackedBits4_1 { unsigned char : 4; unsigned char value : 1; };
    M2C_FIELD(arg0, u8 *, 0x170) = (u8) M2C_FIELD(arg1, u8 *, 0x170);
    M2C_FIELD(arg0, u8 *, 0x171) = (u8) M2C_FIELD(arg1, u8 *, 0x171);
    M2C_FIELD(arg0, u8 *, 0x172) = (u8) ((M2C_FIELD(arg0, u8 *, 0x172) & ~0x10) | ((u32) ((((struct PackedBits4_1 *)&(M2C_FIELD(arg1, u8 *, 0x172)))->value) << 0x1F) >> 0x1B));
    M2C_FIELD(arg0, s16 *, 0xC8) = (s16) M2C_FIELD(arg1, s16 *, 0xC8);
}

