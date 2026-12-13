/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawSongOverviewNotes ov012_021e8c5c_usa_DrawSongOverviewNotes_v0
#define SetControlVisibility target_0200ea20
#define GetSpriteTileNumber target_0200aa84
#define CopyCanvasSurface target_01ff8230
#define CopyCanvasToVram target_01ff8724
#define gSaveManagerHigh target_021cad24
#define IsGameSongPatternUsed target_020309f4
#define SetEntryAnimation target_02011960
#define SetCanvasPixel target_01ff89bc
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
#include "wwdiy/music.h"
extern "C" {
extern u8 gSaveManagerHigh[];
int IsGameSongPatternUsed(u8 *game, int pattern), GetSpriteTileNumber(u8 *image);
void SetEntryAnimation(void *control, int animation, int frame), SetControlVisibility(void *control, int visible),
    CopyCanvasSurface(CanvasSurface *to, CanvasSurface *from), SetCanvasPixel(CanvasSurface *canvas, int x, int y, int color),
    CopyCanvasToVram(CanvasSurface *canvas, int target, int offset);
}

#define PUT(canvas, x, y, color) SetCanvasPixel(&scene->canvas, (x), (y), (color))
#pragma always_inline on

/* The overview: one 2 x 2 dot per note, 3 pixels per step, a row of 12
 * pixels per track from y 8 and the rhythm row at y 56; the first half of
 * the steps from x 16 in overview1, the second half from x 0 in overview2.
 * A dot is colour 5 at its top left and the track's colour elsewhere. */
#define DOT_EDGE 5
#define TRACK_COLOR 6              /* + track */
#define DRUM_COLOR 10
#define TRACK_Y 8
#define TRACK_ROW 12
#define DRUM_Y 56
#define FIRST_HALF_X 16
#define HALF_STEPS 16
/* The second half goes 16 tiles (of 128 bytes) after the first. */
#define SECOND_HALF_OFFSET 2048

/* Draws the music tab's overview of the game's song (its one pattern):
 * the play buttons and the song list are shown only when it has notes;
 * for a long game the song widgets and bar marks move up 16 pixels and
 * the second pass's bar marks are shown. The notes and rhythm hits are
 * drawn as dots into copies of the blank overview pictures, which are
 * uploaded to the main screen sprite tiles of musicButtons[0]. */
extern "C" void DrawSongOverviewNotes(MicrogameMaker *scene) {
  int available;
  u8 **game = (u8 **)(gSaveManagerHigh + MAKER_GAME_OFFSET);
  int isLong = (*game)[MAKER_GAME_LENGTH] == MAKER_LENGTH_LONG;
  available = IsGameSongPatternUsed(*game, 0);
  SetEntryAnimation(&scene->musicButtons[MUSIC_BUTTON_EMPTY], 0, !available);
  SetControlVisibility(&scene->musicButtons[2], available);
  SetControlVisibility(&scene->musicButtons[3], available);
  SetControlVisibility(&scene->musicButtons[4], available);
  SetControlVisibility(&scene->musicButtons[MUSIC_BUTTON_PLAY], available);
  SetControlVisibility(&scene->songList, available);
  if (isLong) {
    scene->songWidgets[1].motionY = -16;
    scene->songWidgets[2].motionY = -16;
    scene->barList.motionY = -16;
    SetControlVisibility(&scene->barList, available);
    SetControlVisibility(&scene->secondBarList, available);
  } else {
    scene->songWidgets[1].motionY = 0;
    scene->songWidgets[2].motionY = 0;
    scene->barList.motionY = 0;
    SetControlVisibility(&scene->barList, available);
    SetControlVisibility(&scene->secondBarList, 0);
  }
  if (available) {
    CopyCanvasSurface(&scene->overview1, &scene->overviewBlank1);
    CopyCanvasSurface(&scene->overview2, &scene->overviewBlank2);
    int step;
    /* The pattern's rows: notes[0-3], then drums[0-3] as rows 4-7. */
    signed char(*rows)[MUSIC_STEPS] = (signed char(*)[MUSIC_STEPS])(*game + MAKER_GAME_PATTERN);
    int track;
    for (track = 0; track < MUSIC_MELODIC_TRACKS; track++) {
      for (step = 0; step < HALF_STEPS; step++)
        if (rows[track][step] != MUSIC_NO_NOTE) {
          PUT(overview1, step * 3 + FIRST_HALF_X, track * TRACK_ROW + TRACK_Y, DOT_EDGE);
          PUT(overview1, step * 3 + FIRST_HALF_X + 1, track * TRACK_ROW + TRACK_Y, track + TRACK_COLOR);
          PUT(overview1, step * 3 + FIRST_HALF_X, track * TRACK_ROW + TRACK_Y + 1, track + TRACK_COLOR);
          PUT(overview1, step * 3 + FIRST_HALF_X + 1, track * TRACK_ROW + TRACK_Y + 1, track + TRACK_COLOR);
        }
      for (int step = 0; step < HALF_STEPS; step++)
        if (rows[track][step + HALF_STEPS] != MUSIC_NO_NOTE) {
          PUT(overview2, step * 3, track * TRACK_ROW + TRACK_Y, DOT_EDGE);
          PUT(overview2, step * 3 + 1, track * TRACK_ROW + TRACK_Y, track + TRACK_COLOR);
          PUT(overview2, step * 3, track * TRACK_ROW + TRACK_Y + 1, track + TRACK_COLOR);
          PUT(overview2, step * 3 + 1, track * TRACK_ROW + TRACK_Y + 1, track + TRACK_COLOR);
        }
    }
    for (step = 0; step < MUSIC_STEPS; step++) {
      bool hit = false;
      for (int drum = 0; drum < MUSIC_DRUM_ROWS; drum++)
        if (rows[drum + MUSIC_MELODIC_TRACKS][step] != MUSIC_NO_NOTE) {
          hit = true;
          break;
        }
      if (hit) {
        if (step < HALF_STEPS) {
          PUT(overview1, step * 3 + FIRST_HALF_X, DRUM_Y, DOT_EDGE);
          PUT(overview1, step * 3 + FIRST_HALF_X + 1, DRUM_Y, DRUM_COLOR);
          PUT(overview1, step * 3 + FIRST_HALF_X, DRUM_Y + 1, DRUM_COLOR);
          PUT(overview1, step * 3 + FIRST_HALF_X + 1, DRUM_Y + 1, DRUM_COLOR);
        } else {
          PUT(overview2, (step - HALF_STEPS) * 3, DRUM_Y, DOT_EDGE);
          PUT(overview2, (step - HALF_STEPS) * 3 + 1, DRUM_Y, DRUM_COLOR);
          PUT(overview2, (step - HALF_STEPS) * 3, DRUM_Y + 1, DRUM_COLOR);
          PUT(overview2, (step - HALF_STEPS) * 3 + 1, DRUM_Y + 1, DRUM_COLOR);
        }
      }
    }
    CopyCanvasToVram(&scene->overview1, GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ,
                     GetSpriteTileNumber(scene->musicButtons[MUSIC_BUTTON_EMPTY].image) << 7);
    CopyCanvasToVram(&scene->overview2, GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ,
                     (GetSpriteTileNumber(scene->musicButtons[MUSIC_BUTTON_EMPTY].image) << 7) + SECOND_HALF_OFFSET);
  }
}
