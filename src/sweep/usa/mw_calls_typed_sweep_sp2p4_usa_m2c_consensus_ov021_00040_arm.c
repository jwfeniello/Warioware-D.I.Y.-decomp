/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartSceneSpriteRandomMove ov021_021ece3c_usa_m2c_consensus_sweep_sp2p4_byte
#define _s32_div_f target_020b3f68
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern s32 target_020c0b70;
s32 _s32_div_f(s32, s32);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);

void StartSceneSpriteRandomMove(void *arg0) {
    MoveWidgetToAbsolutePositionAlt(((void *)arg0) + 0x4602C, -0x80, 0x5A, (u16) _s32_div_f(0xB40, target_020c0b70), 4U);
    M2C_FIELD(arg0, s8 *, 0x4619C) = 1;
}

