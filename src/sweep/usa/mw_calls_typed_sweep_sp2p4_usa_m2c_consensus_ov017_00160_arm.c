/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitCanvasTextCursor ov017_021f12a8_usa_m2c_consensus_sweep_sp2p4_natural
#define GetSpriteTileNumber target_0200aa84
#define FillBufferRange target_01ff8398
#define CopyTilesWithDefault target_01ff87cc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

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

