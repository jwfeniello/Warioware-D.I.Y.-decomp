/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasBackgroundPixels main_02030914_usa_HasBackgroundPixels
/* NAMES END */
#include "wwdiy/microgame.h"

// Eight pixels of colour 0xe: a background word that counts as blank, like 0.
#define BLANK_WORD 0xeeeeeeee

// Returns 1 when the game's background (GAME_BACKGROUND) has a drawn pixel
// word, that is one other than 0 or BLANK_WORD; with a blank background it
// returns whether game byte GAME_BYTE_3101 is 0.
extern "C" int HasBackgroundPixels(u8 *game) {
  unsigned *pixel = (unsigned *)(game + GAME_BACKGROUND);
  for (unsigned i = 0; i < GAME_BACKGROUND_WORDS; i++, pixel++) {
    if (*pixel && *pixel != BLANK_WORD)
      return 1;
  }
  return game[GAME_BYTE_3101] == 0;
}
