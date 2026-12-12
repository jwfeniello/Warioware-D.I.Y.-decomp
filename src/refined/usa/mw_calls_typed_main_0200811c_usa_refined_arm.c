/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTiledPixelAddress_0200811c main_0200811c_usa_refined
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

s32 GetTiledPixelAddress_0200811c(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    return arg0 + ((((arg2 >> 3) << 5) * arg3) + (((s32) (arg1 & 7) >> 1) + ((arg1 >> 3) << 5)) + ((u32) (arg2 << 0x1D) >> 0x1B));
}

