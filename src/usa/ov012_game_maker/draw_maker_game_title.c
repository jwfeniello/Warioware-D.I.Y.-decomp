typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
#include "wwdiy/decls/main_game_systems.h"

extern u8 gSaveManagerHigh[];

/* Draws the game's title (CreationHeader + MAKER_TITLE_TEXT, ended with a
 * 0 at MAKER_TITLE_END first) on the info tab's title item, in gFont. */
void DrawMakerGameTitle(MicrogameMaker *scene)
{
  int game;

  game = (*(u32 *)(gSaveManagerHigh + MAKER_GAME_OFFSET));
  *(u8 *)((*(u32 *)(gSaveManagerHigh + MAKER_GAME_OFFSET)) + MAKER_TITLE_END) = 0;
  DrawSpriteText_0203779c(&scene->infoWidgets[INFO_TITLE], (char *)(game + MAKER_TITLE_TEXT), gFont, 18, 2, 3);
}
