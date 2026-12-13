/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressRecordDjStopButton ov027_021e0598_usa_RestartSelectedSoundItem
#define InitTempoTiming target_020346e8
#define ActivateButtonAndPlaySound target_02037bd4
#define SetEntryAnimation target_02011960
#define SlideRecordDjDiscLabel target_021e1030
#define HighlightRecordDjPattern target_021e1204
#define StopRecordDjVoices target_021e0fd8
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
#include "wwdiy/record_dj.h"
extern "C" {
void ActivateButtonAndPlaySound(void *, void *, int, int, int),
    SetEntryAnimation(void *, int, int), InitTempoTiming(MusicTiming *, int),
    SlideRecordDjDiscLabel(RecordDj *, int), HighlightRecordDjPattern(RecordDj *),
    StopRecordDjVoices(RecordDj *);
}

/* Reads an int member through a byte offset from the scene. */
template <class T, class P> inline T &sceneField(const P &base, int offset) {
  return *(T *)((unsigned char *)base + offset);
}

/* Press handler of the stop button: stops the playback and the voices and
 * shows the play button stopped (its press handler back to play). The
 * playback goes back to the start of the current pattern; when it already
 * is there (stopped, not on the first pattern), to the first pattern. The
 * step is read through sceneField: dj->timing.step compiles differently. */
extern "C" void PressRecordDjStopButton(RecordDj *dj, RecordDjSprite *button) {
  ActivateButtonAndPlaySound(dj, button, 0, 1, 0);
  SetEntryAnimation(&dj->controls[RECORD_DJ_PLAY], 2, 0);
  RECORD_DJ_SET_CALLBACK(dj->controls[RECORD_DJ_PLAY].press, RECORD_DJ_CB_PLAY_B);
  int pattern = dj->pattern;
  if (!pattern || dj->playing ||
      pattern * MUSIC_STEPS - 1 != sceneField<int>(dj, RECORD_DJ_TIMING_STEP_OFFSET))
    InitTempoTiming(&dj->timing, pattern * MUSIC_STEPS);
  else {
    InitTempoTiming(&dj->timing, 0);
    dj->pattern = 0;
    dj->nextPattern = dj->pattern + 1;
    SlideRecordDjDiscLabel(dj, dj->pattern);
    HighlightRecordDjPattern(dj);
  }
  dj->playing = 0;
  StopRecordDjVoices(dj);
}
