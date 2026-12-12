/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawEditorTextFieldSprites ov012_021e74ec_usa_m2c_sweep_dsi12_natural
#define ClearTextFieldTerminator target_020315e4
#define QueueCanvasToVram target_01ff87cc
#define DrawSpriteText_0203779c target_0203779c
#define DrawRemappedSpriteText target_02039bd8
#define gFont target_021a0a38
#define GetSpriteTileNumber target_0200aa84
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

 QueueCanvasToVram();
 DrawSpriteText_0203779c();
 DrawRemappedSpriteText();
extern M2C_UNK gFont;
extern s32 target_021cb850;
s32 GetSpriteTileNumber();
u8 * ClearTextFieldTerminator();

void DrawEditorTextFieldSprites(s32 arg0) {
    DrawSpriteText_0203779c(arg0 + 0x17AE4, ClearTextFieldTerminator(target_021cb850), &gFont, 0x12, 2, 3);
    DrawRemappedSpriteText(arg0 + 0x1DBB4, arg0 + 0x29EA4, ClearTextFieldTerminator(target_021cb850), arg0 + 0x2668, 1, 1);
    QueueCanvasToVram(arg0 + 0x2668, 0x28, GetSpriteTileNumber(arg0 + 0x1DC7C) << 7);
}

