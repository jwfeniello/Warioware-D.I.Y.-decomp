typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern "C" MusicSong *gMusicSong;

#define STEPS_PER_BEAT 4

/* For every pattern slot of gMusicSong, records in beatMasks which steps of
 * each beat hold a note: one mask per melodic track, and one for the rhythm
 * track where a bit is set if any drum row has a hit at that step. Then puts
 * the first beat mark column at its place. */
extern "C" void BuildSoundPatternBeatMasks(ArrangementScene *scene) {
  for (int slot = 0; slot < (u8)gMusicSong->pattern_slots; ++slot) {
    for (int beat = 0; beat < MUSIC_BEATS; ++beat) {
      MusicPattern *pattern = &gMusicSong->patterns[slot];
      for (int track = 0; track < MUSIC_MELODIC_TRACKS; ++track) {
        u8 mask = 0;
        if (pattern->notes[track][beat * STEPS_PER_BEAT + 0] != MUSIC_NO_NOTE)
          mask |= 1;
        if (pattern->notes[track][beat * STEPS_PER_BEAT + 1] != MUSIC_NO_NOTE)
          mask |= 2;
        if (pattern->notes[track][beat * STEPS_PER_BEAT + 2] != MUSIC_NO_NOTE)
          mask |= 4;
        if (pattern->notes[track][beat * STEPS_PER_BEAT + 3] != MUSIC_NO_NOTE)
          mask |= 8;
        scene->beatMasks[track][slot * MUSIC_BEATS + beat] = mask;
      }
      u8 mask = 0;
      for (int row = 0; row < MUSIC_DRUM_ROWS; ++row) {
        if (pattern->drums[row][beat * STEPS_PER_BEAT + 0] != MUSIC_NO_NOTE)
          mask |= 1;
        if (pattern->drums[row][beat * STEPS_PER_BEAT + 1] != MUSIC_NO_NOTE)
          mask |= 2;
        if (pattern->drums[row][beat * STEPS_PER_BEAT + 2] != MUSIC_NO_NOTE)
          mask |= 4;
        if (pattern->drums[row][beat * STEPS_PER_BEAT + 3] != MUSIC_NO_NOTE)
          mask |= 8;
      }
      scene->beatMasks[MUSIC_RHYTHM_TRACK][slot * MUSIC_BEATS + beat] = mask;
    }
  }
  scene->beatMarkX = 47 << 12;
}
