/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartSceneSpriteRandomMove ov021_021ece3c_usa_m2c_consensus_sweep_sp2p4_byte
#define gPlayTempo target_020c0b70
#define _s32_div_f target_020b3f68
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 gPlayTempo;
s32 _s32_div_f(s32, s32);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);

void StartSceneSpriteRandomMove(void *arg0) {
    MoveWidgetToAbsolutePositionAlt(((void *)arg0) + 0x4602C, -0x80, 0x5A, (u16) _s32_div_f(0xB40, gPlayTempo), 4U);
    M2C_FIELD(arg0, s8 *, 0x4619C) = 1;
}

