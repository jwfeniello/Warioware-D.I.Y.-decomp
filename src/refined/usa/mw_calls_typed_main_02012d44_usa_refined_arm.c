/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetCanvasPixelAddress main_02012d44_usa_refined
#define GetTiledPixelAddress target_02012d9c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

s32 GetTiledPixelAddress();

s32 GetCanvasPixelAddress(void *arg0, s32 arg1, s32 arg2) {
    if (M2C_FIELD(arg0, u16 *, 0x14) == 0) {
        return M2C_FIELD(arg0, s32 *, 4) + ((((arg2 >> 3) << 5) * M2C_FIELD(arg0, s32 *, 0xC)) + (((s32) (arg1 & 7) >> 1) + ((arg1 >> 3) << 5)) + ((u32) (arg2 << 0x1D) >> 0x1B));
    }
    return GetTiledPixelAddress(M2C_FIELD(arg0, s32 *, 4), arg1, arg2, M2C_FIELD(arg0, s32 *, 0xC));
}

