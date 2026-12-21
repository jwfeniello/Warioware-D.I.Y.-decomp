
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
extern short gArrangementLayoutX[]; /* x of the arrangement layout records */
/* Background layer settings, as words: [125] (+0x1F4) is the sub screen's
 * x scroll (docs/microgame_editor.md). */
extern int gScreens[];
extern int target_021a2c0c; /* track copied in the track copy mode */
extern u8 target_021a2b75;  /* probably the track copy mode */
short GetArrangementBarY(ArrangementScene *, int);
void InitTempoTiming(MusicTiming *, int), UpdatePlaybackTimeDigits(ArrangementScene *),
    SetControlVisibility(void *, int), NotifyArrangementPattern(ArrangementScene *, int),
    UpdateSoundPatternMarker(ArrangementScene *);
}

#define TRACK_ROW_Y(track) ((track) * 20 + 70)
#define NOTE_INDICATOR 11 /* widgetsCE94[11 + track] */

/* Moves playback to the start of slot `slot`: restarts the timing there
 * (slot * 32 steps), updates the time digits, puts the playhead 8 px left
 * of the slot's bar, resets the strip scroll, widgetsCE94[8]/[9] and the
 * track marker widgetsCE94[10] (on the copied track's row, the picker
 * track's row while gridFlags[0] and [2] are set, else y 110), hides the
 * note indicators and updates the end marker of the strip. */
extern "C" void MoveArrangementPlaybackToSlot(ArrangementScene *scene, int slot) {
  InitTempoTiming(&scene->timing, slot * MUSIC_STEPS);
  UpdatePlaybackTimeDigits(scene);
  short x = gArrangementLayoutX[(slot + ARRANGE_SLOT_WIDGETS) * ARRANGE_LAYOUT_SHORTS];
  gScreens[125] = -32;
  scene->widgets[ARRANGE_PLAYHEAD].x = x - 8;
  scene->widgets[ARRANGE_PLAYHEAD].y = GetArrangementBarY(scene, slot);
  scene->widgetsCE94[8].x = 32;
  scene->widgetsCE94[8].y = 51;
  scene->widgetsCE94[9].x = 32;
  scene->widgetsCE94[9].y = 51;
  scene->widgetsCE94[10].x = 31;
  if (target_021a2b75)
    scene->widgetsCE94[10].y = TRACK_ROW_Y(target_021a2c0c);
  else if (scene->gridFlags[0] && scene->gridFlags[2])
    scene->widgetsCE94[10].y = TRACK_ROW_Y(scene->pickerTrack);
  else
    scene->widgetsCE94[10].y = 110;
  for (int i = 0; i < MUSIC_TRACKS; ++i)
    SetControlVisibility(&scene->widgetsCE94[i + NOTE_INDICATOR], 0);
  NotifyArrangementPattern(scene, slot);
  UpdateSoundPatternMarker(scene);
}
