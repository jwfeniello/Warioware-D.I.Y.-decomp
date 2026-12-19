/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateArrangementPlayhead ov018_021f635c_usa_UpdateArrangementPlayhead
#define IsArrangementHighlighting target_021f7928
#define UpdateArrangementPreviewPlayback target_021f3d84
#define UpdatePagedArrangementScore target_021f5298
#define GetArrangementBarY target_021f44b0
#define IsArrangementPlaying target_021f7940
#define UpdateScrollingArrangementScore target_021f4e44
#define ScrollArrangementBeatStrip target_021f574c
#define UpdateSoundPatternMarker target_021f39e0
#define UpdatePlaybackTimeDigits target_021f374c
/* NAMES END */
#include "generated/prompt_positions.h"
#include "wwdiy/music_editor.h"
extern "C" {
short GetArrangementBarY(ArrangementScene *, int);
int IsArrangementHighlighting(ArrangementScene *), IsArrangementPlaying(ArrangementScene *);
extern u8 target_021a2b6b; /* set while another record's song is shown (BeginSoundSelection) */
extern u8 target_021a2b75; /* probably the track copy mode */
void UpdateArrangementPreviewPlayback(ArrangementScene *), UpdatePagedArrangementScore(ArrangementScene *),
    UpdateScrollingArrangementScore(ArrangementScene *), ScrollArrangementBeatStrip(ArrangementScene *),
    UpdateSoundPatternMarker(ArrangementScene *), UpdatePlaybackTimeDigits(ArrangementScene *);
}
/* Bit 3 of a widget's flags. */
struct WidgetFlags {
  unsigned char low : 3, bit3 : 1, high : 4;
};

/* Per-frame update of the arrangement view. Runs the song preview while
 * playing (in ARRANGE_HIGHLIGHTING only when another song or the track
 * copy is shown, the view has caught up and bit 3 of the track marker
 * widgetsCE94[10]'s flags is set). If shownTime equals timing.position the
 * strip is redrawn (UpdatePagedArrangementScore in ARRANGE_HIGHLIGHTING), otherwise
 * shownTime moves a quarter of the way toward it (at least 0x8000 per
 * frame) and the beat marks scroll. Then places the playhead: 240 px per
 * row of 12 patterns from x 9, one row lower (48 px, 56 in
 * ARRANGE_HIGHLIGHTING) from pattern 12 on. */
extern "C" void UpdateArrangementPlayhead(ArrangementScene *scene) {
  int x;
  short y;
  int time;
  int caughtUp = 1;
  if (scene->shownTime != scene->timing.position)
    caughtUp = 0;
  if (IsArrangementHighlighting(scene)) {
    if ((target_021a2b6b || target_021a2b75 || scene->otherSongShown) && caughtUp &&
        ((WidgetFlags *)&scene->widgetsCE94[10].flags)->bit3)
      UpdateArrangementPreviewPlayback(scene);
  } else if (IsArrangementPlaying(scene))
    UpdateArrangementPreviewPlayback(scene);
  if (caughtUp) {
    scene->shownTime = scene->timing.position;
    if (IsArrangementHighlighting(scene))
      UpdatePagedArrangementScore(scene);
    else
      UpdateScrollingArrangementScore(scene);
  } else {
    int diff = scene->timing.position - scene->shownTime, step = diff / 4;
    if (diff > 0) {
      if (step < 0x8000)
        step = 0x8000;
      scene->shownTime += step;
      if (scene->shownTime > scene->timing.position)
        scene->shownTime = scene->timing.position;
    } else {
      if (step > -0x8000)
        step = -0x8000;
      scene->shownTime += step;
      if (scene->shownTime < scene->timing.position)
        scene->shownTime = scene->timing.position;
    }
    ScrollArrangementBeatStrip(scene);
  }
  time = scene->timing.position;
  UpdateSoundPatternMarker(scene);
  x = 9;
  y = GetArrangementBarY(scene, 0);
  if (time >= ARRANGE_SLOTS_PER_ROW * MUSIC_PATTERN_TIME) {
    if (IsArrangementHighlighting(scene))
      y += 56;
    else
      y += 48;
  }
  x += (time % (ARRANGE_SLOTS_PER_ROW * MUSIC_PATTERN_TIME) / 4) * ARRANGE_ROW_WIDTH /
       (ARRANGE_SLOTS_PER_ROW * MUSIC_PATTERN_TIME / 4);
  scene->widgets[ARRANGE_PLAYHEAD].x = x;
  scene->widgets[ARRANGE_PLAYHEAD].y = y;
  UpdatePlaybackTimeDigits(scene);
}
