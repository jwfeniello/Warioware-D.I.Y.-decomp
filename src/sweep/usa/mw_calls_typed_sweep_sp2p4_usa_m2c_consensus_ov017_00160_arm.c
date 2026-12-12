/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitCanvasTextCursor ov017_021f12a8_usa_m2c_consensus_sweep_sp2p4_natural
#define GetSpriteTileNumber target_0200aa84
#define FillBufferRange target_01ff8398
#define CopyTilesWithDefault target_01ff87cc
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
s32 GetSpriteTileNumber(void *);
void FillBufferRange(void *, s32);
void CopyTilesWithDefault(void *, s32, s32);

void InitCanvasTextCursor(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x1DE50) = 0x10;
    M2C_FIELD(arg0, s16 *, 0x1DE52) = 0x10;
    M2C_FIELD(arg0, s32 *, 0x1DE4C) = 0;
    FillBufferRange(arg0 + 0x2574, 0);
    CopyTilesWithDefault(arg0 + 0x2574, 0x28, GetSpriteTileNumber(arg0 + 0xDDD0) << 7);
    M2C_FIELD(arg0, s8 *, 0x1DDEC) = 1;
    M2C_FIELD(arg0, s32 *, 0x1DDF0) = 0x28;
}

