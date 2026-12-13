/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateRecordDjPlayback ov027_021e0990_usa_UpdatePatternPlaybackPosition
#define SeekTempoTiming target_02034728
#define InitTempoTiming target_020346e8
#define SlideRecordDjDiscLabel target_021e1030
#define HighlightRecordDjPattern target_021e1204
#define _s32_div_f target_020b3f68
#define PlayRecordDjNote target_021e0c74
#define PlayRecordDjDrum target_021e0e3c
#define RotateRecordDjDisc target_021e11bc
/* NAMES END */
#include "wwdiy/record_dj.h"
typedef signed char s8;
typedef int s32;
extern "C" {
int _s32_div_f(int, int);
void SeekTempoTiming(MusicTiming *, int), InitTempoTiming(MusicTiming *, int),
    SlideRecordDjDiscLabel(RecordDj *, int), HighlightRecordDjPattern(RecordDj *),
    PlayRecordDjNote(RecordDj *, int, int, int, int),
    PlayRecordDjDrum(RecordDj *, int, int, int), RotateRecordDjDisc(RecordDj *);
}

/* The playback, called every frame by the scene update. While playing, the
 * timing advances by the frame time (times `speed`); while the disc is
 * scratched it moves by a third of scratchTime as well. When the step
 * reaches the end of the pattern the next one starts (the same one when the
 * loop button is on); when a backward scratch leaves the start of the
 * pattern the previous one starts (the last after the first). Each new step
 * plays the notes of the tracks that are not muted and up to four drums.
 * Then the disc turns to the position. */
extern "C" void UpdateRecordDjPlayback(RecordDj *dj) {
  s32 currentPattern;
  s32 previousPattern;
  s32 nextPattern;
  s32 followingPattern;
  s32 patternBeforeAdvance;
  s32 step;
  s32 pattern;
  s32 advance;
  s32 track;
  s32 drum;
  s8 note;
  s8 drumNote;

  u8 playing;

  dj->speed = 0x1000;
  playing = dj->playing;
  if (playing != 0 || dj->scratching != 0) {
    advance = 0;
    if (playing != 0) {
      advance += (dj->speed * RECORD_DJ_FRAME_TIME(dj)) >> 0xC;
    }
    if (dj->scratching != 0) {
      advance += _s32_div_f(dj->scratchTime, 3);
    }
    SeekTempoTiming(&dj->timing, advance);
  }
  if (dj->timing.stepReached != 0) {
    patternBeforeAdvance = dj->pattern;
    if (dj->timing.step >= ((patternBeforeAdvance + 1) * MUSIC_STEPS)) {
      if (dj->loopPattern != 0) {
        dj->nextPattern = patternBeforeAdvance;
      } else {
        dj->pattern = dj->nextPattern;
        nextPattern = dj->nextPattern + 1;
        dj->nextPattern = nextPattern;
        if (nextPattern >= RECORD_DJ_UBYTE(RECORD_DJ_RECORD->song.pattern_count)) {
          dj->nextPattern = 0;
        }
      }
      InitTempoTiming(&dj->timing, dj->pattern * MUSIC_STEPS);
      SeekTempoTiming(&dj->timing, RECORD_DJ_FRAME_TIME(dj));
      if (dj->loopPattern == 0) {
        SlideRecordDjDiscLabel(dj, dj->pattern);
        HighlightRecordDjPattern(dj);
      }
    }
    /* A volatile read; a plain one compiles differently. */
    int stepNow = *(volatile s32 *)&dj->timing.step;
    currentPattern = dj->pattern;
    if (stepNow < (currentPattern * MUSIC_STEPS)) {
      previousPattern = currentPattern - 1;
      dj->pattern = previousPattern;
      if (previousPattern < 0) {
        dj->pattern = RECORD_DJ_UBYTE(RECORD_DJ_RECORD->song.pattern_count) - 1;
      }
      followingPattern = dj->pattern + 1;
      dj->nextPattern = followingPattern;
      if (followingPattern >= RECORD_DJ_UBYTE(RECORD_DJ_RECORD->song.pattern_count)) {
        dj->nextPattern = 0;
      }
      InitTempoTiming(&dj->timing, (dj->pattern + 1) * MUSIC_STEPS);
      SeekTempoTiming(&dj->timing, RECORD_DJ_FRAME_TIME(dj));
      SlideRecordDjDiscLabel(dj, dj->pattern);
      HighlightRecordDjPattern(dj);
    }
    step = dj->timing.step;
    pattern = step / MUSIC_STEPS;
    MusicPattern *patterns = RECORD_DJ_RECORD->song.patterns;
    track = 0;

    do {
      if ((dj->trackOn[track] != 0) &&
          (note = patterns[pattern].notes[track][step % MUSIC_STEPS], (note != MUSIC_NO_NOTE))) {
        PlayRecordDjNote(dj, pattern, track + RECORD_DJ_FIRST_TRACK_PLAYER, track, note);
        SeekTempoTiming(&dj->timing, 0);
      }
      track += 1;
    } while (track < MUSIC_MELODIC_TRACKS);
    drum = 0;
    do {
      if ((dj->trackOn[MUSIC_RHYTHM_TRACK] != 0) &&
          (drumNote = patterns[pattern].drums[drum][step % MUSIC_STEPS],
           (drumNote != MUSIC_NO_NOTE))) {
        PlayRecordDjDrum(dj, pattern, RECORD_DJ_RHYTHM_PLAYER, drumNote);
        SeekTempoTiming(&dj->timing, 0);
      }
      drum += 1;
    } while (drum < MUSIC_DRUM_ROWS);
  }
  RotateRecordDjDisc(dj);
}
