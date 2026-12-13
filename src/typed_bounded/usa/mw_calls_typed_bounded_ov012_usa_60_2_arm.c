/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMakerGameTitle ov012_021e7594_usa_typed_bounded
#define gSaveManagerHigh target_021cad24
#define DrawSpriteText_0203779c target_0203779c
#define gFont target_021a0a38
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

extern u8 gSaveManagerHigh[];
extern void DrawSpriteText_0203779c();

/* Draws the game's title (CreationHeader + MAKER_TITLE_TEXT, ended with a
 * 0 at MAKER_TITLE_END first) on the info tab's title item, in gFont. */
void DrawMakerGameTitle(MicrogameMaker *scene)
{
  int game;

  game = (*(u32 *)(gSaveManagerHigh + MAKER_GAME_OFFSET));
  *(u8 *)((*(u32 *)(gSaveManagerHigh + MAKER_GAME_OFFSET)) + MAKER_TITLE_END) = 0;
  DrawSpriteText_0203779c(&scene->infoWidgets[INFO_TITLE], (char *)(game + MAKER_TITLE_TEXT), gFont, 18, 2, 3);
}
