/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionSongPreviewCursor ov012_021e904c_usa_PositionSongPreviewCursor
#define _s32_div_f target_020b3f68
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
extern "C" {
/* data_ov012_021edb50: the layout table of musicButtons. */
extern MenuLayout target_021edb50[];
extern struct { u8 pad[MAKER_GAME_OFFSET]; u8 *game; } gSaveManagerHigh;
/* The runtime division helper; only its quotient is used here. */
int _s32_div_f(int dividend, int divisor);
}

/* The preview position (MakerTiming.position, 20.12) runs to 240 over
 * the pattern, probably. */
#define SONG_POSITION_END 240
#define SONG_PLAYHEAD_WIDTH 192    /* pixels the playhead travels */
#define SONG_MARKER_WIDTH 96       /* pixels the music button marker travels */
#define SONG_ROW_UP 16             /* a long game's first pass is drawn a row higher */

/* Moves the playhead (and songWidgets[SONG_PLAYHEAD_MARK]) and the marker
 * on musicButtons[MUSIC_BUTTON_PLAYHEAD] to the preview's position. In
 * the first pass of a long game the playhead and the two song widgets
 * after it move up a row. */
extern "C" void PositionSongPreviewCursor(MicrogameMaker *scene) {
  short x = _s32_div_f(scene->songTiming.position * SONG_PLAYHEAD_WIDTH, SONG_POSITION_END) / 4096 + SONG_PLAYHEAD_X;
  scene->songWidgets[SONG_PLAYHEAD].x = x;
  scene->songWidgets[SONG_PLAYHEAD_MARK].x = x;
  scene->musicButtons[MUSIC_BUTTON_PLAYHEAD].x =
      target_021edb50[MUSIC_BUTTON_PLAYHEAD].x +
      _s32_div_f(scene->songTiming.position * SONG_MARKER_WIDTH, SONG_POSITION_END) / 4096;
  int length = gSaveManagerHigh.game[MAKER_GAME_LENGTH];
  scene->songWidgets[SONG_PLAYHEAD].y = SONG_PLAYHEAD_Y;
  if (length == MAKER_LENGTH_LONG && !scene->songPass) {
    scene->songWidgets[SONG_PLAYHEAD].y -= SONG_ROW_UP;
    scene->songWidgets[1].motionY = -SONG_ROW_UP;
    scene->songWidgets[2].motionY = -SONG_ROW_UP;
  } else {
    scene->songWidgets[1].motionY = 0;
    scene->songWidgets[2].motionY = 0;
  }
}
