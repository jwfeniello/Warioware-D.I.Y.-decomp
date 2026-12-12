/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRemappedSpriteTextTiles ov012_021e4084_usa_m2c_sweep_sp2p4_frame_24_s
#define CopyTilesWithDefault target_01ff87cc
#define DrawRemappedSpriteText target_02039bd8
#define WriteEditedText_0203b3d0 target_0203b3d0
#define GetSpriteTileNumber target_0200aa84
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
M2C_UNK CopyTilesWithDefault();
M2C_UNK DrawRemappedSpriteText();
M2C_UNK WriteEditedText_0203b3d0();
s32 GetSpriteTileNumber();

void DrawRemappedSpriteTextTiles(void *arg0) {
    struct {
        M2C_UNK sp8;
        u8 pad_c[24];
    } frame;


    if (M2C_FIELD(arg0, s16 *, 0x296A) == 2) {
        WriteEditedText_0203b3d0(arg0 + 0x1E854, &frame.sp8);
        DrawRemappedSpriteText(arg0 + 0x1DBB4, arg0 + 0x29EA4, &frame.sp8, arg0 + 0x2668, 1, 1);
        CopyTilesWithDefault(arg0 + 0x2668, 0x28, GetSpriteTileNumber(arg0 + 0x1DC7C) << 7);
    }
}

