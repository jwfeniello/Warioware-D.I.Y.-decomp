/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCommandText ov012_021e74ec_usa_m2c_sweep_dsi12_natural
#define GetGameCommand target_020315e4
#define QueueCanvasToVram target_01ff87cc
#define DrawSpriteText_0203779c target_0203779c
#define DrawRemappedSpriteText target_02039bd8
#define GetSpriteTileNumber target_0200aa84
#define gFont target_021a0a38
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

s32 QueueCanvasToVram();
s32 DrawSpriteText_0203779c();
s32 DrawRemappedSpriteText();
extern s32 MAKER_GAME_SYMBOL;
s32 GetSpriteTileNumber();
u8 * GetGameCommand();

/* Draws the game's command text (GetGameCommand returns it) on
 * the assembly tab's command item with the system font, and into
 * commandImage with the scene's font, which goes to the command sprite's
 * tiles in sub OBJ VRAM. */
void DrawCommandText(MicrogameMaker *scene) {
    DrawSpriteText_0203779c(&scene->assemblyItems[ASSEMBLY_COMMAND], GetGameCommand(MAKER_GAME_SYMBOL), &gFont, 0x12, 2, 3);
    DrawRemappedSpriteText(&scene->commandSprite, scene->font, GetGameCommand(MAKER_GAME_SYMBOL), &scene->commandImage, 1, 1);
    QueueCanvasToVram(&scene->commandImage, GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ, GetSpriteTileNumber(scene->commandSprite.image) << 7);
}
