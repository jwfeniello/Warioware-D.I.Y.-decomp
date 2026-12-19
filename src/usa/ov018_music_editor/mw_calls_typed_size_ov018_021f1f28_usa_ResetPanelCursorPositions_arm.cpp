/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetPanelCursorPositions ov018_021f1f28_usa_ResetPanelCursorPositions
#define gSongSettingsLayout target_0220ad1c
#define MoveDisplayObjectTo target_0200f084
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
/* Layout records of songSettings (same format as the table at 0220b5dc). */
extern const ArrangementLayout gSongSettingsLayout[];
void SetSpriteAnimationIndex(u8 *, int), SetControlVisibility(MusicWidget *, int),
    MoveDisplayObjectTo(MusicWidget *, int, int, int, int);
}

#define ANIM_MARKER_OFF 0xAE /* widgetsCE94[10] */

/* Undoes RestoreSoundControlGrid: clears gridFlags[0], [1] and [3], gives
 * widgetsCE94[10] animation 0xAE at y 110, hides widgetsA90C[3], and
 * slides songSettings[1] back to its layout position and widgetsA90C[2]
 * 32 px below it. */
extern "C" void ResetPanelCursorPositions(ArrangementScene *scene) {
  short y;
  short x;

  scene->gridFlags[0] = 0;
  scene->gridFlags[1] = 0;
  scene->gridFlags[3] = 0;
  SetSpriteAnimationIndex(scene->widgetsCE94[10].image, ANIM_MARKER_OFF);
  scene->widgetsCE94[10].y = 110;
  SetControlVisibility(&scene->widgetsA90C[3], 0);
  y = gSongSettingsLayout[1].y;
  x = gSongSettingsLayout[1].x;
  MoveDisplayObjectTo(&scene->widgetsA90C[2], x, (short)(y + 32), 8, 4);
  MoveDisplayObjectTo(&scene->songSettings[1], x, y, 8, 4);
}
