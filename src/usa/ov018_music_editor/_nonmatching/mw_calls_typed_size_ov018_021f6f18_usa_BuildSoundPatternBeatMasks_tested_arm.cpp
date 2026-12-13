/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BuildSoundPatternBeatMasks ov018_021f6f18_usa_BuildSoundPatternBeatMasks
#define gMusicSong target_021a2c1c
/* NAMES END */

typedef unsigned char u8;
#include "wwdiy/music.h"

extern "C" MusicSong *gMusicSong;

/* Table of beat masks: one byte per beat of every pattern slot, per
 * track (bit n set = step n of the beat has a note). */
#define BEAT_MASKS 0x1c620
#define BEATS_PER_PATTERN 8

/* For every pattern slot of gMusicSong, records which steps of each beat hold
 * a note: one mask per melodic track, and one for the rhythm track where a
 * bit is set if any drum row has a hit at that step. Then sets a field at
 * 0x1c9e0 to 0x2f000. */
extern "C" void BuildSoundPatternBeatMasks(u8 *scene) {
  for (int pattern = 0; pattern < (u8)gMusicSong->pattern_slots; ++pattern) {
    for (int beat = 0; beat < BEATS_PER_PATTERN; ++beat) {
      signed char *notes = gMusicSong->patterns[pattern].notes[0] + beat * 4;
      for (int track = 0; track < MUSIC_MELODIC_TRACKS; ++track) {
        u8 mask = 0;
        if (notes[track * MUSIC_STEPS + 0] != MUSIC_NO_NOTE) mask |= 1;
        if (notes[track * MUSIC_STEPS + 1] != MUSIC_NO_NOTE) mask |= 2;
        if (notes[track * MUSIC_STEPS + 2] != MUSIC_NO_NOTE) mask |= 4;
        if (notes[track * MUSIC_STEPS + 3] != MUSIC_NO_NOTE) mask |= 8;
        scene[BEAT_MASKS + pattern * BEATS_PER_PATTERN + beat + track * MUSIC_PATTERNS * BEATS_PER_PATTERN] = mask;
      }
      u8 mask = 0;
      for (int row = 0; row < MUSIC_DRUM_ROWS; ++row) {
        /* drums[row][beat * 4 + n], addressed from the melodic notes */
        if (notes[MUSIC_PATTERN_DRUMS_OFFSET + row * MUSIC_STEPS + 0] != MUSIC_NO_NOTE) mask |= 1;
        if (notes[MUSIC_PATTERN_DRUMS_OFFSET + row * MUSIC_STEPS + 1] != MUSIC_NO_NOTE) mask |= 2;
        if (notes[MUSIC_PATTERN_DRUMS_OFFSET + row * MUSIC_STEPS + 2] != MUSIC_NO_NOTE) mask |= 4;
        if (notes[MUSIC_PATTERN_DRUMS_OFFSET + row * MUSIC_STEPS + 3] != MUSIC_NO_NOTE) mask |= 8;
      }
      scene[BEAT_MASKS + MUSIC_MELODIC_TRACKS * MUSIC_PATTERNS * BEATS_PER_PATTERN + pattern * BEATS_PER_PATTERN + beat] = mask;
    }
  }
  *(int *)(scene + 0x1c9e0) = 0x2f000;
}
