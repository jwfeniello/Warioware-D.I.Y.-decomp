/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCommandText ov012_021e74ec_usa_m2c_sweep_dsi12_natural
#define ClearTextFieldTerminator target_020315e4
#define QueueCanvasToVram target_01ff87cc
#define DrawSpriteText_0203779c target_0203779c
#define DrawRemappedSpriteText target_02039bd8
#define GetSpriteTileNumber target_0200aa84
#define gFont target_021a0a38
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_maker.h"

 QueueCanvasToVram();
 DrawSpriteText_0203779c();
 DrawRemappedSpriteText();
extern s32 MAKER_GAME_SYMBOL;
s32 GetSpriteTileNumber();
u8 * ClearTextFieldTerminator();

/* Draws the game's command text (ClearTextFieldTerminator returns it) on
 * the assembly tab's command item with the system font, and into
 * commandImage with the scene's font, which goes to the command sprite's
 * tiles in sub OBJ VRAM. */
void DrawCommandText(MicrogameMaker *scene) {
    DrawSpriteText_0203779c(&scene->assemblyItems[ASSEMBLY_COMMAND], ClearTextFieldTerminator(MAKER_GAME_SYMBOL), &gFont, 0x12, 2, 3);
    DrawRemappedSpriteText(&scene->commandSprite, scene->font, ClearTextFieldTerminator(MAKER_GAME_SYMBOL), &scene->commandImage, 1, 1);
    QueueCanvasToVram(&scene->commandImage, GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ, GetSpriteTileNumber(scene->commandSprite.image) << 7);
}
