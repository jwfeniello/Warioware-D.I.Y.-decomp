/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasBackgroundPixels main_02030914_usa_HasBackgroundPixels
/* NAMES END */
#include "wwdiy/microgame.h"

// Eight pixels of colour 0xe: a background word that counts as blank, like 0.
#define BLANK_WORD 0xeeeeeeee

// Whether the game has a background: some pixel word of GAME_BACKGROUND is
// drawn (not 0 or BLANK_WORD), or it was opened in the paint screen and left
// blank (GAME_NO_BACKGROUND is 0).
extern "C" int HasBackgroundPixels(u8 *game) {
  unsigned *pixel = (unsigned *)(game + GAME_BACKGROUND);
  for (unsigned i = 0; i < GAME_BACKGROUND_WORDS; i++, pixel++) {
    if (*pixel && *pixel != BLANK_WORD)
      return 1;
  }
  return game[GAME_NO_BACKGROUND] == 0;
}
