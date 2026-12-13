/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillHelpTextAhead main_020172b0_usa_UpdateVisibleTrack
#define DrawNextHelpTextCharacter target_02017370
/* NAMES END */
#include "wwdiy/scene.h"

extern "C" void DrawNextHelpTextCharacter(SceneHelpText *);

/* Where drawing must have reached, right of the scroll position: the
 * 256-pixel screen plus one 32-pixel column. */
#define HELP_DRAW_AHEAD 288
#define SCREEN_WIDTH 256

/* Draws characters of a help text (DrawNextHelpTextCharacter) until the pen is past
 * scroll + 288 (by 1-256 pixels, counted around the 512-pixel BG), so each
 * character is drawn just before it scrolls into view at the right edge.
 * Does nothing without a text, or once a pass has finished while
 * `changed` is clear. */
extern "C" void FillHelpTextAhead(SceneHelpText *help) {
  if (!help->text)
    return;
  if (!help->changed && help->finished)
    return;
  for (;;) {
    /* scroll + 288 - penX, wrapped into 0-511 */
    int distance = help->scroll / 4096 + HELP_DRAW_AHEAD - help->penX;
    while (distance > 0)
      distance -= HELP_TEXT_WIDTH;
    while (distance < 0)
      distance += HELP_TEXT_WIDTH;
    if (distance >= SCREEN_WIDTH)
      return;
    DrawNextHelpTextCharacter(help);
  }
}
