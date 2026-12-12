/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawEditorTextFieldSprites ov012_021e74ec_usa_m2c_sweep_dsi12_natural
#define ClearTextFieldTerminator target_020315e4
#define CopyTilesWithDefault target_01ff87cc
#define DrawSpriteText_0203779c target_0203779c
#define DrawRemappedSpriteText target_02039bd8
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 CopyTilesWithDefault();
 DrawSpriteText_0203779c();
 DrawRemappedSpriteText();
extern M2C_UNK target_021a0a38;
extern s32 target_021cb850;
s32 GetSpriteTileNumber();
u8 * ClearTextFieldTerminator();

void DrawEditorTextFieldSprites(s32 arg0) {
    DrawSpriteText_0203779c(arg0 + 0x17AE4, ClearTextFieldTerminator(target_021cb850), &target_021a0a38, 0x12, 2, 3);
    DrawRemappedSpriteText(arg0 + 0x1DBB4, arg0 + 0x29EA4, ClearTextFieldTerminator(target_021cb850), arg0 + 0x2668, 1, 1);
    CopyTilesWithDefault(arg0 + 0x2668, 0x28, GetSpriteTileNumber(arg0 + 0x1DC7C) << 7);
}

