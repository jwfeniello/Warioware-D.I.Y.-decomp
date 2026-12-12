/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateArrangementPlayhead ov018_021f635c_usa_UpdateArrangementPlayhead
#define IsArrangementMode5 target_021f7928
#define UpdateArrangementPreviewPlayback target_021f3d84
#define GetArrangementBarX target_021f44b0
#define IsArrangementMode1 target_021f7940
#define UpdateScrollingArrangementScore target_021f4e44
#define UpdateScrollingScoreNotes target_021f574c
#define UpdateSoundPatternMarker target_021f39e0
#define UpdatePlaybackTimeDigits target_021f374c
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
short GetArrangementBarX(u8 *, int);
int IsArrangementMode5(u8 *), IsArrangementMode1(u8 *);
}
/* Editor fields by offset. */
#define I(o) (*(int *)(editor + (o)))
#define S(o) (*(short *)(editor + (o)))
#define PLAY_TIME I(0x1c5f8)    /* 0xf0000 per pattern at 120 BPM */
#define SHOWN_TIME I(0x1c600)   /* PLAY_TIME as the scrolling view shows it */
#define PATTERN_TIME 0xf0000
#define ROW_PATTERNS 12         /* bars per row of the arrangement view */
extern "C" {
extern u8 target_021a2b6b, target_021a2b75;
void UpdateArrangementPreviewPlayback(u8 *), target_021f5298(u8 *), UpdateScrollingArrangementScore(u8 *),
    UpdateScrollingScoreNotes(u8 *), UpdateSoundPatternMarker(u8 *), UpdatePlaybackTimeDigits(u8 *);
}
struct Visible {
  unsigned char pad : 3, shown : 1, hi : 4;
};

/* Per-frame update of the arrangement view. Runs the song preview in mode 1
 * (and in mode 5 under some conditions) once the view has caught up with
 * playback. Otherwise SHOWN_TIME moves a quarter of the way towards PLAY_TIME
 * (at least 0x8000 per frame) and the scrolling notes are updated. Then
 * places the playhead (x, y shorts at 0x12e60/0x12e62): 240 pixels
 * per row of ROW_PATTERNS patterns, on the second row from pattern 12 on. */
extern "C" void UpdateArrangementPlayhead(u8 *editor) {
  int x;
  short y;
  int time;
  int caughtUp = 1;
  if (SHOWN_TIME != PLAY_TIME)
    caughtUp = 0;
  if (IsArrangementMode5(editor)) {
    if ((target_021a2b6b || target_021a2b75 || editor[0x1c9e4]) && caughtUp &&
        ((Visible *)(editor + 0xdd14))->shown)
      UpdateArrangementPreviewPlayback(editor);
  } else if (IsArrangementMode1(editor))
    UpdateArrangementPreviewPlayback(editor);
  if (caughtUp) {
    SHOWN_TIME = PLAY_TIME;
    if (IsArrangementMode5(editor))
      target_021f5298(editor);
    else
      UpdateScrollingArrangementScore(editor);
  } else {
    int diff = PLAY_TIME - SHOWN_TIME, step = diff / 4;
    if (diff > 0) {
      if (step < 0x8000)
        step = 0x8000;
      SHOWN_TIME += step;
      if (SHOWN_TIME > PLAY_TIME)
        SHOWN_TIME = PLAY_TIME;
    } else {
      if (step > -0x8000)
        step = -0x8000;
      SHOWN_TIME += step;
      if (SHOWN_TIME < PLAY_TIME)
        SHOWN_TIME = PLAY_TIME;
    }
    UpdateScrollingScoreNotes(editor);
  }
  time = PLAY_TIME;
  UpdateSoundPatternMarker(editor);
  x = 9;
  y = GetArrangementBarX(editor, 0);
  if (time >= ROW_PATTERNS * PATTERN_TIME) {
    if (IsArrangementMode5(editor))
      y += 56;
    else
      y += 48;
  }
  x += (time % (ROW_PATTERNS * PATTERN_TIME) / 4) * 240 / (ROW_PATTERNS * PATTERN_TIME / 4);
  S(0x12e60) = x;
  S(0x12e62) = y;
  UpdatePlaybackTimeDigits(editor);
}
