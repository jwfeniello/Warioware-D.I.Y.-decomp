/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragArrangementEndMarker ov018_021f0a2c_usa_DragArrangementEndMarker
#define gTouchInput target_020c97d8
#define GetArrangementBarY target_021f44b0
#define GetTouchPosition target_020059b4
#define gArrangementLayout target_0220b5dc
#define gMusicSong target_021a2c1c
#define SelectArrangementSlot target_021f6df4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
#define InitTempoTiming target_020346e8
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/music_editor.h"
extern "C" {
extern const ArrangementLayout gArrangementLayout[];
extern MusicSong *gMusicSong;
extern u8 gTouchInput[];
extern u8 target_021a2b75; /* probably the track copy mode */
extern int target_021a2c0c; /* track copied in that mode */
void SelectArrangementSlot(ArrangementScene *, int, int),
    MoveWidgetToAbsolutePositionAlt(MusicWidget *, short, short, unsigned short, int),
    SetEntryAnimation(MusicWidget *, int, int), SetControlVisibility(MusicWidget *, int),
    InitTempoTiming(MusicTiming *, int);
short GetArrangementBarY(ArrangementScene *, int);
unsigned short *GetTouchPosition(u8 *);
}

/* Follows the touch while the song's end marker is dragged. The marker
 * snaps to the slot whose bar is within 9 px in x and 18 px in y of it
 * (endMarkerCount becomes slot + 1); that slot is selected and the
 * playback timing moves to its first step. Places widgetsCE94[8] and [9]
 * at (32, 51) and [10] at x 31 on a track row (y = 70 + 20 * track: the
 * copied track in the track copy mode, pickerTrack while gridFlags[0] and
 * [2] are set, else 110), hides widgetsCE94[11]-[15], clears bit 2 of the
 * motion flags of [8] and [9], moves the marker to the touch and stores it
 * in dragX/dragY. */
extern "C" void DragArrangementEndMarker(ArrangementScene *scene) {
  int x = GetTouchPosition(gTouchInput)[0] - scene->grabX;
  int y = GetTouchPosition(gTouchInput)[1] - scene->grabY;
  for (int slot = 0; slot < (u8)gMusicSong->pattern_slots; ++slot) {
    int barX = gArrangementLayout[ARRANGE_SLOT_WIDGETS + slot].x;
    int barY = GetArrangementBarY(scene, slot) - 8; /* GetArrangementBarY returns the bar's y */
    SetEntryAnimation(&scene->widgets[slot], 0, 0);
    if (x >= barX - 9 && x <= barX + 9 && y >= barY - 18 && y <= barY + 18)
      scene->endMarkerCount = slot + 1;
  }
  SelectArrangementSlot(scene, scene->endMarkerCount - 1, 0);
  scene->widgetsCE94[8].x = 32;
  scene->widgetsCE94[8].y = 51;
  scene->widgetsCE94[9].x = 32;
  scene->widgetsCE94[9].y = 51;
  scene->widgetsCE94[10].x = 31;
  if (target_021a2b75)
    scene->widgetsCE94[10].y = target_021a2c0c * 20 + 70;
  else if (scene->gridFlags[0] && scene->gridFlags[2])
    scene->widgetsCE94[10].y = scene->pickerTrack * 20 + 70;
  else
    scene->widgetsCE94[10].y = 110;
  for (int i = 0; i < 5; ++i)
    SetControlVisibility(&scene->widgetsCE94[i + 11], 0);
  scene->widgetsCE94[8].motionFlags &= ~4;
  scene->widgetsCE94[9].motionFlags &= ~4;
  InitTempoTiming(&scene->timing, (scene->endMarkerCount - 1) * MUSIC_STEPS);
  MoveWidgetToAbsolutePositionAlt(&scene->widgets[ARRANGE_END_MARKER], x, y, 0, 4);
  scene->dragX = x;
  scene->dragY = y;
}
