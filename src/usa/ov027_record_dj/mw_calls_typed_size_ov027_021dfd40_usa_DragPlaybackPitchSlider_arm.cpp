/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragPlaybackPitchSlider ov027_021dfd40_usa_DragPlaybackPitchSlider
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define GetTempoForPitch target_0203465c
#define ShowRecordDjPitch target_021e1310
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "wwdiy/record_dj.h"
typedef unsigned short u16;
extern "C" {
extern u8 gTouchInput[];
u16 *GetTouchPosition(u8 *);
/* The BPM raised by `pitch` semitones: bpm + bpm * pitch / 12 up,
 * bpm + bpm * pitch / 24 down. */
int GetTempoForPitch(int bpm, int pitch);
void ShowRecordDjPitch(RecordDj *), PlaySoundEffect(void *, int);
}

/* Step callback of the pitch knob while it is held (RECORD_DJ_CB_DRAG_PITCH):
 * the knob follows the stylus between x 98 and 158. Crossing the notch at
 * 126-130 from one side, it moves at a quarter of the stylus's speed until
 * the stylus is 12 pixels past the notch's middle, where the drag starts
 * again from there. Each 2 pixels outside the notch are a semitone (at
 * most 12); the record's BPM follows (timing.bpm), the lamps show the
 * pitch, and a tick sounds when it changes. */
extern "C" void DragPlaybackPitchSlider(RecordDj *dj, RecordDjSprite *knob) {
  int delta = *GetTouchPosition(gTouchInput) - dj->touchX;
  int x = dj->pitchKnobX + delta;
  if (x > RECORD_DJ_PITCH_RIGHT)
    x = RECORD_DJ_PITCH_RIGHT;
  if (x < RECORD_DJ_PITCH_LEFT)
    x = RECORD_DJ_PITCH_LEFT;
  if (dj->pitchKnobX < RECORD_DJ_PITCH_NOTCH_LOW && x > RECORD_DJ_PITCH_NOTCH_MIDDLE) {
    if (x < RECORD_DJ_PITCH_NOTCH_MIDDLE + RECORD_DJ_PITCH_NOTCH_PULL)
      x = RECORD_DJ_PITCH_NOTCH_MIDDLE + (x - RECORD_DJ_PITCH_NOTCH_MIDDLE) / 4;
    else {
      dj->touchX = *GetTouchPosition(gTouchInput);
      dj->pitchKnobX = x;
    }
  }
  if (dj->pitchKnobX > RECORD_DJ_PITCH_NOTCH_HIGH && x < RECORD_DJ_PITCH_NOTCH_MIDDLE) {
    if (x > RECORD_DJ_PITCH_NOTCH_MIDDLE - RECORD_DJ_PITCH_NOTCH_PULL)
      x = RECORD_DJ_PITCH_NOTCH_MIDDLE + (x - RECORD_DJ_PITCH_NOTCH_MIDDLE) / 4;
    else {
      dj->touchX = *GetTouchPosition(gTouchInput);
      dj->pitchKnobX = x;
    }
  }
  knob->x = x;
  int previous = dj->pitch;
  if (x < RECORD_DJ_PITCH_NOTCH_LOW)
    dj->pitch = (x - RECORD_DJ_PITCH_NOTCH_LOW) / 2;
  else if (x > RECORD_DJ_PITCH_NOTCH_HIGH)
    dj->pitch = (x - RECORD_DJ_PITCH_NOTCH_HIGH) / 2;
  else
    dj->pitch = 0;
  if (dj->pitch < -RECORD_DJ_PITCH_MAX)
    dj->pitch = -RECORD_DJ_PITCH_MAX;
  if (dj->pitch > RECORD_DJ_PITCH_MAX)
    dj->pitch = RECORD_DJ_PITCH_MAX;
  int tempo = RECORD_DJ_UBYTE(RECORD_DJ_RECORD->song.tempo);
  /* Never true: the tempo is read unsigned. */
  dj->timing.bpm = GetTempoForPitch(tempo == -1 ? RECORD_DEFAULT_BPM : MUSIC_TEMPO_BPM(tempo),
                                   dj->pitch);
  ShowRecordDjPitch(dj);
  if (previous != dj->pitch)
    PlaySoundEffect(dj->sound, RECORD_DJ_SOUND_KNOB_TICK);
}
