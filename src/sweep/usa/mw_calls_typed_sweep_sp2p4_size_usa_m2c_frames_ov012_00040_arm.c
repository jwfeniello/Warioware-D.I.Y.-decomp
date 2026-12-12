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
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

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

