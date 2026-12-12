/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsCanvasPixelDifferentFromColor ov017_021f50a8_usa_m2c_consensus_sweep_sp2p4_byte
#define GetCanvasPixel target_01ff8a38
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s16 target_021a2b78;
extern s32 target_021a2bb4;
extern s32 target_021a2c88;
extern u32 target_021a2c94;
s32 GetCanvasPixel(void *, s32, s32);

s32 IsCanvasPixelDifferentFromColor(void *arg0, s32 arg1, s32 arg2) {
    if (target_021a2bb4 != 0) {
        return 1;
    }
    if (target_021a2c94 == 2) {
        if ((s32) target_021a2b78 >= 2) {
            return 1;
        }
        if ((target_021a2b78 == 0) && (GetCanvasPixel(((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7), arg1, arg2) == 1)) {
            return 0;
        }
        if ((target_021a2b78 == 1) && (GetCanvasPixel(((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7), arg1, arg2) == 0xE)) {
            return 0;
        }
        return 1;
    }
    if (target_021a2b78 != (GetCanvasPixel(((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7), arg1, arg2) - 1)) {
        return 1;
    }
    return 0;
}

