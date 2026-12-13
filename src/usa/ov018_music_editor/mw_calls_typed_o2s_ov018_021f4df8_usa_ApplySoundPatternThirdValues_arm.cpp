/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreSavedTrackInstruments ov018_021f4df8_usa_ApplySoundPatternThirdValues
#define gMusicSong target_021a2c1c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" MusicSong *volatile gMusicSong;

/* Writes the saved instruments back: savedInstrument[i] into
 * instrument[track] of every pattern of gMusicSong (track 4 reaches
 * drum_kit), probably when the instrument picker is cancelled. */
extern "C" void RestoreSavedTrackInstruments(ArrangementScene *scene, int track) {
  for (int i = 0; i < (u8)gMusicSong->pattern_slots; ++i) {
    /* patterns[i].instrument[track]; this byte-offset shape is needed to
     * match the retail code. */
    (track + ((u8 *)gMusicSong + i * sizeof(MusicPattern)))
        [MUSIC_SONG_PATTERNS_OFFSET + MUSIC_PATTERN_INSTRUMENT_OFFSET] = scene->savedInstrument[i];
  }
}
