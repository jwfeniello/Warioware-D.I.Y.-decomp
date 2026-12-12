/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTilePixelAddress main_020080c8_usa_m2c_consensus_sweep_sp2p4_natural
#define GetTiledPixelAddress_0200811c target_0200811c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

s32 GetTiledPixelAddress_0200811c(s32, s32, s32, s32);

s32 GetTilePixelAddress(void *arg0, s32 arg1, s32 arg2) {
    if (M2C_FIELD(arg0, u16 *, 0x14) == 0) {
        return GetTiledPixelAddress_0200811c(M2C_FIELD(arg0, s32 *, 4), arg1, arg2, M2C_FIELD(arg0, s32 *, 0xC));
    }
    return M2C_FIELD(arg0, s32 *, 4) + ((((arg2 >> 3) << 6) * M2C_FIELD(arg0, s32 *, 0xC)) + ((arg1 & 7) + ((arg1 >> 3) << 6)) + ((u32) (arg2 << 0x1D) >> 0x1A));
}

